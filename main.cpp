#include "emv_visa.h"

#include <cstdio>
#include <cstring>
#include <array>

namespace {

// PPSE AID as 20 bytes (last byte is the trailing '\0' from original literal)
static constexpr std::array<uint8_t,20> kPpseAid = {
	0x00,0xA4,0x04,0x00,0x0E,0x32,0x50,0x41,0x59,0x2E,
	0x53,0x59,0x53,0x2E,0x44,0x44,0x46,0x30,0x31,0x00
};

static void printHexLabel(const char* label, const uint8_t* data, size_t len)
{
	printf("%s", label);
	for (size_t i = 0; i < len; ++i) {
		printf("%02x", data[i]);
	}
	// Do not append a newline here; callers decide how to finish the line
} 

static int sendSelectPpse(Visa& card, APDU_CMD& outCmd)
{
	INT8U req[254] = {0};
	memcpy(req, kPpseAid.data(), kPpseAid.size());
	return card.CPU_APDU(req, (INT8U)kPpseAid.size(), &outCmd);
}

} // namespace

int main(int argc, char** argv)
{
	(void)argc; (void)argv;
	// local card instance (avoid global state)
	Visa visa;

	// 1) Radio/Firmware/Hardware init check
	INT8U buffer[254] = {0};
	int hw = 0;
	// int hw = Rf_Init(buffer); --- IGNORE ---
	printf("Rf Run Result = (%02X)(", hw);
	printHexLabel("", (uint8_t*)buffer, buffer[0] + 1);
	printf(")\n");

	// 2) Prepare EMV environment
	visa.Pro_QpbocInt();

	APDU_CMD resp{};
	int rc = sendSelectPpse(visa, resp);
	if (rc != 0) {
		// APDU transport failed
		return 0xFF;
	}

	if (resp.SW != 0x9000) {
		// PPSE not selected -- nothing to do
		return 0xFE;
	}

	// 3) Parse and choose application
	visa.PSEParse((BYTE*)resp.inf, resp.Le);
	int appResult = visa.AppSelect(resp);
	if (appResult != 0) {
		return 0xFD; // application selection failed
	}

	// 4) Perform transaction (GPO + read records)
	BYTE timestamp[7] = {0x20,0x24,0x08,0x10,0x09,0x20,0x30};
	int tradeResult = visa.QpbocTradeProc(timestamp);
	printf("QpbocTradeProc [%02d]\n", tradeResult);
	if (tradeResult != 0) {
		return 0; // trade failed
	}

	// 5) Offline authentication (if needed) and fetch 55-field
	int losResult = visa.TQpboc_LosCard();
	printf("TQpboc_LosCard [%02d]\n", losResult);
	if (losResult == 0) {
		INT8U field55[255] = {0};
		visa.Get55Info(field55);
		printHexLabel("info55_Zone[", (uint8_t*)field55, 255);
		printf("]\n");
	} else {
		return 0; // offline auth failed
	}

	// 6) If 5A is present in FCI TLV, show it
	BER_TVL temp;
	if (visa.QpbocTVLFCI.t_5A.SizeOff != 0) {
		visa.get_BER_TVL(visa.QpbocTVLFCI.t_5A.SizeOff, &temp);
		printHexLabel("5A[", (uint8_t*)temp.V, temp.L);
		printf("]\n");
	}

	return 1;
}

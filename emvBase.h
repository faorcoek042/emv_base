#ifndef EMVBASE_H_
#define EMVBASE_H_

#include "RSAEuro/rsaeuro.h"
#include "RSAEuro/sha1.h"
#include "RSAEuro/rsa.h"
#include "openssl/sha.h"
#include "openssl/rsa.h"

#include "DataType.h"

#define MAX_DIRCOUNT 	10

#define DDFTYPE 1
#define ADFTYPE 2

#define EMV_BASE 	0
#define EMV_VISA 	1
#define EMV_MASTER 	2
#define EMV_AE 		3

typedef struct
{
	struct {
		INT8U 	LimitMoneyOk;			
		INT32U	PosLimitMoney;			
		INT32U 	PosOffLimitMoney;		
		INT8U	lsPosStatusChk;			
		INT8U 	CVMLimitMoneyOk;		
		INT32U 	PosCVMLimistMoney;		
		INT8U 	f_default;
	}BefDebitData;
	struct{
		INT8U 	bAID_9F06[16];			
		INT8U 	bASI;					
		INT8S 	aPPSEName[20];			
		INT8U 	f_default;
	}AppSelect;
	struct{
		INT8U 	bPosCapabilty[3];		
		INT8U 	bAddPosCapabity[5];		
		INT8U 	TSI[2];					
		INT8U 	TVR[5];					
		INT8U 	f_default;
	}AutenData;
	struct{
		INT8U 	VerNum[2];				
		INT8U 	PosContyCode[2];		
	}ManageLimist;
	struct{
		INT8U 	CVMRstu[3];				
		INT8U 	PosType;				
	}CVM;
	struct{
		INT8U 	bPosAttr9F66[4];		
		INT32U 	DebitMoney;				
		INT32U 	SecDebitMoney;			
		INT8U	nContryCode[2];			
	}PDOL;
}DS_PosOfferData;

typedef struct{
	INT32U 	TagValue;
	INT32U 	SizeOff;
}TAG_OFFST;

enum 
{
	EMV_TAG_BEGIN = 0,
	EMV_TAG42 = 0,
	EMV_TAG4F, 
	EMV_TAG50,
	EMV_TAG56,
	EMV_TAG57,
	EMV_TAG5A,
	EMV_TAG5F20,
	EMV_TAG5F24,
	EMV_TAG5F25,
	EMV_TAG5F28,
	EMV_TAG5F2A,
	EMV_TAG5F2D,
	EMV_TAG5F30,
	EMV_TAG5F34,
	EMV_TAG5F36,
	EMV_TAG5F50,
	EMV_TAG5F53,
	EMV_TAG5F54,
	EMV_TAG5F55,
	EMV_TAG5F56,
	EMV_TAG5F57,
	EMV_TAG61,
	EMV_TAG6F,
	EMV_TAG70,
	EMV_TAG71,
	EMV_TAG72,
	EMV_TAG73,
	EMV_TAG77,
	EMV_TAG80,
	EMV_TAG81,
	EMV_TAG82,
	EMV_TAG83,
	EMV_TAG84,
	EMV_TAG86,
	EMV_TAG87,
	EMV_TAG88,
	EMV_TAG89,
	EMV_TAG8A,
	EMV_TAG8C,
	EMV_TAG8D,
	EMV_TAG8E,
	EMV_TAG8F,
	EMV_TAG90,
	EMV_TAG91,
	EMV_TAG92,
	EMV_TAG93,
	EMV_TAG94,
	EMV_TAG95,
	EMV_TAG97,
	EMV_TAG98,
	EMV_TAG99,
	EMV_TAG9A,
	EMV_TAG9B,
	EMV_TAG9C,
	EMV_TAG9D,
	EMV_TAG9F01,
	EMV_TAG9F02,
	EMV_TAG9F03,
	EMV_TAG9F04,
	EMV_TAG9F05,
	EMV_TAG9F06,
	EMV_TAG9F07,
	EMV_TAG9F08,
	EMV_TAG9F09,
	EMV_TAG9F0B,
	EMV_TAG9F0D,
	EMV_TAG9F0E,
	EMV_TAG9F0F,
	EMV_TAG9F10,
	EMV_TAG9F11,
	EMV_TAG9F12,
	EMV_TAG9F13,
	EMV_TAG9F14,
	EMV_TAG9F15,
	EMV_TAG9F16,
	EMV_TAG9F17,
	EMV_TAG9F18,
	EMV_TAG9F1A,
	EMV_TAG9F1B,
	EMV_TAG9F1C,
	EMV_TAG9F1D,
	EMV_TAG9F1E,
	EMV_TAG9F1F,
	EMV_TAG9F20,
	EMV_TAG9F21,
	EMV_TAG9F22,
	EMV_TAG9F23,
	EMV_TAG9F26,
	EMV_TAG9F27,
	EMV_TAG9F28,
	EMV_TAG9F2D,
	EMV_TAG9F2E,
	EMV_TAG9F2F,
	EMV_TAG9F32,
	EMV_TAG9F33,
	EMV_TAG9F34,
	EMV_TAG9F35,
	EMV_TAG9F36,
	EMV_TAG9F37,
	EMV_TAG9F38,
	EMV_TAG9F39,
	EMV_TAG9F3A,
	EMV_TAG9F3B,
	EMV_TAG9F3C,
	EMV_TAG9F3D,
	EMV_TAG9F40,
	EMV_TAG9F41,
	EMV_TAG9F42,
	EMV_TAG9F43,
	EMV_TAG9F44,
	EMV_TAG9F45,
	EMV_TAG9F46,
	EMV_TAG9F47,
	EMV_TAG9F48,
	EMV_TAG9F49,
	EMV_TAG9F4A,
	EMV_TAG9F4B,
	EMV_TAG9F4C,
	EMV_TAG9F4D,
	EMV_TAG9F4E,
	EMV_TAG9F4F,
	EMV_TAGA5,
	EMV_TAGBF0C,
	EMV_TAGDF69,
	EMV_TAG_END,	
};

enum 
{
	PBOC_TAG_BEGIN = 0,
	PBOC_TAG9F51 = 0,
	PBOC_TAG9F52,
	PBOC_TAG9F53,
	PBOC_TAG9F54,
	PBOC_TAG9F56,
	PBOC_TAG9F57,
	PBOC_TAG9F58,
	PBOC_TAG9F59,
	PBOC_TAG9F5A,
	PBOC_TAG9F5C,
	PBOC_TAG9F5D,
	PBOC_TAG9F61,
	PBOC_TAG9F62,
	PBOC_TAG9F63,
	PBOC_TAG9F66,
	PBOC_TAG9F68,
	PBOC_TAG9F69,
	PBOC_TAG9F6B,
	PBOC_TAG9F6C,
	PBOC_TAG9F6D,
	PBOC_TAG9F72,
	PBOC_TAG9F73,
	PBOC_TAG9F74,
	PBOC_TAG9F75,
	PBOC_TAG9F76,
	PBOC_TAG9F77,
	PBOC_TAG9F78,
	PBOC_TAG9F79,
	PBOC_TAG9F7A,
	PBOC_TAG9F7B,
	PBOC_TAG_END,
};

typedef struct
{
	TAG_OFFST t_4F;
	TAG_OFFST t_50;
	TAG_OFFST t_57;
	TAG_OFFST t_5A;
	TAG_OFFST t_61;
	TAG_OFFST t_6F;
	TAG_OFFST t_81;
	TAG_OFFST t_82;
	TAG_OFFST t_84;
	TAG_OFFST t_8C;
	TAG_OFFST t_8D;
	TAG_OFFST t_8E;
	TAG_OFFST t_8F;
	TAG_OFFST t_90;
	TAG_OFFST t_93;
	TAG_OFFST t_92;
	TAG_OFFST t_94;
	TAG_OFFST t_95;
	TAG_OFFST t_9A;
	TAG_OFFST t_9C;
	TAG_OFFST t_A5;
	TAG_OFFST t_5F20;
	TAG_OFFST t_5F24;
	TAG_OFFST t_5F25;
	TAG_OFFST t_5F28;
	TAG_OFFST t_5F2A;
	TAG_OFFST t_5F2D;
	TAG_OFFST t_5F30;
	TAG_OFFST t_5F34;
	TAG_OFFST t_9F02;
	TAG_OFFST t_9F03;
	TAG_OFFST t_9F06;
	TAG_OFFST t_9F07;
	TAG_OFFST t_9F08;
	TAG_OFFST t_9F0B;
	TAG_OFFST t_9F0D;
	TAG_OFFST t_9F0E;
	TAG_OFFST t_9F0F;
	TAG_OFFST t_9F10;
	TAG_OFFST t_9F11;
	TAG_OFFST t_9F12;
	TAG_OFFST t_9F13;
	TAG_OFFST t_9F1A;
	TAG_OFFST t_9F26;
	TAG_OFFST t_9F27;
	TAG_OFFST t_9F2A;
	TAG_OFFST t_9F32;
	TAG_OFFST t_9F36;
	TAG_OFFST t_9F37;
	TAG_OFFST t_9F38;
	TAG_OFFST t_9F42;
	TAG_OFFST t_9F45;
	TAG_OFFST t_9F46;
	TAG_OFFST t_9F47;
	TAG_OFFST t_9F48;
	TAG_OFFST t_9F49;
	TAG_OFFST t_9F4A;
	TAG_OFFST t_9F4B;
	TAG_OFFST t_9F4C;
	TAG_OFFST t_9F4D;
	TAG_OFFST t_9F50;
	TAG_OFFST t_9F51;
	TAG_OFFST t_9F5D;
	TAG_OFFST t_9F63;
	TAG_OFFST t_9F66;
	TAG_OFFST t_9F68;
	TAG_OFFST t_9F69;
	TAG_OFFST t_9F6C;
	TAG_OFFST t_9F74;
	TAG_OFFST t_9F79;
	TAG_OFFST t_BF0C;
	TAG_OFFST t_DF61;
	TAG_OFFST t_DF11;
	TAG_OFFST t_DF69;
} BIT_TVL_TAG_INFO;

typedef struct
{
	INT8U 	Len;
	INT8U 	AID[40];
	INT8U 	ASI;
}APPAIDTABLE;

struct TLVSave
{
	INT16U Tag;			
	INT16U Length;		
	INT8U Value[255];
};

struct DDF_Format
{
	TLVSave Tag_9D;
	TLVSave Tag_73;
};

struct ADF_Format
{
	TLVSave Tag_4F;
	TLVSave Tag_50;
	TLVSave Tag_9F12;
	TLVSave Tag_87;
	TLVSave Tag_73;
	TLVSave Tag_DF61;
	TLVSave Tag_9F10;
};

typedef struct
{
	unsigned int Le;
	unsigned char inf[256];
	unsigned short SW;
} APDU_CMD;

struct DIR_Format
{
	INT8U Recordtype;
	union
	{
		DDF_Format ddf;
		ADF_Format adf;
	} record;
};

typedef struct
{
	INT16U T;
	INT32U L;
	INT8U V[240];
} BER_TVL;

typedef struct
{
	INT32U e_Key;
	INT32U n_KeyLen;
	INT8U n_Key[256];
} KEY_PUBLICMSG;

typedef struct
{
	INT8U Result[2];
	INT8U TradeType;
	INT8U TradeMoney[4];
	INT8U BefMoney[4];
	INT8U D_9F4C[8];
	INT8U TVR[5];
} QPBOC_RESULT_TYPE;

class EMVbase
{
public:
	EMVbase();
	virtual ~EMVbase();

public:
	INT32U	u32SencondsPboc;

public:
	INT8U	bCardType;
	DIR_Format m_Dir[MAX_DIRCOUNT];
	INT8U m_DirCount;
	INT8U	QpbocTVLData[2048];
	INT32U	bit_TVLData;
	BIT_TVL_TAG_INFO QpbocTVLFCI;
	QPBOC_RESULT_TYPE TradeResult;
	unsigned char strCDA_hash[255];	// 2 BYTE LEN + DATA
	int iCDA_hashLen;

public:
	char temp[255];
	INT8U	m_Systime[7];
	INT32U 	RepeatPo;
	INT16U 	RepeatTag[100];
	TIME_STRUC SysTime;
	DS_PosOfferData PosOfferData;
	INT32U IsJudgeBlk;
	INT32U 	MSDOrQpboc;
	INT32U 	QPBOC_type;
	INT32U 	PosTradeCout;
	unsigned int lsMoneyOk;
	INT8U 	SDADataAuten[512];
	INT32U 	SDADataALen;
	INT32U	SDADataValid;

	INT8U 	CARID[5];
	unsigned int PublicKeySum;
	KEY_PUBLICMSG AuterCerKey;
	KEY_PUBLICMSG PublishKey;
	KEY_PUBLICMSG IcKey;
	unsigned char gs_QPBOC_ODA_TRADE_TYPE;
	unsigned int iAuditNumber;
	unsigned char str55_Area[255];

public:
	void init();
	int CPU_APDU(INT8U *Send, INT32U S_len, APDU_CMD *pResult);
	void over_turn(unsigned char *ptr,unsigned int length);
	int PSEParse(INT8U* pBuffer, INT8U buflen );
	int get_TVL_Tag(IN INT32U mode,IN INT8U *InMsg,IN INT32U Offaddr,IN INT32U len);
	int save_Tag_bit(IN INT32U Tag,IN INT32U bitPos);
	void get_BER_TVL(IN INT32U bitPos,OUT BER_TVL *OutTVL);
	INT8U *Find_CharData( IN INT8U *InMsg,IN INT32U SrcLen,IN INT8U *ObjMsg,IN INT32U ObjLen);
	int  QpbocGetAutenCerPKEY(void);
	INT32S  QpbocReadRecordData(void);
	INT32S  QpbocPosActionAnalyse(void);
	void data_OverTurn(unsigned char *ptr,unsigned int length);
	int  QpbocCardReleasePro(void);
	int  QpbocOfflineAuten(void);
	int  QpbocGetPublishPKEY(void);
	int  QpbocSignStaticDataAuten(void);
	int  QpbocGetICPKEY(void);
	int  QpbocDDAOK(void);
	int  QpbocCDAOK(void);
	void PDOL_DataFill_3(OUT INT8U *PDOLData,OUT INT32U *PDLen);
	int  QPBOC_ODA_OK( void );

	unsigned int	m_dwCA_KeyCount;
	int InitKey();
	char * BCD2ASC(INT8U *pBuffer, int iLen);
	char * ASC2BCD(char *pBuffer, int iLen);
	void Decimal_to_BCD(uint32 in_put,uint8 length,uint8 * out_put);
	DWORD Str2BCD(char * buffer,int Len);
	int Str2Hex(char * buffer,int len);
};

#endif /* emvBase_H_ */

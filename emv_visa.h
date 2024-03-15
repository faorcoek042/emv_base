#ifndef CVISA_H_
#define CVISA_H_

#include "emvBase.h"

class Visa : public EMVbase
{
public:
	Visa();
	virtual ~Visa();

public:
	INT8U PosAppAIDSum;
	APPAIDTABLE PosAppAidTable[20];

	int  Pro_QpbocInt();
	int  AppSelect(APDU_CMD stuApduRet);
	int  QpbocTradeProc(BYTE ucCurrentTime[7]);
	int  TQpboc_LosCard(void);
	void Get55Info(INT8U info55_Zone[255]);
	void Get_BER_TVL(IN INT32U bitPos,OUT BER_TVL *OutTVL);

private:
	void PDOL_DataFill(OUT INT8U *PDOLData,OUT INT32U *PDLen);
	int  QpbocGpoInit(BYTE	ucCurrentTime[7]);

};

#endif

#pragma once

#define MAX_COST_INFO_NUM											1000
#define MAX_COST_INFO_CODE_LEN                                      51
#define MAX_COST_INFO_TYPE                                          5

class MyGame
{
private :
	BOOL GetOneValueFromFile( HANDLE hFile, int tBufferSize, char *tBuffer );
	bool GetOneValueFromFile(const char* pBuffer, int iParsorIndex, int* tResult);
	bool GetOneValueFromFile(char *pValue , const char *pBuffer , int iParsorIndex);

public :
	DWORD mTickCount;
	int mTotalCostInfoNum;
	int mCostInfoValue[MAX_COST_INFO_NUM][MAX_COST_INFO_TYPE];
	bool mIsSellCashItem;
	int mCashItemInfoVersion; 
	int mCashItemInfo[4][14][10][4];
	int GetCostInfoVersion();
	bool LoadCostInfo(int *pTotalCostInfoNum, int *pVersion, int tCostInfoValue[MAX_COST_INFO_NUM][MAX_COST_INFO_TYPE], char tCostInfoCode[MAX_COST_INFO_NUM][MAX_COST_INFO_CODE_LEN]);
	bool MakeCashItemInfo(int tCashItemInfo[4][14][10][4], const int tCostInfoValue[MAX_COST_INFO_NUM][MAX_COST_INFO_TYPE], int totalCostInfoNum);
	char mCostInfoCode[MAX_COST_INFO_NUM][MAX_COST_INFO_CODE_LEN];

	MyGame( void );
	BOOL Init( void );
	void Free( void );

};
extern MyGame mGAME;
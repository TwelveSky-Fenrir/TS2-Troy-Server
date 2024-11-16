#pragma once

class MyUser
{
public :
	BOOL mCheckConnectState;
	BOOL mCheckValidState;

	DWORD mUsedTime;
	SOCKET mSocket;
	char mIP[16];
	int mIPPart[4];

	char mPacketEncryptionValue[2];

	char *mBUFFER_FOR_SEND;
	int mTotalSendSize;
	char *mBUFFER_FOR_RECV;
	int mTotalRecvSize;

	DWORD mRegisterTime;
	int mPlayUserIndex;
	char uID[MAX_USER_ID_LENGTH];
	char uMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	int uUserSort;
	int uSaveMoney;
	int uSaveMoney2;
	int uSaveItem[MAX_SAVE_ITEM_SLOT_NUM][4];
	int uSaveSocket[MAX_SAVE_ITEM_SLOT_NUM][MAX_SOCKETSYSTEM_ARRAY];
	AVATAR_INFO mAvatarInfo[MAX_USER_AVATAR_NUM];
	int mSecondLoginTryNum;
	int mSecondLoginSort;
	BOOL mCheckDemandGiftInfo;
	char mCardNumber[MAX_USER_CARD_NUMBER_LENGTH];
	int mGiftInfo[10][2];
	int mMoveZoneResult;
	int mZone164Type;
	AUTH_INFO mAuthInfo;
	int uGameWebMallCash;


	MyUser( void );
	BOOL Init( int tSendBufferSize, int tRecvBufferSize );
	void Free( void );
	void Send( BOOL tCheckValidBuffer, char *tBuffer, int tBufferSize );
	void Quit(const char* tFileName, const char* tFuncName, int tLine);

};
extern MyUser *mUSER;
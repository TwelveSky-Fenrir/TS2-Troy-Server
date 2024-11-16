#pragma once

#define MAX_SEND_DATA_SIZE											50000
#define MAX_RECV_DATA_SIZE											50000

class MyPlayUserCom
{
private :
	BOOL mCheckConnectState;

	char mIP[16];
	int mPort;

	SOCKET mSocket;
	SOCKADDR_IN mAddress;

	char mSendData[MAX_SEND_DATA_SIZE];
	int mSendDataSize;
	char mRecvData[MAX_RECV_DATA_SIZE];
	int mRecvDataSize;

	BOOL Connect( void );
	BOOL Send( void );
	BOOL Recv( void );
	void Close( void );

public :

	int mRecv_Result;
	int mRecv_PlayUserIndex;
	int mRecv_PresentUserNum;
	PROXYSHOP_INFO mRecv_mProxyInfo;

	MyPlayUserCom( void );
	BOOL Init( char tIP[16], int tPort );
	void Free( void );
	BOOL ProcessForNetwork( void );
	void U_LOGIN_OK_FOR_PLAYUSER_SEND( void );
	void U_REGISTER_USER_FOR_LOGIN_1_SEND( char tIP[16], char tID[MAX_USER_ID_LENGTH], int tUserSort, AUTH_INFO *tAuthInfo, char* tHWID);
	void U_REGISTER_USER_FOR_LOGIN_2_SEND( int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH] );
	void U_REGISTER_USER_FOR_LOGIN_3_SEND(int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO* tAvatarInfo);
	void U_UNREGISTER_USER_FOR_LOGIN_SEND( int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH] );
	void U_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND( void );
	void U_BLOCK_USER_FOR_LOGIN_1_SEND( char tID[MAX_USER_ID_LENGTH] );
	void U_DEMAND_PROXY_SHOP_INFO_SEND(char* tID, char* tAvatarName);

};
extern MyPlayUserCom mPLAYUSER_COM;


class MyCenterCom
{

private :
	BOOL mCheckConnectState;

	char mIP[16];
	int mPort;

	SOCKET mSocket;
	SOCKADDR_IN mAddress;

	char mSendData[MAX_SEND_DATA_SIZE];
	int mSendDataSize;
	char mRecvData[MAX_RECV_DATA_SIZE];
	int mRecvDataSize;

	BOOL Connect( void );
	BOOL Send( void );
	BOOL Recv( void );
	void Close( void );

public :

	int mRecv_Result;
	char mRecv_IP[16];
	int mRecv_Port;

	MyCenterCom( void );

	BOOL Init( char tIP[16], int tPort );
	void Free( void );

	BOOL ProcessForNetwork( void );

	void U_LOGIN_OK_FOR_CENTER_SEND( void );
	void U_GET_ZONE_SERVER_INFO_1( int tZoneNumber );

};
extern MyCenterCom mCENTER_COM;



class MyGameLog
{

private:
	BOOL mCheckConnectState;

	SOCKET mSocket;
	SOCKADDR_IN mAddress;

	int mLogSort;
	char mGameLogData[MAX_GAMELOG_LENGTH];
	char mSendBuffer[(MAX_GAMELOG_LENGTH * 2)];

	BOOL CheckValidState(char tID[MAX_USER_ID_LENGTH]);

public:

	MyGameLog(void);

	BOOL Init(char tIP[16], int tPort);
	void Free(void);

	void SendToLogServer(void);
	void SendToLogServerForDB(void);

	void GL_501_CHANGE_AVATAR_NAME(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tChangeAvatarName[MAX_AVATAR_NAME_LENGTH]);
	void GL_502_MISMATCH_MOUSE_PASSWORD(char tID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH], char tInputMousePassword[MAX_MOUSE_PASSWORD_LENGTH]);
	void GL_503_GIFT(char tID[MAX_USER_ID_LENGTH], int tValue);
	void GL_504_MOUSE_PASS_THREE_OUT(char tID[MAX_USER_ID_LENGTH]);
};
extern MyGameLog mGAMELOG;
#pragma once

class MyUser
{
public :
	BOOL mCheckConnectState;
	DWORD mUsedTime;
	SOCKET mSocket;
	char mIP[16];

	char *mBUFFER_FOR_SEND;
	int mTotalSendSize;
	char *mBUFFER_FOR_RECV;
	int mTotalRecvSize;

	int mCheckServerType;
	int mZoneServerNumber;

	MyUser( void );
	BOOL Init( int tSendBufferSize, int tRecvBufferSize );
	void Free( void );
	void Send( BOOL tCheckValidBuffer, char *tBuffer, int tBufferSize  ,bool bUDPSend = false);
	void Quit( int tSort );

};
extern MyUser *mUSER;
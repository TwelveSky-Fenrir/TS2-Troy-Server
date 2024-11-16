#pragma once

#define MAX_USER_NUM												MAX_ZONE_NUMBER_NUM
#define MAX_SEND_BUFFER_SIZE										1000000
#define MAX_RECV_BUFFER_SIZE										100000


class MyServer
{

private :
	WSADATA mWsaData;
	SOCKET mSocket;
	struct sockaddr_in mAddress;

public :

	MyServer( void );

	BOOL Init( int *tResult );
	void Free( void );
	void ConsoleTitle();

	int PROCESS_FOR_NETWORK( HWND hWnd, WPARAM wPrm, LPARAM lPrm );
	void PROCESS_FOR_TIMER( void );

};
extern MyServer mSERVER;
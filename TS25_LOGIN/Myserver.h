#pragma once

#define MAX_USER_NUM												1000///350
#define MAX_SEND_BUFFER_SIZE										100000
#define MAX_RECV_BUFFER_SIZE										100000
#define WM_NETWORK_MESSAGE_1										101


class MyServer
{

private :
	WSADATA mWsaData;
	SOCKET mSocket;
	SOCKADDR_IN mAddress;

public :
	MyServer( void );
	BOOL Init( int *tResult );
	void Free( void );
	void ConsoleTitle();
	int PROCESS_FOR_NETWORK( HWND hWnd, WPARAM wPrm, LPARAM lPrm);

};
extern MyServer mSERVER;
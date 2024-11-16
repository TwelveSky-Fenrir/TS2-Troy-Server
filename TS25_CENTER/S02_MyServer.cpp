#include "Shengming.h"

MyServer mSERVER;

MyServer::MyServer( void )
{

}
//INIT
BOOL MyServer::Init( int *tResult )
{
	int index01;

	srand( (unsigned int) time( NULL ) );
	if( !SetTimer( mSERVER_INFO.mWindow, 1, 10000, NULL ) )
	{
		*tResult = 1;
		return FALSE;
	}
	if( !mDB.Init() )
	{
		*tResult = 2;
		return FALSE;
	}
	ZeroMemory( &mWsaData, sizeof( WSADATA ) );
	if( WSAStartup( MAKEWORD( 2, 2 ), &mWsaData ) != 0 )
	{
		*tResult = 3;
		return FALSE;
	}
	mSocket = socket( AF_INET, SOCK_STREAM, 0 );
	if( mSocket == INVALID_SOCKET )
	{
		*tResult = 4;
		return FALSE;
	}
	mAddress.sin_family = AF_INET;
	mAddress.sin_addr.s_addr = htonl( INADDR_ANY );
	mAddress.sin_port = htons( mSERVER_INFO.mServerPort );
	if( bind( mSocket, (LPSOCKADDR) &mAddress, sizeof( mAddress ) ) == SOCKET_ERROR )
	{
		*tResult = 5;
		return FALSE;
	}
	if( listen( mSocket, SOMAXCONN ) == SOCKET_ERROR )
	{
		*tResult = 6;
		return FALSE;
	}
	if( WSAAsyncSelect( mSocket, mSERVER_INFO.mWindow, WM_NETWORK_MESSAGE_1, FD_ACCEPT|FD_CLOSE|FD_READ|FD_WRITE ) == SOCKET_ERROR )
	{
		*tResult = 7;
		return FALSE;
	}
	mUSER = (MyUser *) GlobalAlloc( GMEM_FIXED, ( MAX_USER_NUM * sizeof( MyUser ) ) );
	if( mUSER == NULL )
	{
		*tResult = 9;
		return FALSE;
	}
	for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
	{
		mUSER[index01].mBUFFER_FOR_SEND = NULL;
		mUSER[index01].mBUFFER_FOR_RECV = NULL;
	}	
	for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
	{
		if( !mUSER[index01].Init( MAX_SEND_BUFFER_SIZE, MAX_RECV_BUFFER_SIZE ) )
		{
			*tResult = 10;
			return FALSE;
		}
	}
	if( !mWORK.Init() )
	{
		*tResult = 11;
		return FALSE;
	}
	if( !mTRANSFER.Init() )
	{
		*tResult = 12;
		return FALSE;
	}
	if( !mGAME.Init() )
	{
		*tResult = 13;
		return FALSE;
	}

	return TRUE;
}

void MyServer::Free( void )
{
	int index01;

	mGAME.Free();
	mTRANSFER.Free();
	mWORK.Free();
	if( mUSER )
	{
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			mUSER[index01].Quit( 0 );
		}
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			mUSER[index01].Free();
		}
		GlobalFree( mUSER );
		mUSER = NULL;
	}
	closesocket( mSocket );
	mDB.Free();
}

int MyServer::PROCESS_FOR_NETWORK(HWND hWnd, WPARAM wPrm, LPARAM lPrm)
{
	int index01;
	int tAddressLength;
	SOCKET tSocket;
	SOCKADDR_IN	tAddress;
	int tempUserIndex;
	int tRecvSizeFromUser;
	BYTE tProtocol;
	int tcpnodelay = 1;
	u_long on = 1;

	tSocket = (SOCKET) wPrm;
	switch( WSAGETSELECTEVENT( lPrm ) )
	{
	case FD_READ :
		for( tempUserIndex = 0 ; tempUserIndex < MAX_USER_NUM ; tempUserIndex++ )
		{
			if( !mUSER[tempUserIndex].mCheckConnectState )
			{
				continue;
			}
			if( mUSER[tempUserIndex].mSocket == tSocket )
			{
				break;
			}
		}
		if( tempUserIndex == MAX_USER_NUM )
		{
			return -1;
		}
		while(1)
		{
			tRecvSizeFromUser = recv (tSocket, &mUSER[tempUserIndex].mBUFFER_FOR_RECV[mUSER[tempUserIndex].mTotalRecvSize], ( MAX_RECV_BUFFER_SIZE - mUSER[tempUserIndex].mTotalRecvSize), 0);
			if( tRecvSizeFromUser <= 0 )
			{
				if( tRecvSizeFromUser == SOCKET_ERROR )
				{
					if( WSAGetLastError() == WSAEWOULDBLOCK )
					{
						return 0;
					}
				}
				mUSER[tempUserIndex].Quit();
				return 0;
			}
			mUSER[tempUserIndex].mTotalRecvSize += tRecvSizeFromUser;
			{
				break;
			}
		}

		while (TRUE)
		{
			if (mUSER[tempUserIndex].mTotalRecvSize < 1)
			{
				mUSER[tempUserIndex].Quit (10003);
				return 0;
			}
			tProtocol = (BYTE) mUSER[tempUserIndex].mBUFFER_FOR_RECV[0];
			if( W_FUNCTION[tProtocol].PROC == NULL )
			{
				mUSER[tempUserIndex].Quit( 1002 );
				return 0;
			}
			if( mUSER[tempUserIndex].mTotalRecvSize < mWORK.mWorkerPacketSize[tProtocol] )
			{
				return -1;
			}
			W_FUNCTION[tProtocol].PROC( tempUserIndex );
			if( mUSER[tempUserIndex].mCheckConnectState )
			{
				MoveMemory( &mUSER[tempUserIndex].mBUFFER_FOR_RECV[0], &mUSER[tempUserIndex].mBUFFER_FOR_RECV[mWORK.mWorkerPacketSize[tProtocol]], ( mUSER[tempUserIndex].mTotalRecvSize - mWORK.mWorkerPacketSize[tProtocol] ) );
				mUSER[tempUserIndex].mTotalRecvSize -= mWORK.mWorkerPacketSize[tProtocol];
			}
			if (0 == mUSER[tempUserIndex].mTotalRecvSize)
			{
				break;
			}
		}
		return tRecvSizeFromUser;
	case FD_WRITE :
		for( tempUserIndex = 0 ; tempUserIndex < MAX_USER_NUM ; tempUserIndex++ )
		{
			if( !mUSER[tempUserIndex].mCheckConnectState )
			{
				continue;
			}
			if( mUSER[tempUserIndex].mSocket == tSocket )
			{
				break;
			}
		}
		if( tempUserIndex == MAX_USER_NUM )
		{
			return -1;
		}
		mUSER[tempUserIndex].Send( FALSE, NULL, 0 );
		return 0;
	case FD_ACCEPT :
		tAddressLength = sizeof( tAddress );
		tSocket = accept( mSocket, (LPSOCKADDR) &tAddress, &tAddressLength );
		if( tSocket == INVALID_SOCKET )
		{
			return 0;
		}
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			if( !mUSER[index01].mCheckConnectState )
			{
				break;
			}
		}
		if( index01 == MAX_USER_NUM )
		{
			closesocket( tSocket );
			return 0;
		}
		if (ioctlsocket(tSocket, FIONBIO, (u_long*)&on) == -1)
		{
			closesocket(tSocket);
			return 0;
		}
		if (setsockopt(tSocket, IPPROTO_TCP, TCP_NODELAY, (char*)&tcpnodelay, 4) == -1)
		{
			closesocket(tSocket);
			return 0;
		}
		mUSER[index01].mCheckConnectState = TRUE;
		mUSER[index01].mUsedTime = GetTickCount();
		mUSER[index01].mSocket = tSocket;
		sprintf( mUSER[index01].mIP, "%d.%d.%d.%d", tAddress.sin_addr.S_un.S_un_b.s_b1, tAddress.sin_addr.S_un.S_un_b.s_b2, tAddress.sin_addr.S_un.S_un_b.s_b3, tAddress.sin_addr.S_un.S_un_b.s_b4 );
		//__LogMgr()->Log("IN ADDRESS :%s:%d",mUSER[index01].mIP,tAddress.sin_port);
		mUSER[index01].mTotalSendSize = 0;
		mUSER[index01].mTotalRecvSize = 0;
		mUSER[index01].mCheckServerType = 0;
		mTRANSFER.B_CONNECT_OK();
		mUSER[index01].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return 1;
	case FD_CLOSE :
		for( tempUserIndex = 0 ; tempUserIndex < MAX_USER_NUM ; tempUserIndex++ )
		{
			if( !mUSER[tempUserIndex].mCheckConnectState )
			{
				continue;
			}
			if( mUSER[tempUserIndex].mSocket == tSocket )
			{
				break;
			}
		}
		if( tempUserIndex == MAX_USER_NUM )
		{
			return 0;
		}
		mLog("Disconnect --> Zone[%d]\n", mUSER[tempUserIndex].mZoneServerNumber);
		mUSER[tempUserIndex].Quit( 0 );
		return 0;
	}
}
void MyServer::PROCESS_FOR_TIMER( void )
{
	int index01;
	DWORD tPresentTime;

	tPresentTime = GetTickCount();
	for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
	{
		if( !mUSER[index01].mCheckConnectState )
		{
			continue;
		}
		if( ( tPresentTime - mUSER[index01].mUsedTime ) > 1800000 )
		{
			//mUSER[index01].Quit( 1003 );
		}
	}
	mGAME.mTickCount++;
	if( ( mGAME.mTickCount % 180 ) == 0 )
	{
		mDB.DB_PROCESS_02( &mGAME.mWorldInfo );
		mTRANSFER.B_WORLD_INFO( &mGAME.mWorldInfo, &mGAME.mTribeInfo );
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			if( mUSER[index01].mCheckServerType == 2 )
			{
				mUSER[index01].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
			}
		}
	}
}
void MyServer::ConsoleTitle()
{
	char buffer[1024];

	sprintf(buffer, "Center Server Running on Port: %d", mSERVER_INFO.mServerPort);

	SetConsoleTitleA(buffer);
}

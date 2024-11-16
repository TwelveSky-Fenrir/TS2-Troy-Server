#include "Shengming.h"

MyServer mSERVER;

MyServer::MyServer( void )
{
}

BOOL MyServer::Init( int *tResult )
{
	int index01;

	srand( (unsigned int) time( NULL ) );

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
	mUSER = (MyUser *) GlobalAlloc(GMEM_FIXED, ( MAX_USER_NUM * sizeof(MyUser)));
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

 	if( !mPLAYUSER_COM.Init( mSERVER_INFO.mUpperServer_1_IP, mSERVER_INFO.mUpperServer_1_Port ) )
 	{
 		*tResult = 8;
 		return FALSE;
 	}
 	if( !mCENTER_COM.Init( mSERVER_INFO.mUpperServer_2_IP, mSERVER_INFO.mUpperServer_2_Port ) )
 	{
 		*tResult = 9;
 		return FALSE;
 	}
	if (!mGAMELOG.Init(mSERVER_INFO.mUpperServer_3_IP, mSERVER_INFO.mUpperServer_3_Port))
	{
		*tResult = 10;
		return FALSE;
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
	mDB.Free();
	mGAME.Free();
	mTRANSFER.Free();
	mWORK.Free();
	if( mUSER )
	{
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			mUSER[index01].Quit(__FILE__, __FUNCTION__, __LINE__);
		}
		for( index01 = 0 ; index01 < MAX_USER_NUM ; index01++ )
		{
			mUSER[index01].Free();
		}
		GlobalFree( mUSER );
		mUSER = NULL;
	}
	closesocket( mSocket );
}

void MyServer::ConsoleTitle()
{
	char buffer[1024];

	sprintf(buffer, "Login Server Running on Port: %d", mSERVER_INFO.mServerPort);

	SetConsoleTitleA(buffer);
}

int MyServer::PROCESS_FOR_NETWORK(HWND hWnd, WPARAM wPrm, LPARAM lPrm )
{
	int index01;
	int tAddressLength;
	SOCKET tSocket = (SOCKET) wPrm;
	in_addr     tAddress;
	int tempUserIndex;
	int tRecvSizeFromUser;
	BYTE tProtocol;
	char tPacketEncryptionValue;
	int tRandomNumber;
	struct sockaddr_in ClientAddr;
	tSocket = (SOCKET) wPrm;
	switch (WSAGETSELECTEVENT( lPrm ))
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
			mUSER[tempUserIndex].Quit (__FILE__, __FUNCTION__, __LINE__);
			return 0;
		}
		while(1) 
		{
			tRecvSizeFromUser = recv( tSocket, &mUSER[tempUserIndex].mBUFFER_FOR_RECV[mUSER[tempUserIndex].mTotalRecvSize], ( MAX_RECV_BUFFER_SIZE - mUSER[tempUserIndex].mTotalRecvSize ), 0 );
			if( tRecvSizeFromUser <= 0 )
			{
				if( tRecvSizeFromUser == SOCKET_ERROR )
				{
					if( WSAGetLastError() == WSAEWOULDBLOCK )
					{
						return 0;
					}
				}
				mUSER[tempUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
				return 0;
			} 
			for (index01 = mUSER[tempUserIndex].mTotalRecvSize; index01 < (mUSER[tempUserIndex].mTotalRecvSize + tRecvSizeFromUser); index01++)
			{
				mUSER[tempUserIndex].mBUFFER_FOR_RECV[index01] ^= mUSER[tempUserIndex].mPacketEncryptionValue[0];
			}
			mUSER[tempUserIndex].mTotalRecvSize += tRecvSizeFromUser;
			break;
		}
		while (true) 
		{
			if( mUSER[tempUserIndex].mTotalRecvSize < 9 )
			{
				return -1;
			}
			tProtocol = (BYTE) mUSER[tempUserIndex].mBUFFER_FOR_RECV[8];
			//mLog("tProtocol[%d], Size[%d]", tProtocol, tRecvSizeFromUser);
			if( W_FUNCTION[tProtocol].PROC == NULL )
			{
				mLog("Unknown Protocol --> tProtocol[%d], Size[%d]", tProtocol, tRecvSizeFromUser);
				if( mUSER[tempUserIndex].mCheckValidState )
				{
					//mPLAYUSER_COM.U_BLOCK_USER_FOR_LOGIN_1_SEND( 999, &mUSER[tempUserIndex].uID[0] );
				}
				mUSER[tempUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
				return 0;
			}
			if( mUSER[tempUserIndex].mTotalRecvSize < mWORK.mWorkerPacketSize[tProtocol] )
			{
				return -1;
			}

			tPacketEncryptionValue = mUSER[tempUserIndex].mBUFFER_FOR_RECV[7];
			if (tPacketEncryptionValue != mUSER[tempUserIndex].mPacketEncryptionValue[1])
			{
				if (mUSER[tempUserIndex].mCheckValidState)
				{
				}
				mUSER[tempUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
				return 0;
			}
			mUSER[tempUserIndex].mPacketEncryptionValue[1]++;

			if( mUSER[tempUserIndex].mTotalRecvSize >= mWORK.mWorkerPacketSize[tProtocol] )
			{
				W_FUNCTION[tProtocol].PROC( tempUserIndex );
				if( mUSER[tempUserIndex].mCheckConnectState )
				{
					MoveMemory( &mUSER[tempUserIndex].mBUFFER_FOR_RECV[0], &mUSER[tempUserIndex].mBUFFER_FOR_RECV[mWORK.mWorkerPacketSize[tProtocol]], ( mUSER[tempUserIndex].mTotalRecvSize - mWORK.mWorkerPacketSize[tProtocol] ) );
					mUSER[tempUserIndex].mTotalRecvSize -= mWORK.mWorkerPacketSize[tProtocol];
				}
			}
			if (mUSER[tempUserIndex].mTotalRecvSize == 0)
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
		tAddressLength = sizeof(ClientAddr);
		tSocket = accept(tSocket, (struct sockaddr*)&ClientAddr, &tAddressLength); 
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
		mUSER[index01].mCheckConnectState = TRUE;
		mUSER[index01].mCheckValidState = FALSE;
		mUSER[index01].mUsedTime = GetTickCount();
		mUSER[index01].mSocket = tSocket;	
		strncpy (mUSER[index01].mIP, inet_ntoa(ClientAddr.sin_addr), 15);
		mUSER[index01].mIPPart[0] = tAddress.S_un.S_un_b.s_b1;
		mUSER[index01].mIPPart[1] = tAddress.S_un.S_un_b.s_b2;
		mUSER[index01].mIPPart[2] = tAddress.S_un.S_un_b.s_b3;
		mUSER[index01].mIPPart[3] = tAddress.S_un.S_un_b.s_b4; 
		tRandomNumber = (rand() % 1001) * (rand() % 1001);
		CopyMemory(&mUSER[index01].mPacketEncryptionValue[0], &tRandomNumber, 1);
		CopyMemory(&mUSER[index01].mPacketEncryptionValue[1], &tRandomNumber, 1);
		mUSER[index01].mPacketEncryptionValue[1] += 127;
		mUSER[index01].mTotalSendSize = 0;
		mUSER[index01].mTotalRecvSize = 0;
		::memset(&mUSER[index01].uSaveItem, 0, MAX_SAVE_ITEM_SLOT_NUM * 4 * sizeof(int));
		::memset(&mUSER[index01].mGiftInfo, 0, 80); // Possible Crash Delete
		::memset(&mUSER[index01].mAvatarInfo, 0, (sizeof(AVATAR_INFO) * MAX_USER_AVATAR_NUM));
		mTRANSFER.B_CONNECT_OK(tRandomNumber, mGAME.mMaxPlayerNum, mGAME.mGagePlayerNum, ( mGAME.mPresentPlayerNum + mGAME.mAddPlayerNum ) );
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
		mUSER[tempUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return 0;
	}
}
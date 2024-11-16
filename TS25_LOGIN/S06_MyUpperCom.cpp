#include "Shengming.h"

MyGameLog mGAMELOG;

MyGameLog::MyGameLog(void)
{

}
//INIT
BOOL MyGameLog::Init(char tIP[16], int tPort)
{
	mCheckConnectState = FALSE;
	mSocket = socket(PF_INET, SOCK_DGRAM, 0);
	if (mSocket < 0)
	{
		return FALSE;
	}
	ZeroMemory(&mAddress, sizeof(mAddress));
	mAddress.sin_family = AF_INET;
	mAddress.sin_addr.s_addr = inet_addr(tIP);
	mAddress.sin_port = htons(tPort);
	if (connect(mSocket, (sockaddr*)&mAddress, sizeof(sockaddr_in)) < 0)
	{
		closesocket(mSocket);
		return FALSE;
	}
	mCheckConnectState = TRUE;
	return TRUE;
}
//FREE
void MyGameLog::Free(void)
{
	if (!mCheckConnectState)
	{
		return;
	}
	mCheckConnectState = FALSE;
	closesocket(mSocket);
}
//CHECK_VALID_STATE
BOOL MyGameLog::CheckValidState(char tID[MAX_USER_ID_LENGTH])
{
	return TRUE;
}
//SEND_TO_LOG_SERVER
void MyGameLog::SendToLogServer(void)
{
	int tTotalPacketSize;
	socklen_t socklen = sizeof(struct sockaddr_in);

	tTotalPacketSize = 5 + strlen(mGameLogData);
	CopyMemory(&mSendBuffer[0], &tTotalPacketSize, 4);
	CopyMemory(&mSendBuffer[4], &mGameLogData[0], (strlen(mGameLogData) + 1));
	sendto(mSocket, &mSendBuffer[0], tTotalPacketSize, 0, (struct sockaddr*)&mAddress, socklen);
}
//SEND_TO_LOG_SERVER_FOR_DB
void MyGameLog::SendToLogServerForDB(void)
{
	int tTotalPacketSize;
	int tTotalQuerySize;

	tTotalPacketSize = -1;
	tTotalQuerySize = strlen(mGameLogData) + 1;
	CopyMemory(&mSendBuffer[0], &tTotalPacketSize, 4);
	CopyMemory(&mSendBuffer[4], &tTotalQuerySize, 4);
	CopyMemory(&mSendBuffer[8], &mGameLogData[0], (strlen(mGameLogData) + 1));
	send(mSocket, &mSendBuffer[0], (tTotalQuerySize + 8), 0);
}
//GL_501_CHANGE_AVATAR_NAME
void MyGameLog::GL_501_CHANGE_AVATAR_NAME(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tChangeAvatarName[MAX_AVATAR_NAME_LENGTH])
{
	if (!CheckValidState(&tID[0]))
	{
		return;
	}
	mLogSort = 501;
	sprintf(mGameLogData, "[%d]<CHANGE_AVATAR_NAME>(%s),(%s)->(%s),[[0]]", mLogSort, tID, tAvatarName, tChangeAvatarName);
	SendToLogServer();
}
//GL_502_MISMATCH_MOUSE_PASSWORD
void MyGameLog::GL_502_MISMATCH_MOUSE_PASSWORD(char tID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH], char tInputMousePassword[MAX_MOUSE_PASSWORD_LENGTH])
{
	if (!CheckValidState(&tID[0]))
	{
		return;
	}
	mLogSort = 502;
	sprintf(mGameLogData, "[%d]<MISMATCH_MOUSE_PASSWORD>(%s),(%s),(%s),[[0]]", mLogSort, tID, tMousePassword, tInputMousePassword);
	SendToLogServer();
}
//GL_503_GIFT
void MyGameLog::GL_503_GIFT(char tID[MAX_USER_ID_LENGTH], int tValue)
{
	if (!CheckValidState(&tID[0]))
	{
		return;
	}
	mLogSort = 503;
	sprintf(mGameLogData, "[%d]<GIFT>(%s),(%d),[[0]]", mLogSort, tID, tValue);
	SendToLogServer();
}
//GL_504_MOUSE_PASS_THREE_OUT
void MyGameLog::GL_504_MOUSE_PASS_THREE_OUT(char tID[MAX_USER_ID_LENGTH])
{
	if (!CheckValidState(&tID[0]))
	{
		return;
	}
	mLogSort = 504;
	sprintf(mGameLogData, "[%d]<MOUSE_PASSWORD_BLOCK>(%s),(3),[[0]]", mLogSort, tID);
	SendToLogServer();
}




MyPlayUserCom mPLAYUSER_COM;

MyPlayUserCom::MyPlayUserCom( void )
{
}
//CONNECT
BOOL MyPlayUserCom::Connect( void )
{
	if( mCheckConnectState )
	{
		return TRUE;
	}

	int tConnectRecvCheck;
	char tConnectDataCheck;
	char tSendData[1000];
	int tSendDataSize;
	int tSendValue01;
	int tSendValue02;
	int tSendValue03;
	int tOKRecvCheck;
	char tOKDataCheck;

	WSAData wsaData;
	int err = 0 ; 
	WORD wVersionRequested = MAKEWORD( 2, 2 );
	err = WSAStartup(wVersionRequested, &wsaData); 

	if (err != 0 )
	{
		return FALSE;  
	}  

	mSocket = socket( AF_INET, SOCK_STREAM, 0 );
	if( mSocket < 0 )
	{
		return FALSE;
	}
	mAddress.sin_family = AF_INET;
	mAddress.sin_addr.s_addr = inet_addr( mIP );
	mAddress.sin_port = htons( static_cast<int> (mPort));
	err = connect (mSocket, (sockaddr*) &mAddress, sizeof (sockaddr_in));
	if (err == SOCKET_ERROR )
	{
		closesocket( mSocket );
		return FALSE;
	}
	tConnectRecvCheck = recv( mSocket, &tConnectDataCheck, 1, 0 );
	if( tConnectRecvCheck != 1 )
	{
		closesocket( mSocket );
		return FALSE;
	}
	tSendData[0] = P_LOGIN_FOR_PLAYUSER_SEND;
	tSendDataSize = S_LOGIN_FOR_PLAYUSER_SEND;
	tSendValue01 = tSendDataSize;
	tSendValue02 = 0;
	while( tSendValue01 > 0 )
	{
		tSendValue03 = send( mSocket, &tSendData[tSendValue02], tSendValue01, 0 );
		if( tSendValue03 == SOCKET_ERROR )
		{
			closesocket( mSocket );
			return FALSE;
		}
		tSendValue01 -= tSendValue03;
		tSendValue02 += tSendValue03;
	}
	tOKRecvCheck = recv( mSocket, &tOKDataCheck, 1, 0 );
	if( tOKRecvCheck != 1 )
	{
		closesocket( mSocket );
		return FALSE;
	}
	mCheckConnectState = TRUE;

	return TRUE;
}
//SEND
BOOL MyPlayUserCom::Send( void )
{
	int tSendValue01;
	int tSendValue02;
	int tSendValue03;

	tSendValue01 = mSendDataSize;
	tSendValue02 = 0;
	while( tSendValue01 > 0 )
	{
		tSendValue03 = send( mSocket, &mSendData[tSendValue02], tSendValue01, 0 );
		if( tSendValue03 == SOCKET_ERROR )
		{
			if( WSAGetLastError() == WSAEWOULDBLOCK )
			{
				return FALSE;
			}
			Close();
			return FALSE;
		}
		tSendValue01 -= tSendValue03;
		tSendValue02 += tSendValue03;
	}
	return TRUE;
}
//RECV
BOOL MyPlayUserCom::Recv( void )
{
    fd_set readfds;
    int iResult = 0;
	int tRecvValue01;
	int tRecvValue02;

	if( mRecvDataSize > 0 )
	{
		tRecvValue01 = 0;
		while( TRUE )
		{
#if 0
            FD_ZERO (&readfds);
            FD_SET (mSocket, &readfds);
            struct timeval tv = {2, 0};

            if ((iResult = ::select (mSocket + 1, &readfds, NULL, NULL, &tv)) < 0) {
                if (errno == EINTR) continue;
                Close ();
                return FALSE;
            }

            if (iResult == 0) {
                LOG_TO_FILE ("!Tired of waiting for an answer from the PlayUser server to give up.\n");
                LOG_TO_FILE_2 ("\t\t\tin (%s - %d).\n", __FILE__, __LINE__);
                Close ();
                return FALSE;
            }

            if (FD_ISSET (mSocket, &readfds)) { 
#endif
                tRecvValue02 = ::recv (mSocket, &mRecvData[tRecvValue01], mRecvDataSize - tRecvValue01, 0);
    			if( tRecvValue02 < 0 )
    			{
					if(errno == EINTR)
						continue;
    				//if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
					Close();
					return FALSE;
					//}
                    //continue;
    			} else if (tRecvValue02 == 0) {
                    Close ();
                    return FALSE;
                }
			    tRecvValue01 += tRecvValue02;
			    if( tRecvValue01 == mRecvDataSize )
			    {
			    	break;
			    }
#if 0
		    }
#endif
	    }
    }

	return TRUE;
}
//CLOSE
void MyPlayUserCom::Close( void )
{
	if( !mCheckConnectState )
	{
		return;
	}
	mCheckConnectState = FALSE;
	closesocket( mSocket );
}
//INIT
BOOL MyPlayUserCom::Init( char tIP[16], int tPort )
{
	mCheckConnectState = FALSE;
	strcpy( mIP, tIP );
	mPort = tPort;
	if( !Connect() )
	{
		return FALSE;
	}
	return TRUE;
}
//FREE
void MyPlayUserCom::Free( void )
{
	Close();
}
//PROCESS_FOR_NETWORK
BOOL MyPlayUserCom::ProcessForNetwork( void )
{
	if( !Connect() )
	{
		return FALSE;
	}
	if( !Send() )
	{
		return FALSE;
	}
	if( !Recv() )
	{
		return FALSE;
	}
	return TRUE;
}
//U_LOGIN_OK_FOR_PLAYUSER_SEND
void MyPlayUserCom::U_LOGIN_OK_FOR_PLAYUSER_SEND( void )
{
	mSendData[0] = P_LOGIN_OK_FOR_PLAYUSER_SEND;
	mSendDataSize = S_LOGIN_OK_FOR_PLAYUSER_SEND;
	mRecvDataSize = 0;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
}
//U_REGISTER_USER_FOR_LOGIN_1_SEND
void MyPlayUserCom::U_REGISTER_USER_FOR_LOGIN_1_SEND(char tIP[16], char tID[MAX_USER_ID_LENGTH], int tUserSort, AUTH_INFO* tAuthInfo, char* tHWID)
{
	mSendData[0] = P_REGISTER_USER_FOR_LOGIN_1_SEND;
	CopyMemory(&mSendData[1], &tIP[0], 16);
	CopyMemory(&mSendData[17], &tID[0], MAX_USER_ID_LENGTH);
	CopyMemory(&mSendData[(17 + MAX_USER_ID_LENGTH)], &tUserSort, 4);
	CopyMemory(&mSendData[(17 + MAX_USER_ID_LENGTH + 4)], tAuthInfo, sizeof(AUTH_INFO));
	CopyMemory(&mSendData[(17 + MAX_USER_ID_LENGTH + 4 + sizeof(AUTH_INFO))], tHWID, HW_PROFILE_GUIDLEN);
	mSendDataSize = S_REGISTER_USER_FOR_LOGIN_1_SEND;
	mRecvDataSize = S_REGISTER_USER_FOR_LOGIN_RECV;
	while (TRUE)
	{
		if (ProcessForNetwork())
		{
			break;
		}
	}
	CopyMemory(&mRecv_Result, &mRecvData[1], 4);
	CopyMemory(&mRecv_PlayUserIndex, &mRecvData[5], 4);
}
//U_REGISTER_USER_FOR_LOGIN_2_SEND
void MyPlayUserCom::U_REGISTER_USER_FOR_LOGIN_2_SEND( int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH] )
{
	mSendData[0] = P_REGISTER_USER_FOR_LOGIN_2_SEND;
	CopyMemory( &mSendData[1], &tPlayUserIndex, 4 );
	CopyMemory( &mSendData[5], &tID[0], MAX_USER_ID_LENGTH );
	mSendDataSize = S_REGISTER_USER_FOR_LOGIN_2_SEND;
	mRecvDataSize = S_REGISTER_USER_FOR_LOGIN_RECV;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
	CopyMemory( &mRecv_Result, &mRecvData[1], 4 );
	CopyMemory( &mRecv_PlayUserIndex, &mRecvData[5], 4 );
}
//U_REGISTER_USER_FOR_LOGIN_3_SEND
void MyPlayUserCom::U_REGISTER_USER_FOR_LOGIN_3_SEND(int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO* tAvatarInfo)
{
	mSendData[0] = P_REGISTER_USER_FOR_LOGIN_3_SEND;
	CopyMemory(&mSendData[1], &tPlayUserIndex, 4);
	CopyMemory(&mSendData[5], &tID[0], MAX_USER_ID_LENGTH);
	CopyMemory(&mSendData[(5 + MAX_USER_ID_LENGTH)], tAvatarInfo, sizeof(AVATAR_INFO));
	mSendDataSize = S_REGISTER_USER_FOR_LOGIN_3_SEND;
	mRecvDataSize = S_REGISTER_USER_FOR_LOGIN_RECV;
	while (TRUE)
	{
		if (ProcessForNetwork())
		{
			break;
		}
	}
	CopyMemory(&mRecv_Result, &mRecvData[1], 4);
	CopyMemory(&mRecv_PlayUserIndex, &mRecvData[5], 4);
}
//U_UNREGISTER_USER_FOR_LOGIN_SEND
void MyPlayUserCom::U_UNREGISTER_USER_FOR_LOGIN_SEND( int tPlayUserIndex, char tID[MAX_USER_ID_LENGTH] )
{
	mSendData[0] = P_UNREGISTER_USER_FOR_LOGIN_SEND;
	CopyMemory( &mSendData[1], &tPlayUserIndex, 4 );
	CopyMemory( &mSendData[5], &tID[0], MAX_USER_ID_LENGTH );
	mSendDataSize = S_UNREGISTER_USER_FOR_LOGIN_SEND;
	mRecvDataSize = S_UNREGISTER_USER_FOR_LOGIN_RECV;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
}
//U_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND
void MyPlayUserCom::U_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND( void )
{
	mSendData[0] = P_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND;
	mSendDataSize = S_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND;
	mRecvDataSize = S_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
	CopyMemory( &mRecv_PresentUserNum, &mRecvData[1], 4 );
}
//U_BLOCK_USER_FOR_LOGIN_1_SEND
void MyPlayUserCom::U_BLOCK_USER_FOR_LOGIN_1_SEND( char tID[MAX_USER_ID_LENGTH] )
{
	mSendData[0] = P_BLOCK_USER_FOR_LOGIN_1_SEND;
	CopyMemory( &mSendData[1], &tID[0], MAX_USER_ID_LENGTH );
	mSendDataSize = S_BLOCK_USER_FOR_LOGIN_1_SEND;
	mRecvDataSize = S_BLOCK_USER_FOR_LOGIN_RECV;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
	CopyMemory( &mRecv_Result, &mRecvData[1], 4 );
}
void MyPlayUserCom::U_DEMAND_PROXY_SHOP_INFO_SEND(char* tID, char* tAvatarName)
{
	
	::memset(mSendData, 0, MAX_SEND_DATA_SIZE);
	mSendData[0] = P_DEMAND_PROXY_SHOP_INFO_SEND;
	CopyMemory(&mSendData[1], &tAvatarName[0], MAX_AVATAR_NAME_LENGTH);
	CopyMemory(&mSendData[1 + MAX_AVATAR_NAME_LENGTH], &tID[0], MAX_USER_ID_LENGTH);
	mSendDataSize = S_DEMAND_PROXY_SHOP_INFO_SEND;
	mRecvDataSize = S_DEMAND_PROXY_SHOP_INFO_RECV;
	while (TRUE)
	{
		if (ProcessForNetwork())
		{
			break;
		}
	}
	ZeroMemory(&mRecv_Result, sizeof(mRecv_Result));
	ZeroMemory(&mRecv_mProxyInfo, sizeof(mRecv_mProxyInfo));

	CopyMemory(&mRecv_Result, &mRecvData[1], 4);
	CopyMemory(&mRecv_mProxyInfo, &mRecvData[5], sizeof(PROXYSHOP_INFO));
}





MyCenterCom mCENTER_COM;

MyCenterCom::MyCenterCom( void )
{
}
//CONNECT
BOOL MyCenterCom::Connect( void )
{
	if( mCheckConnectState )
	{
		return TRUE;
	}

	int tConnectRecvCheck;
	char tConnectDataCheck;
	char tSendData[1000];
	int tSendDataSize;
	int tSendValue01;
	int tSendValue02;
	int tSendValue03;
	int tOKRecvCheck;
	char tOKDataCheck;

	mSocket = socket( AF_INET, SOCK_STREAM, 0 );
	if( mSocket < 0 )
	{
		return FALSE;
	}
	mAddress.sin_family = AF_INET;
	mAddress.sin_addr.s_addr = inet_addr( mIP );
	mAddress.sin_port = htons( mPort );
	if (connect (mSocket, (sockaddr*) &mAddress, sizeof (sockaddr_in)) < 0) 
	{
		closesocket( mSocket );
		return FALSE;
	}
	tConnectRecvCheck = recv( mSocket, &tConnectDataCheck, 1, 0 );
	if( tConnectRecvCheck != 1 )
	{
		closesocket( mSocket );
		return FALSE;
	}
	tSendData[0] = P_LOGIN_FOR_CENTER_SEND;
	tSendDataSize = S_LOGIN_FOR_CENTER_SEND;
	tSendValue01 = tSendDataSize;
	tSendValue02 = 0;
	while( tSendValue01 > 0 )
	{
		tSendValue03 = send( mSocket, &tSendData[tSendValue02], tSendValue01, 0 );
		if (tSendValue03 <= 0) {
			if(errno == EINTR)
				continue;
			closesocket (mSocket);
			return FALSE;
		}
		tSendValue01 -= tSendValue03;
		tSendValue02 += tSendValue03;
	}
	tOKRecvCheck = recv( mSocket, &tOKDataCheck, 1, 0 );
	if( tOKRecvCheck != 1 )
	{
		closesocket( mSocket );
		return FALSE;
	}
	mCheckConnectState = TRUE;
	return TRUE;
}
//SEND
BOOL MyCenterCom::Send( void )
{
	int tSendValue01;
	int tSendValue02;
	int tSendValue03;

	tSendValue01 = mSendDataSize;
	tSendValue02 = 0;
	while( tSendValue01 > 0 )
	{
		tSendValue03 = send( mSocket, &mSendData[tSendValue02], tSendValue01, 0 );
		if (tSendValue03 <= 0) 
		{
			if(errno == EINTR)
				continue;
			Close ();
			return FALSE;
		}
		tSendValue01 -= tSendValue03;
		tSendValue02 += tSendValue03;
	}
	return TRUE;
}
//RECV
BOOL MyCenterCom::Recv( void )
{
	fd_set readfds;
	int iResult = 0;
	int tRecvValue01;
	int tRecvValue02;

	if( mRecvDataSize > 0 )
	{
		tRecvValue01 = 0;
		while( TRUE )
		{
#if 0
			FD_ZERO (&readfds);
			FD_SET (mSocket, &readfds);
			struct timeval tv = {2, 0};

			if ((iResult = ::select (mSocket + 1, &readfds, NULL, NULL, &tv)) < 0) {
				if (errno == EINTR) continue;
				Close ();
				return FALSE;
			}

			if (iResult == 0) {
				LOG_TO_FILE ("!Tired of waiting for an answer from the PlayUser server to give up.\n");
				LOG_TO_FILE_2 ("\t\t\tin (%s - %d).\n", __FILE__, __LINE__);
				Close ();
				return FALSE;
			}

			if (FD_ISSET (mSocket, &readfds)) {
#endif
				tRecvValue02 = ::recv (mSocket, &mRecvData[tRecvValue01], mRecvDataSize - tRecvValue01, 0);
				if( tRecvValue02 <= 0 )
				{
					if(errno == EINTR)
						continue;
					//if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
					Close();
					return FALSE;
					//}
				}
				tRecvValue01 += tRecvValue02;
				if( tRecvValue01 == mRecvDataSize )
				{
					break;
				}
#if 0
			}
#endif
		}
	}

	return TRUE;
}
//CLOSE
void MyCenterCom::Close( void )
{
	if( !mCheckConnectState )
	{
		return;
	}
	mCheckConnectState = FALSE;
	closesocket( mSocket );
}
//INIT
BOOL MyCenterCom::Init( char tIP[16], int tPort )
{
	mCheckConnectState = FALSE;
	strcpy( mIP, tIP );
	mPort = tPort;
	if( !Connect() )
	{
		return FALSE;
	}
	return TRUE;
}
//FREE
void MyCenterCom::Free( void )
{
	Close();
}
//PROCESS_FOR_NETWORK
BOOL MyCenterCom::ProcessForNetwork( void )
{
	if( !Connect() )
	{
		
		return FALSE;
	}
	if( !Send() )
	{
		
		return FALSE;
	}
	if( !Recv() )
	{
		
		return FALSE;
	}

	return TRUE;
}
//U_LOGIN_OK_FOR_CENTER_SEND
void MyCenterCom::U_LOGIN_OK_FOR_CENTER_SEND( void )
{
	mSendData[0] = P_LOGIN_OK_FOR_CENTER_SEND;
	mSendDataSize = S_LOGIN_OK_FOR_CENTER_SEND;
	mRecvDataSize = 0;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
}
//U_GET_ZONE_SERVER_INFO_1
void MyCenterCom::U_GET_ZONE_SERVER_INFO_1( int tZoneNumber )
{
	mSendData[0] = P_GET_ZONE_SERVER_INFO_1;
	CopyMemory( &mSendData[1], &tZoneNumber, 4 );
	mSendDataSize = S_GET_ZONE_SERVER_INFO_1;
	mRecvDataSize = S_GET_ZONE_SERVER_INFO_1_RESULT;
	while( TRUE )
	{
		if( ProcessForNetwork() )
		{
			break;
		}
	}
	CopyMemory( &mRecv_Result, &mRecvData[1], 4 );
	CopyMemory( &mRecv_IP[0], &mRecvData[5], 16 );
	CopyMemory( &mRecv_Port, &mRecvData[21], 4 );
}
#include "Shengming.h"

MyUser *mUSER = NULL;

MyUser::MyUser( void )
{
	mBUFFER_FOR_SEND = NULL;
	mBUFFER_FOR_RECV = NULL;
}
//INIT
BOOL MyUser::Init( int tSendBufferSize, int tRecvBufferSize )
{
	mCheckConnectState = FALSE;
	mBUFFER_FOR_SEND = (char *) GlobalAlloc( GMEM_FIXED, tSendBufferSize );
	if( mBUFFER_FOR_SEND == NULL )
	{
		return FALSE;
	}
	mBUFFER_FOR_RECV = (char *) GlobalAlloc( GMEM_FIXED, tRecvBufferSize );
	if( mBUFFER_FOR_RECV == NULL )
	{
		return FALSE;
	}
	return TRUE;
}
//FREE
void MyUser::Free( void )
{
	if( mBUFFER_FOR_SEND != NULL )
	{
		GlobalFree( mBUFFER_FOR_SEND );
		mBUFFER_FOR_SEND = NULL;
	}
	if( mBUFFER_FOR_RECV != NULL )
	{
		GlobalFree( mBUFFER_FOR_RECV );
		mBUFFER_FOR_RECV = NULL;
	}
}
//SEND
void MyUser::Send( BOOL tCheckValidBuffer, char *tBuffer, int tBufferSize )
{
	int tSendValue01;

	if( !mCheckConnectState )
	{
		return;
	}

	if (tCheckValidBuffer)
	{
		if (mTotalSendSize < 0)
		{
			mTotalSendSize = 0;
		}
		MoveMemory(&mBUFFER_FOR_SEND[mTotalSendSize], &tBuffer[0], tBufferSize);
		mTotalSendSize += tBufferSize;
	}
	while (mTotalSendSize > 0)
	{
		tSendValue01 = send(mSocket, &mBUFFER_FOR_SEND[0], mTotalSendSize, 0);
		if (tSendValue01 == SOCKET_ERROR)
		{
			if (WSAGetLastError() == WSAEWOULDBLOCK)
			{
				return;
			}
			Quit(2002);
			return;
		}
		if ((mTotalSendSize - tSendValue01) > 0)
		{
			MoveMemory(&mBUFFER_FOR_SEND[0], &mBUFFER_FOR_SEND[tSendValue01], (mTotalSendSize - tSendValue01));
		}
		mTotalSendSize -= tSendValue01;
		if (mTotalSendSize < 0)
		{
			mTotalSendSize = 0;
		}
	}
}
#if 0
void MyUser::Send(BOOL tCheckValidBuffer, char* tBuffer, int tBufferSize)
{
	int nResult = 0;
	if (!mCheckConnectState)
	{
		return;
	}

	int tSendValue01;

	if (tCheckValidBuffer)
	{
		if ((MAX_SEND_BUFFER_SIZE - mTotalSendSize) < tBufferSize)
		{
			__LogMgr()->Log("!Zone[%d], Send buffer full\n", mZoneServerNumber);
			Quit(2001);
			return;
		}
		CopyMemory(&mBUFFER_FOR_SEND[mTotalSendSize], &tBuffer[0], tBufferSize);
		mTotalSendSize += tBufferSize;
	}
	while (mTotalSendSize > 0)
	{

		tSendValue01 = send(mSocket, &mBUFFER_FOR_SEND[0], mTotalSendSize, 0);
		if (tSendValue01 == SOCKET_ERROR)
		{
			if (WSAGetLastError() == WSAEWOULDBLOCK)
			{
				return;
			}
			Quit(2002);
			return;
		}
		MoveMemory(&mBUFFER_FOR_SEND[0], &mBUFFER_FOR_SEND[tSendValue01], (mTotalSendSize - tSendValue01));
		mTotalSendSize -= tSendValue01;
	}
}
#endif // 0

//QUIT
void MyUser::Quit( int tSort )
{
	if( !mCheckConnectState )
	{
		return;
	}

	char tempString01[1000];

	if( tSort != 0 )
	{
		if( ( mCheckServerType != 3 ) && ( mCheckServerType != 4 ) && ( mCheckServerType != 5 ) )
		{
			sprintf( tempString01, "[ABNORMAL_FREE-(%d)]::[SERVER_IP](%s),[SERVER_TYPE](%d),[SERVER_NUMBER](%d)", tSort, &mIP[0], mCheckServerType, mZoneServerNumber);
			__LogMgr()->Log ("![%s] : error(%s)\n", __FUNCTION__, tempString01);
			//mSERVER.WRITE_FOR_ERROR( &tempString01[0] );
		}
	}
	mTotalRecvSize = 0;
	mTotalSendSize = 0;
	mCheckServerType = -1;
	mZoneServerNumber = -1;
	mCheckConnectState = FALSE;
	closesocket( mSocket );
}
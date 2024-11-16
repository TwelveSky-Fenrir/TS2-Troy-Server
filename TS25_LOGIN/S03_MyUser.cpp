#include "Shengming.h"

MyUser* mUSER = NULL;

MyUser::MyUser( void )
{
	mBUFFER_FOR_SEND = NULL;
	mBUFFER_FOR_RECV = NULL;
}
//INIT
BOOL MyUser::Init( int tSendBufferSize, int tRecvBufferSize )
{
	mCheckConnectState = FALSE;
	mBUFFER_FOR_SEND = (char*)GlobalAlloc(GMEM_FIXED, tSendBufferSize);
	if( mBUFFER_FOR_SEND == NULL )
	{
		return FALSE;
	}
    mBUFFER_FOR_RECV = (char*)GlobalAlloc(GMEM_FIXED, tRecvBufferSize);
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
		GlobalFree(mBUFFER_FOR_SEND);
		mBUFFER_FOR_SEND = NULL;
	}
	if( mBUFFER_FOR_RECV != NULL )
	{
		GlobalFree(mBUFFER_FOR_RECV);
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
			Quit(__FILE__, __FUNCTION__, __LINE__);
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
//QUIT
void MyUser::Quit(const char* tFileName, const char* tFuncName, int tLine)
{
	if( !mCheckConnectState )
	{
		return;
	}
	mCheckConnectState = FALSE;
	if( ( mCheckValidState ) && ( mMoveZoneResult == 0 ) )
	{
		mPLAYUSER_COM.U_UNREGISTER_USER_FOR_LOGIN_SEND( mPlayUserIndex, &uID[0] );
	}
	mTotalRecvSize = 0;
	mTotalSendSize = 0;
	mCheckValidState = FALSE;
	closesocket( mSocket );

	//__LogMgr()->Log("![%s] : %s : %s : %d\n", tFuncName, uID, tFileName, tLine);
	//__LogMgr()->Log("=> Close Connection From : uID[%s] uIP[%s]\n", uID, mIP);
}
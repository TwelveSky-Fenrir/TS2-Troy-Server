#pragma once

typedef struct
{
	void (*PROC)( int tUserIndex );
}
WORKER_FUNCTION;
extern WORKER_FUNCTION W_FUNCTION[256];

void W_ZONE_FOR_EXTRA_SEND( int tUserIndex );
void W_ZONE_OK_FOR_EXTRA_SEND( int tUserIndex );
void W_GUILD_WORK_FOR_EXTRA_SEND( int tUserIndex );
void W_GET_CASH_SIZE_FOR_EXTRA_SEND( int tUserIndex );
void W_BUY_CASH_ITEM_FOR_EXTRA_SEND( int tUserIndex );
void W_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_SEND( int tUserIndex );
void W_GET_CASH_ITEM_INFO_FOR_EXTRA_SEND( int tUserIndex );

class MyWork
{

public :
	int mWorkerPacketSize[256];

	MyWork( void );
	BOOL Init( void );
	void Free( void );

};
extern MyWork mWORK;
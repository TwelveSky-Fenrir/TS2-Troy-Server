#pragma once

typedef struct
{
	void (*PROC)( int tUserIndex );
}
WORKER_FUNCTION;
extern WORKER_FUNCTION W_FUNCTION[256];


void W_LOGIN_FOR_CENTER_SEND( int tUserIndex );
void W_LOGIN_OK_FOR_CENTER_SEND( int tUserIndex );
void W_GET_ZONE_SERVER_INFO_1( int tUserIndex );

void W_ZONE_FOR_CENTER_SEND( int tUserIndex );
void W_ZONE_OK_FOR_CENTER_SEND( int tUserIndex );
void W_DEMAND_BROADCAST_INFO( int tUserIndex );
void W_ZONE_FOR_CENTER_CONNECTION_SEND( int tUserIndex);
void W_UPDATE_CASH_ITEM_INFO_FOR_CENTER( int tUserIndex );

//DEFINE
class MyWork
{

public :

	int mWorkerPacketSize[256];

	MyWork( void );

	BOOL Init( void );
	void Free( void );

};
extern MyWork mWORK;

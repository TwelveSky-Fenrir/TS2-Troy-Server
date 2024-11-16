#include "Shengming.h"

MyTransfer mTRANSFER;

MyTransfer::MyTransfer( void )
{
}
//INIT
BOOL MyTransfer::Init( void )
{
	return TRUE;
}
//FREE
void MyTransfer::Free( void )
{
}
//B_CONNECT_OK
void MyTransfer::B_CONNECT_OK( void )
{
	mOriginal[0] = 0;
	mOriginalSize = 1;
}
//B_LOGIN_FOR_CENTER_RECV
void MyTransfer::B_LOGIN_FOR_CENTER_RECV( void )
{
	mOriginal[0] = P_LOGIN_FOR_CENTER_RECV;
	mOriginalSize = S_LOGIN_FOR_CENTER_RECV;
}
//B_GET_ZONE_SERVER_INFO_1_RESULT
void MyTransfer::B_GET_ZONE_SERVER_INFO_1_RESULT( int tResult, char tIP[16], int tPort )
{
	mOriginal[0] = P_GET_ZONE_SERVER_INFO_1_RESULT;
	CopyMemory( &mOriginal[1], &tResult, 4 );
	CopyMemory( &mOriginal[5], &tIP[0], 16 );
	CopyMemory( &mOriginal[21], &tPort, 4 );
	mOriginalSize = S_GET_ZONE_SERVER_INFO_1_RESULT;
}
//B_ZONE_FOR_CENTER_RECV
void MyTransfer::B_ZONE_FOR_CENTER_RECV( void )
{
	mOriginal[0] = P_ZONE_FOR_CENTER_RECV;
	mOriginalSize = S_ZONE_FOR_CENTER_RECV;
}
//B_TOTAL_ZONE_CONNECTION_INFO
void MyTransfer::B_TOTAL_ZONE_CONNECTION_INFO( ZONE_CONNECTION_INFO *tZoneConnectionInfo )
{
	mOriginal[0] = P_TOTAL_ZONE_CONNECTION_INFO;
	CopyMemory( &mOriginal[1], tZoneConnectionInfo, sizeof( ZONE_CONNECTION_INFO ) );
	mOriginalSize = S_TOTAL_ZONE_CONNECTION_INFO;
}
//B_WORLD_INFO
void MyTransfer::B_WORLD_INFO( WORLD_INFO *tWorldInfo, TRIBE_INFO *tTribeInfo)
{
	mOriginal[0] = P_WORLD_INFO;
	CopyMemory( &mOriginal[1], tWorldInfo, sizeof(WORLD_INFO));
	CopyMemory( &mOriginal[( 1 + sizeof(WORLD_INFO))], tTribeInfo, sizeof(TRIBE_INFO) );
	mOriginalSize = S_WORLD_INFO;
}
#if 0
void MyTransfer::B_WORLD_INFO2( WORLD_INFO *tWorldInfo, TRIBE_INFO *tTribeInfo )
{
	mOriginal2[0] = P_WORLD_INFO;
	CopyMemory( &mOriginal2[1], tWorldInfo, sizeof( WORLD_INFO ) );
	CopyMemory( &mOriginal2[( 1 + sizeof( WORLD_INFO ) )], tTribeInfo, sizeof( TRIBE_INFO ) );
	mOriginalSize2 = S_WORLD_INFO;
}
#endif
//B_ZONE_CONNECTION_INFO
void MyTransfer::B_ZONE_CONNECTION_INFO( int tZoneNumber, char tIP[16], int tPort )
{
	mOriginal[0] = P_ZONE_CONNECTION_INFO;
	CopyMemory( &mOriginal[1], &tZoneNumber, 4 );
	CopyMemory( &mOriginal[5], &tIP[0], 16 );
	CopyMemory( &mOriginal[21], &tPort, 4 );
	mOriginalSize = S_ZONE_CONNECTION_INFO;
}
//B_BROADCAST_INFO
void MyTransfer::B_BROADCAST_INFO( int tInfoSort, BYTE tInfoData[MAX_BROADCAST_INFO_SIZE] )
{
	mOriginal[0] = P_BROADCAST_INFO;
	CopyMemory( &mOriginal[1], &tInfoSort, 4 );
	CopyMemory( &mOriginal[5], &tInfoData[0], MAX_BROADCAST_INFO_SIZE );
	mOriginalSize = S_BROADCAST_INFO;
}
//B_NOTICE
void MyTransfer::B_NOTICE( char tContent[MAX_CHAT_CONTENT_LENGTH], int tTribe )
{
	mOriginal[0] = P_NOTICE;
	CopyMemory( &mOriginal[1], &tContent[0], MAX_CHAT_CONTENT_LENGTH );
	CopyMemory( &mOriginal[( 1 + MAX_CHAT_CONTENT_LENGTH )], &tTribe, 4 );
	mOriginalSize = S_NOTICE;
}
void MyTransfer::B_UPDATE_CASH_ITEM_INFO_FOR_ZONE() 
{
    mOriginal[0] = P_UPDATE_CASH_ITEM_INFO_FOR_ZONE;
    mOriginalSize = S_UPDATE_CASH_ITEM_INFO_FOR_ZONE;
}
void MyTransfer::B_TOWER_INFO(TOWER_INFO* tTowerInfo) 
{
    mOriginal[0] = 32;
	CopyMemory(&mOriginal[1], tTowerInfo, sizeof(TOWER_INFO));
    mOriginalSize = 1 + sizeof(TOWER_INFO);
}
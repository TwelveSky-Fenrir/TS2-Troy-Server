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
//B_ZONE_FOR_EXTRA_RECV
void MyTransfer::B_ZONE_FOR_EXTRA_RECV(int tVersion, const int tCashItemInfo[4][14][10][4])
{
	mOriginal[0] = P_ZONE_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tVersion, 4 );
	CopyMemory( &mOriginal[5], tCashItemInfo, 8960 );
	mOriginalSize = S_ZONE_FOR_EXTRA_RECV;
} // @
//B_GUILD_WORK_FOR_EXTRA_RECV
void MyTransfer::B_GUILD_WORK_FOR_EXTRA_RECV( int tResult, GUILD_INFO *tGuildInfo )
{
	mOriginal[0] = P_GUILD_WORK_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tResult, 4 );
	CopyMemory( &mOriginal[5], tGuildInfo, sizeof( GUILD_INFO ) );
	mOriginalSize = S_GUILD_WORK_FOR_EXTRA_RECV;
}
//B_GET_CASH_SIZE_FOR_EXTRA_RECV
void MyTransfer::B_GET_CASH_SIZE_FOR_EXTRA_RECV( int tCash)
{
	mOriginal[0] = P_GET_CASH_SIZE_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tCash, 4 );
	mOriginalSize = S_GET_CASH_SIZE_FOR_EXTRA_RECV;
}
//B_BUY_CASH_ITEM_FOR_EXTRA_RECV
void MyTransfer::B_BUY_CASH_ITEM_FOR_EXTRA_RECV( int tResult, int tCash, int tCost )
{
	mOriginal[0] = P_BUY_CASH_ITEM_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tResult, 4 );
	CopyMemory( &mOriginal[5], &tCash, 4 );
	CopyMemory( &mOriginal[9], &tCost, 4 );
	mOriginalSize = S_BUY_CASH_ITEM_FOR_EXTRA_RECV;
}
void MyTransfer::B_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV( int tResult )
{
	mOriginal[0] = P_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tResult, 4 );
	mOriginalSize = S_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV;
}

void MyTransfer::B_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV( int tResult, int tVersion, const int tCashItemInfo[4][14][10][4] )
{
	mOriginal[0] = P_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV;
	CopyMemory( &mOriginal[1], &tResult, 4 );
	CopyMemory( &mOriginal[5], &tVersion, 4 );
	CopyMemory( &mOriginal[9], tCashItemInfo, 8960 );
	mOriginalSize = S_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV;
}
#pragma once

#define MAX_TRANSFER_BUFFER_SIZE									50000

class MyTransfer
{

public :
	BYTE mOriginal[MAX_TRANSFER_BUFFER_SIZE];
	DWORD mOriginalSize;


	MyTransfer( void );
	BOOL Init( void );
	void Free( void );
	void B_CONNECT_OK( void );
    void B_ZONE_FOR_EXTRA_RECV(int tVersion, const int tCashItemInfo[4][14][10][4]);
	void B_GUILD_WORK_FOR_EXTRA_RECV( int tResult, GUILD_INFO *tGuildInfo );
	void B_GET_CASH_SIZE_FOR_EXTRA_RECV( int tCash );
	void B_BUY_CASH_ITEM_FOR_EXTRA_RECV( int tResult, int tCash, int tCost );
    void B_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV( int tResult );
    void B_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV( int tResult, int tVersion, const int tCashItemInfo[4][14][10][4] );
};
extern MyTransfer mTRANSFER;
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
	//-------------//
	//CENTER->LOGIN//
	//-------------//
	void B_LOGIN_FOR_CENTER_RECV( void );
	void B_GET_ZONE_SERVER_INFO_1_RESULT( int tResult, char tIP[16], int tPort );
	//------------//
	//CENTER->ZONE//
	//------------//
	void B_ZONE_FOR_CENTER_RECV( void );
	void B_TOTAL_ZONE_CONNECTION_INFO( ZONE_CONNECTION_INFO *tZoneConnectionInfo );
	void B_WORLD_INFO( WORLD_INFO *tWorldInfo, TRIBE_INFO *tTribeInfo);
	//void B_WORLD_INFO2( WORLD_INFO *tWorldInfo, TRIBE_INFO *tTribeInfo );
	void B_ZONE_CONNECTION_INFO( int tZoneNumber, char tIP[16], int tPort );
	void B_BROADCAST_INFO( int tInfoSort, BYTE tInfoData[MAX_BROADCAST_INFO_SIZE] );
	void B_NOTICE( char tContent[MAX_CHAT_CONTENT_LENGTH], int tTribe );
	void B_SET_EVENT( int tEventSort, int tEventValue );
    void B_UPDATE_CASH_ITEM_INFO_FOR_ZONE();
	void B_TOWER_INFO(TOWER_INFO* tTowerInfo);

};
extern MyTransfer mTRANSFER;
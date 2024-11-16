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
	void B_ZONE_FOR_RELAY_RECV( void );
	void B_BROADCAST_DATA( int tSort, BYTE tData[MAX_BROADCAST_DATA_SIZE] );

};
extern MyTransfer mTRANSFER;
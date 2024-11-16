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
	void B_CONNECT_OK( int tRandomNumber, int tMaxPlayerNum, int tGagePlayerNum, int tPresentPlayerNum );
	void B_LOGIN_RECV(int tResult, char tID[MAX_USER_ID_LENGTH], int tUserSort, int tSecondLoginSort, char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH] );
	void B_USER_AVATAR_INFO( AVATAR_INFO *tAvatarInfo );
	void B_CREATE_MOUSE_PASSWORD_RECV( int tResult, char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH] );
	void B_CHANGE_MOUSE_PASSWORD_RECV( int tResult, char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH] );
	void B_LOGIN_MOUSE_PASSWORD_RECV( int tResult );
	void B_LOGIN_SECRET_CARD_RECV( int tResult );
	void B_CREATE_AVATAR_RECV( int tResult, AVATAR_INFO *tAvatarInfo );
	void B_DELETE_AVATAR_RECV( int tResult );
	void B_CHANGE_AVATAR_NAME_RECV( int tResult );
	void B_DEMAND_GIFT_RECV( int tResult, int tGiftInfo[10][2] );
	void B_WANT_GIFT_RECV( int tResult );
	void B_DEMAND_ZONE_SERVER_INFO_1_RESULT(int tResult, char tIP[16], int tPort, int tZone);
	void B_DEMAND_WEBMALL_SEND(int tResult, int tWebMallPoints, int WebMallPageCount, NEWWEBMALL_INFO* WebMallInfo);
	void B_BUY_WEBMALL_SEND(int tResult, int tWebMallPoints);
	void B_ACCOUNT_CREATE_RECV(int tResult);

};
extern MyTransfer mTRANSFER;

#pragma once

#define MAX_TRANSFER_BUFFER_SIZE									50000

class MyTransfer
{

public :

	BYTE mOriginal[MAX_TRANSFER_BUFFER_SIZE];
	DWORD mOriginalSize;

	BYTE mOriginal2[MAX_TRANSFER_BUFFER_SIZE];
	DWORD mOriginalSize2;

	MyTransfer( void );

	BOOL Init( void );
	void Free( void );

	void B_CONNECT_OK( void );
	//---------------//
	//PLAYUSER->LOGIN//
	//---------------//
	void B_LOGIN_FOR_PLAYUSER_RECV( void );
	void B_REGISTER_USER_FOR_LOGIN_RECV( int tResult, int tPlayUserIndex );
	void B_UNREGISTER_USER_FOR_LOGIN_RECV( void );
	void B_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV( int tPresentUserNum );
	void B_BLOCK_USER_FOR_LOGIN_RECV( int tResult );
	//--------------//
	//PLAYUSER->ZONE//
	//--------------//
	void B_ZONE_FOR_PLAYUSER_RECV( void );
	void B_REGISTER_USER_FOR_ZONE_0_RECV( int tResult, int tPlayUserIndex );
	void B_REGISTER_USER_FOR_ZONE_1_RECV( int tResult, int tUserSort, AVATAR_INFO *tAvatarInfo, int tEffectValue[MAX_AVATAR_EFFECT_SORT_NUM][2], int tCheckFirstZone, AUTH_INFO *tAuthInfo ); 
	void B_REGISTER_USER_FOR_ZONE_2_RECV( int tResult );
	void B_REGISTER_USER_FOR_ZONE_3_RECV( int tResult );
	void B_UNREGISTER_USER_FOR_ZONE_RECV( void );
	void B_FIND_AVATAR_FOR_ZONE_RECV( int tZoneNumber, int tTribe );
	void B_TRIBE_BANK_INFO_SAVE_RECV( void );
	void B_TRIBE_BANK_INFO_VIEW_RECV( int tResult, int tTribeBankInfo[MAX_TRIBE_BANK_SLOT_NUM] );
	void B_TRIBE_BANK_INFO_LOAD_RECV( int tResult, int tMoney );
	void B_BLOCK_USER_FOR_ZONE_RECV( int tResult );
	void B_CHECK_KILL_OTHER_TRIBE_RECV( int tResult );
	void B_REGISTER_PROXY_SHOP_INFO_RECV(int tResult);
	void B_DEMAND_PROXY_SHOP_INFO_RECV(int tResult, PROXYSHOP_INFO* tProxyInfo);
	void B_ADD_USER_CASH_RECV(int tResult);
	void B_DEMAND_HERO_RANK_INFO_RECV(int tResult, HERO_RANKING_INFO* mHeroRank, int tClaimState[4][10]);
	void B_CHANGE_HERO_RANK_INFO_RECV(int tResult);
	
};
extern MyTransfer mTRANSFER;
#pragma once

#include "..\include\cts_mysql.h"

class MyDB
{

private :
	CMyDB mDATA;
	CMyDB mThread;

	void MakeQueryForSave( int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO *tAvatarInfo);

public :

	MyDB( void );
	BOOL Init();
	void Free();
	BOOL DB_PROCESS_01( char tID[MAX_USER_ID_LENGTH], char *tIp );
	BOOL DB_PROCESS_02( char tID[MAX_USER_ID_LENGTH] );
	BOOL DB_PROCESS_03( int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO *tAvatarInfo, AUTH_INFO *tAuthInfo );
	BOOL DB_PROCESS_05( int tUserNum );
	BOOL BanAccount( char tID[MAX_USER_ID_LENGTH] );
	BOOL BanAccountWithHWID(char tID[MAX_USER_ID_LENGTH], int tPlayUserIndex);
	BOOL DB_PROCESS_10( TRIBE_INFO *tTribeInfo );
	BOOL DB_PROCESS_16(int tFaction, int tFactionPoint);
	BOOL DB_PROCESS_17(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char* tProxyShopInfo, int tMoney, int tMoney2, char* tProxyShopSocketInfo);
	BOOL DB_PROCESS_18(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], PROXYSHOP_INFO* tProxyInfo);
	BOOL DB_PROCESS_19(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char* tProxyShopInfo, int tMoney, int tMoney2, char* tProxyShopSocketInfo);
	BOOL DB_PROCESS_20(char* tID, int tAmount);
	BOOL DB_PROCESS_22(int tSort, HERO_RANKING_INFO* mHeroRank, char* tAvatarName, int tHeroPoints, int tTribeForInsert, int tClaimState[4][10]);
};
extern MyDB mDB;
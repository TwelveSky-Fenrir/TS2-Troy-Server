#pragma once

#include "..\include\cts_mysql.h"

class MyDB
{

private :
	CMyDB mDATA;

	void MakeQueryForInsert( int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO *tAvatarInfo );

public :

	MyDB( void );
	BOOL Init( void );
	void Free( void );
	BOOL DB_PROCESS_01( void );
	void GetAccountInfo( char tIP[16], char tID[MAX_USER_ID_LENGTH], char tPassword[MAX_USER_PASSWORD_LENGTH], char uID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH], int *tUserSort, int *tSaveMoney, int* tSaveMoney2, int tSaveItem[MAX_SAVE_ITEM_SLOT_NUM][4], int tSaveSocket[MAX_SAVE_ITEM_SLOT_NUM][MAX_SOCKETSYSTEM_ARRAY], AVATAR_INFO tAvatarInfo[MAX_USER_AVATAR_NUM], AUTH_INFO *tAuthInfo, int *tResult);
	BOOL DB_PROCESS_03( char tID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH] );
	void CreateCharacter( int tUserIndex, int tAvatarPost, AVATAR_INFO *tAvatarInfo, int *tResult );
	BOOL DeleteCharacter( int tUserIndex, int tAvatarPost );
	void ChangeCharacterName( char tID[MAX_USER_ID_LENGTH], int tAvatarPost, char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tChangeAvatarName[MAX_AVATAR_NAME_LENGTH], int *tResult );
	BOOL DB_PROCESS_08( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tInventory[2][MAX_INVENTORY_SLOT_NUM][6] );
	BOOL DB_PROCESS_09( char tID[MAX_USER_ID_LENGTH], int tGiftInfo[10][2] );
	BOOL DB_PROCESS_10(char tID[MAX_USER_ID_LENGTH], int tGiftInfo[10][2]);
	BOOL DB_PROCESS_11( char tID[MAX_USER_ID_LENGTH], int tSaveItem[MAX_SAVE_ITEM_SLOT_NUM][4] );
	BOOL DB_PROCESS_12( WORLD_INFO *tWorldInfo );
	BOOL GetTribeInfo( TRIBE_INFO *tTribeInfo );
	BOOL DB_PROCESS_15(int aTribe);
	BOOL CreateAutoAccount(char* tID, char* tPassword);
	BOOL CreateGiftAccount(char* tID);
	BOOL DB_PROCESS_22(char* tID, int uGameWebMallCash);
	BOOL DeleteProxyShopData(char* tID, char* tAvatarName);
	BOOL UpdateProxyShopData(char* tID, char* tAvatarName, char* tAvatarChangeName);
	BOOL UpdateHeroRank(char* tAvatarName, char* tAvatarChangeName);
	BOOL BanAccount(char* tID);

};
extern MyDB mDB;
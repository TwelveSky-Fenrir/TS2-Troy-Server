#pragma once

#include "..\include\cts_mysql.h"

class MyDB
{
private :
	CMyDB mDATA;

public :
	MyDB( void );
	BOOL Init( void );
	void Free( void );
	BOOL DB_PROCESS_01( char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tGuildName[MAX_GUILD_NAME_LENGTH], int tGuildRole, char tCallName[MAX_CALL_NAME_LENGTH] );
	BOOL DB_PROCESS_02( char tGuildName[MAX_GUILD_NAME_LENGTH] );
	BOOL DB_PROCESS_03( char tGuildName[MAX_GUILD_NAME_LENGTH], char tMasterName[MAX_AVATAR_NAME_LENGTH] );
	BOOL DB_PROCESS_04( char tGuildName[MAX_GUILD_NAME_LENGTH], GUILD_INFO *tGuildInfo );
	BOOL DB_PROCESS_05( char tGuildName[MAX_GUILD_NAME_LENGTH], GUILD_INFO *tGuildInfo );
	BOOL DB_PROCESS_06( char tGuildName[MAX_GUILD_NAME_LENGTH] );
	BOOL DB_PROCESS_07( char tID[MAX_USER_ID_LENGTH], int *tCash );
	BOOL DB_PROCESS_08( char tID[MAX_USER_ID_LENGTH], int tCash );

	BOOL DB_PROCESS_09(char tGuildName[MAX_GUILD_NAME_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tAvatarName2[MAX_AVATAR_NAME_LENGTH], char tAvatarName3[MAX_AVATAR_NAME_LENGTH]);

};
extern MyDB mDB;
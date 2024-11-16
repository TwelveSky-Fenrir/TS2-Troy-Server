#pragma once

#include <list>
#include "..\include\cts_mysql.h"

class MyDB
{
	private :
		CMyDB mDATA;

	public :

		MyDB( void );
		BOOL Init( void );
		void Free( void );
		BOOL DB_PROCESS_01( WORLD_INFO *tWorldInfo , TOWER_INFO *tTowerInfo);
		BOOL DB_PROCESS_02( WORLD_INFO *tWorldInfo );
		BOOL DB_PROCESS_03( int tTribe );
		BOOL DB_PROCESS_04( int tSort, int tTribe );
		BOOL DB_PROCESS_05( int tDate, int tTribe );
		BOOL DB_PROCESS_06( int tSort, int tDate, int tValue );
		BOOL DB_PROCESS_07( int tSort, int tAlliance01, int tAlliance02 );
		BOOL DB_PROCESS_08( int tSort, int tValue );
		BOOL DB_PROCESS_09( int tSort, int tValue );
		BOOL DB_PROCESS_10( TRIBE_INFO *tTribeInfo );
		BOOL DB_PROCESS_11( TRIBE_INFO *tTribeInfo );
		BOOL DB_PROCESS_12(int up_check);
		BOOL DB_PROCESS_14();
		BOOL DB_PROCESS_15();

		BOOL DB_PROCESS_16(int tTowerSort, int tTowerValue);

};
extern MyDB mDB;
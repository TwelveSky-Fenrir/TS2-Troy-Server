#include "Shengming.h"

MyDB mDB;

MyDB::MyDB( void )
{

}
//INIT
BOOL MyDB::Init( void )
{
	if (!mDATA.Init(mSERVER_INFO.mDB_1_IP, mSERVER_INFO.mDB_1_PORT, DATABASE_NAME, mSERVER_INFO.mDB_1_ID, mSERVER_INFO.mDB_1_PASSWORD))
	{
		return FALSE;
	}

	return TRUE;
}

void MyDB::Free( void )
{

}

BOOL MyDB::DB_PROCESS_01( WORLD_INFO *tWorldInfo, TOWER_INFO *tTowerInfo )
{
	sprintf( mDATA.mQUERY, "select mZone38WinTribe,mTribe1Symbol,mTribe2Symbol,mTribe3Symbol,mTribe4Symbol,mMonsterSymbol,mTribe1Point,mTribe2Point,mTribe3Point,mTribe4Point,mCloseTime,mCloseTribe,mPossibleAlliance01Date,mPossibleAlliance01Info,mPossibleAlliance02Date,mPossibleAlliance02Info,mPossibleAlliance03Date,mPossibleAlliance03Info,mPossibleAlliance04Date,mPossibleAlliance04Info,mAlliance0101,mAlliance0102,mAlliance0201,mAlliance0202,mTribe1VoteState,mTribe2VoteState,mTribe3VoteState,mTribe4VoteState,mClose1VoteState,mClose2VoteState,mClose3VoteState,mClose4VoteState,mTribe4QuestDate,mTribe4QuestState,mTribe4QuestName,mTribe1Tower1,mTribe1Tower2,mTribe1Tower3,mTribe2Tower1,mTribe2Tower2,mTribe2Tower3,mTribe3Tower1,mTribe3Tower2,mTribe3Tower3,mTribe4Tower1,mTribe4Tower2,mTribe4Tower3 from %s where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tWorldInfo->mZone038WinTribe = mDATA.GetInt(1);
	tWorldInfo->mTribe1Symbol = mDATA.GetInt(2);
	tWorldInfo->mTribe2Symbol = mDATA.GetInt(3);
	tWorldInfo->mTribe3Symbol = mDATA.GetInt(4);
	tWorldInfo->mTribe4Symbol = mDATA.GetInt(5);
	tWorldInfo->mMonsterSymbol = mDATA.GetInt(6);
	tWorldInfo->mTribePoint[0] = mDATA.GetInt(7);
	tWorldInfo->mTribePoint[1] = mDATA.GetInt(8);
	tWorldInfo->mTribePoint[2] = mDATA.GetInt(9);
	tWorldInfo->mTribePoint[3] = mDATA.GetInt(10);
	tWorldInfo->mTribeCloseInfo[0] = mDATA.GetInt(11);
	tWorldInfo->mTribeCloseInfo[1] = mDATA.GetInt(12);
	tWorldInfo->mPossibleAllianceInfo[0][0] = mDATA.GetInt(13);
	tWorldInfo->mPossibleAllianceInfo[0][1] = mDATA.GetInt(14);
	tWorldInfo->mPossibleAllianceInfo[1][0] = mDATA.GetInt(15);
	tWorldInfo->mPossibleAllianceInfo[1][1] = mDATA.GetInt(16);
	tWorldInfo->mPossibleAllianceInfo[2][0] = mDATA.GetInt(17);
	tWorldInfo->mPossibleAllianceInfo[2][1] = mDATA.GetInt(18);
	tWorldInfo->mPossibleAllianceInfo[3][0] = mDATA.GetInt(19);
	tWorldInfo->mPossibleAllianceInfo[3][1] = mDATA.GetInt(20);
	tWorldInfo->mAllianceState[0][0] = mDATA.GetInt(21);
	tWorldInfo->mAllianceState[0][1] = mDATA.GetInt(22);
	tWorldInfo->mAllianceState[1][0] = mDATA.GetInt(23);
	tWorldInfo->mAllianceState[1][1] = mDATA.GetInt(24);
	tWorldInfo->mTribeVoteState[0] = mDATA.GetInt(25);
	tWorldInfo->mTribeVoteState[1] = mDATA.GetInt(26);
	tWorldInfo->mTribeVoteState[2] = mDATA.GetInt(27);
	tWorldInfo->mTribeVoteState[3] = mDATA.GetInt(28);
	tWorldInfo->mCloseVoteState[0] = mDATA.GetInt(29);
	tWorldInfo->mCloseVoteState[1] = mDATA.GetInt(30);
	tWorldInfo->mCloseVoteState[2] = mDATA.GetInt(31);
	tWorldInfo->mCloseVoteState[3] = mDATA.GetInt(32);
	tWorldInfo->mTribe4QuestDate = mDATA.GetInt(33);
	tWorldInfo->mTribe4QuestState = mDATA.GetInt(34);
	snprintf(tWorldInfo->mTribe4QuestName, MAX_TRIBE4_QUEST_NAME_LENGTH, "%s", mDATA.GetString(35));
	tTowerInfo->mTowerInfo[0] = mDATA.GetInt(36);
	tTowerInfo->mTowerInfo[1] = mDATA.GetInt(37);
	tTowerInfo->mTowerInfo[2] = mDATA.GetInt(38);
	tTowerInfo->mTowerInfo[3] = mDATA.GetInt(39);
	tTowerInfo->mTowerInfo[4] = mDATA.GetInt(40);
	tTowerInfo->mTowerInfo[5] = mDATA.GetInt(41);
	tTowerInfo->mTowerInfo[6] = mDATA.GetInt(42);
	tTowerInfo->mTowerInfo[7] = mDATA.GetInt(43);
	tTowerInfo->mTowerInfo[8] = mDATA.GetInt(44);
	tTowerInfo->mTowerInfo[9] = mDATA.GetInt(45);
	tTowerInfo->mTowerInfo[10] = mDATA.GetInt(46);
	tTowerInfo->mTowerInfo[11] = mDATA.GetInt(47);

	return TRUE;
}

BOOL MyDB::DB_PROCESS_02( WORLD_INFO *tWorldInfo )
{
	sprintf( mDATA.mQUERY, "select mTribe1Point,mTribe2Point,mTribe3Point,mTribe4Point,mAlliance0101,mAlliance0102,mAlliance0201,mAlliance0202 from %s where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tWorldInfo->mTribePoint[0] = mDATA.GetInt(1);
	tWorldInfo->mTribePoint[1] = mDATA.GetInt(2);
	tWorldInfo->mTribePoint[2] = mDATA.GetInt(3);
	tWorldInfo->mTribePoint[3] = mDATA.GetInt(4);
	tWorldInfo->mAllianceState[0][0] = mDATA.GetInt(5);
	tWorldInfo->mAllianceState[0][1] = mDATA.GetInt(6);
	tWorldInfo->mAllianceState[1][0] = mDATA.GetInt(7);
	tWorldInfo->mAllianceState[1][1] = mDATA.GetInt(8);

	return TRUE;
}

BOOL MyDB::DB_PROCESS_03( int tTribe )
{
	sprintf( mDATA.mQUERY, "update %s set mZone38WinTribeDate=now(),mZone38WinTribe=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_04( int tSort, int tTribe )
{
	switch( tSort )
	{
	case 1 :
		sprintf( mDATA.mQUERY, "update %s set mTribe1SymbolDate=now(),mTribe1Symbol=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
		break;
	case 2 :
		sprintf( mDATA.mQUERY, "update %s set mTribe2SymbolDate=now(),mTribe2Symbol=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
		break;
	case 3 :
		sprintf( mDATA.mQUERY, "update %s set mTribe3SymbolDate=now(),mTribe3Symbol=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
		break;
	case 4 :
		sprintf( mDATA.mQUERY, "update %s set mTribe4SymbolDate=now(),mTribe4Symbol=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
		break;
	case 5 :
		sprintf( mDATA.mQUERY, "update %s set mMonsterSymbolDate=now(),mMonsterSymbol=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tTribe, mSERVER_INFO.mWorldNumber );
		break;
	default :
		return FALSE;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_05( int tDate, int tTribe )
{
	sprintf( mDATA.mQUERY, "update %s set mCloseTime=%d,mCloseTribe=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tDate, tTribe, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_06( int tSort, int tDate, int tValue )
{
	switch( tSort )
	{
	case 1 :
		sprintf( mDATA.mQUERY, "update %s set mPossibleAlliance01Date=%d,mPossibleAlliance01Info=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tDate, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 2 :
		sprintf( mDATA.mQUERY, "update %s set mPossibleAlliance02Date=%d,mPossibleAlliance02Info=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tDate, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 3 :
		sprintf( mDATA.mQUERY, "update %s set mPossibleAlliance03Date=%d,mPossibleAlliance03Info=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tDate, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 4 :
		sprintf( mDATA.mQUERY, "update %s set mPossibleAlliance04Date=%d,mPossibleAlliance04Info=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tDate, tValue, mSERVER_INFO.mWorldNumber );
		break;
	default :
		return FALSE;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_07( int tSort, int tAlliance01, int tAlliance02 )
{
	switch( tSort )
	{
	case 1 :
		sprintf( mDATA.mQUERY, "update %s set mAlliance01Date=now(),mAlliance0101=%d,mAlliance0102=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tAlliance01, tAlliance02, mSERVER_INFO.mWorldNumber );
		break;
	case 2 :
		sprintf( mDATA.mQUERY, "update %s set mAlliance02Date=now(),mAlliance0201=%d,mAlliance0202=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tAlliance01, tAlliance02, mSERVER_INFO.mWorldNumber );
		break;
	default :
		return FALSE;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_08( int tSort, int tValue )
{
	switch( tSort )
	{
	case 1 :
		sprintf( mDATA.mQUERY, "update %s set mTribe1VoteDate=now(),mTribe1VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 2 :
		sprintf( mDATA.mQUERY, "update %s set mTribe2VoteDate=now(),mTribe2VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 3 :
		sprintf( mDATA.mQUERY, "update %s set mTribe3VoteDate=now(),mTribe3VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 4 :
		sprintf( mDATA.mQUERY, "update %s set mTribe4VoteDate=now(),mTribe4VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	default :
		return FALSE;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_09( int tSort, int tValue )
{
	switch( tSort )
	{
	case 1 :
		sprintf( mDATA.mQUERY, "update %s set mClose1VoteDate=now(),mClose1VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 2 :
		sprintf( mDATA.mQUERY, "update %s set mClose2VoteDate=now(),mClose2VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 3 :
		sprintf( mDATA.mQUERY, "update %s set mClose3VoteDate=now(),mClose3VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	case 4 :
		sprintf( mDATA.mQUERY, "update %s set mClose4VoteDate=now(),mClose4VoteState=%d where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table01, tValue, mSERVER_INFO.mWorldNumber );
		break;
	default :
		return FALSE;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_10( TRIBE_INFO *tTribeInfo )
{
	int index01;
	int index02;
	int index03;
	char tempString01[1000];
	char mTribeVoteInfo[1041];
	char mTribe01Master[MAX_AVATAR_NAME_LENGTH];
	char mTribe01SubMasterInfo[145];
	char mTribe02Master[MAX_AVATAR_NAME_LENGTH];
	char mTribe02SubMasterInfo[145];
	char mTribe03Master[MAX_AVATAR_NAME_LENGTH];
	char mTribe03SubMasterInfo[145];
	char mTribe04Master[MAX_AVATAR_NAME_LENGTH];
	char mTribe04SubMasterInfo[145];

	sprintf( mDATA.mQUERY, "select mTribeVoteInfo,mTribe01Master,mTribe01SubMasterInfo,mTribe02Master,mTribe02SubMasterInfo,mTribe03Master,mTribe03SubMasterInfo,mTribe04Master,mTribe04SubMasterInfo from %s where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table02, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	snprintf(mTribeVoteInfo, 1041, "%s", mDATA.GetString(1));
	snprintf(mTribe01Master, MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(2));
	snprintf(mTribe01SubMasterInfo, 145, "%s", mDATA.GetString(3));
	snprintf(mTribe02Master, MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(4));
	snprintf(mTribe02SubMasterInfo, 145, "%s", mDATA.GetString(5));
	snprintf(mTribe03Master, MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(6));
	snprintf(mTribe03SubMasterInfo, 145, "%s", mDATA.GetString(7));
	snprintf(mTribe04Master, MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(8));
	snprintf(mTribe04SubMasterInfo, 145, "%s", mDATA.GetString(9));

	if( strlen( mTribeVoteInfo ) == 0 )
	{
		strcpy( mTribeVoteInfo, "" );
		for( index01 = 0 ; index01 < ( 4 * MAX_TRIBE_VOTE_AVATAR_NUM ) ; index01++ )
		{
			strcat( mTribeVoteInfo, "@@@@@@@@@@@@00000000000000" );
		}
	}
	if( strlen( mTribeVoteInfo ) != 1040 )
	{
		return FALSE;
	}
	if( strlen( mTribe01SubMasterInfo ) == 0 )
	{
		strcpy( mTribe01SubMasterInfo, "" );
		for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
		{
			strcat( mTribe01SubMasterInfo, "@@@@@@@@@@@@" );
		}
	}
	if( strlen( mTribe01SubMasterInfo ) != 144 )
	{
		return FALSE;
	}
	if( strlen( mTribe02SubMasterInfo ) == 0 )
	{
		strcpy( mTribe02SubMasterInfo, "" );
		for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
		{
			strcat( mTribe02SubMasterInfo, "@@@@@@@@@@@@" );
		}
	}
	if( strlen( mTribe02SubMasterInfo ) != 144 )
	{
		return FALSE;
	}
	if( strlen( mTribe03SubMasterInfo ) == 0 )
	{
		strcpy( mTribe03SubMasterInfo, "" );
		for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
		{
			strcat( mTribe03SubMasterInfo, "@@@@@@@@@@@@" );
		}
	}
	if( strlen( mTribe03SubMasterInfo ) != 144 )
	{
		return FALSE;
	}
	if( strlen( mTribe04SubMasterInfo ) == 0 )
	{
		strcpy( mTribe04SubMasterInfo, "" );
		for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
		{
			strcat( mTribe04SubMasterInfo, "@@@@@@@@@@@@" );
		}
	}
	if( strlen( mTribe04SubMasterInfo ) != 144 )
	{
		return FALSE;
	}
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		for( index02 = 0 ; index02 < MAX_TRIBE_VOTE_AVATAR_NUM ; index02++ )
		{
			CopyMemory( &tTribeInfo->mTribeVoteName[index01][index02][0], &mTribeVoteInfo[( ( index01 * MAX_TRIBE_VOTE_AVATAR_NUM + index02 ) * 26 + 0 )], 12 );
			for( index03 = 0 ; index03 < 12 ; index03++ )
			{
				if (::IsDBCSLeadByte (tTribeInfo->mTribeVoteName[index01][index02][index03]) == TRUE)
				{
					if (index03 != 11)
					{
						index03++;
					}
					continue;
				}

				if( tTribeInfo->mTribeVoteName[index01][index02][index03] == '@' )
				{
					break;
				}
			}
			tTribeInfo->mTribeVoteName[index01][index02][index03] = '\0';
			CopyMemory( &tempString01[0], &mTribeVoteInfo[( ( index01 * MAX_TRIBE_VOTE_AVATAR_NUM + index02 ) * 26 + 12 )], 2 );
			tempString01[2] = '\0';
			tTribeInfo->mTribeVoteLevel[index01][index02] = atoi( tempString01 );
			CopyMemory( &tempString01[0], &mTribeVoteInfo[( ( index01 * MAX_TRIBE_VOTE_AVATAR_NUM + index02 ) * 26 + 14 )], 6 );
			tempString01[6] = '\0';
			tTribeInfo->mTribeVoteKillOtherTribe[index01][index02] = atoi( tempString01 );
			CopyMemory( &tempString01[0], &mTribeVoteInfo[( ( index01 * MAX_TRIBE_VOTE_AVATAR_NUM + index02 ) * 26 + 20 )], 6 );
			tempString01[6] = '\0';
			tTribeInfo->mTribeVotePoint[index01][index02] = atoi( tempString01 );
		}
	}
	strcpy( tTribeInfo->mTribeMaster[0], mTribe01Master );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		CopyMemory( &tTribeInfo->mTribeSubMaster[0][index01][0], &mTribe01SubMasterInfo[( index01 * 12 + 0 )], 12 );
		for( index02 = 0 ; index02 < 12 ; index02++ )
		{
			if (::IsDBCSLeadByte (tTribeInfo->mTribeSubMaster[0][index01][index02]) == TRUE)
			{
				if (index02 != 11)
				{
					index02++;
				}
				continue;
			}

			if( tTribeInfo->mTribeSubMaster[0][index01][index02] == '@' )
			{
				break;
			}
		}
		tTribeInfo->mTribeSubMaster[0][index01][index02] = '\0';
	}
	strcpy( tTribeInfo->mTribeMaster[1], mTribe02Master );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		CopyMemory( &tTribeInfo->mTribeSubMaster[1][index01][0], &mTribe02SubMasterInfo[( index01 * 12 + 0 )], 12 );
		for( index02 = 0 ; index02 < 12 ; index02++ )
		{
			if (::IsDBCSLeadByte (tTribeInfo->mTribeSubMaster[1][index01][index02]) == TRUE) 
			{
				if (index02 != 11)
				{
					index02++;
				}
				continue;
			}

			if( tTribeInfo->mTribeSubMaster[1][index01][index02] == '@' )
			{
				break;
			}
		}
		tTribeInfo->mTribeSubMaster[1][index01][index02] = '\0';
	}
	strcpy( tTribeInfo->mTribeMaster[2], mTribe03Master );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		CopyMemory( &tTribeInfo->mTribeSubMaster[2][index01][0], &mTribe03SubMasterInfo[( index01 * 12 + 0 )], 12 );
		for( index02 = 0 ; index02 < 12 ; index02++ )
		{
			if (::IsDBCSLeadByte (tTribeInfo->mTribeSubMaster[2][index01][index02]) == TRUE)
			{
				if (index02 != 11)
				{
					index02++;
				}
				continue;
			}

			if( tTribeInfo->mTribeSubMaster[2][index01][index02] == '@' )
			{
				break;
			}
		}
		tTribeInfo->mTribeSubMaster[2][index01][index02] = '\0';
	}
	strcpy( tTribeInfo->mTribeMaster[3], mTribe04Master );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		CopyMemory( &tTribeInfo->mTribeSubMaster[3][index01][0], &mTribe04SubMasterInfo[( index01 * 12 + 0 )], 12 );
		for( index02 = 0 ; index02 < 12 ; index02++ )
		{
			if (::IsDBCSLeadByte (tTribeInfo->mTribeSubMaster[3][index01][index02]) == TRUE) 
			{
				if (index02 != 11)
				{
					index02++;
				}
				continue;
			}

			if( tTribeInfo->mTribeSubMaster[3][index01][index02] == '@' )
			{
				break;
			}
		}
		tTribeInfo->mTribeSubMaster[3][index01][index02] = '\0';
	}
	return TRUE;
}

BOOL MyDB::DB_PROCESS_11( TRIBE_INFO *tTribeInfo )
{
	int index01;
	int index02;
	char tempString01[1000];
	char mTribeVoteInfo[1041];
	char mTribe01SubMasterInfo[145];
	char mTribe02SubMasterInfo[145];
	char mTribe03SubMasterInfo[145];
	char mTribe04SubMasterInfo[145];

	strcpy( mTribeVoteInfo, "" );
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		for( index02 = 0 ; index02 < MAX_TRIBE_VOTE_AVATAR_NUM ; index02++ )
		{
			strcpy( tempString01, "@@@@@@@@@@@@" );
			CopyMemory( &tempString01[0], &tTribeInfo->mTribeVoteName[index01][index02][0], strlen( tTribeInfo->mTribeVoteName[index01][index02] ) );
			tempString01[12] = '\0';
			strcat( mTribeVoteInfo, tempString01 );
			sprintf( tempString01, "%02d%06d%06d", ( tTribeInfo->mTribeVoteLevel[index01][index02] % 100 ), ( tTribeInfo->mTribeVoteKillOtherTribe[index01][index02] % 1000000 ), ( tTribeInfo->mTribeVotePoint[index01][index02] % 1000000 ) );
			strcat( mTribeVoteInfo, tempString01 );
		}
	}
	strcpy( mTribe01SubMasterInfo, "" );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		strcpy( tempString01, "@@@@@@@@@@@@" );
		CopyMemory( &tempString01[0], &tTribeInfo->mTribeSubMaster[0][index01][0], strlen( tTribeInfo->mTribeSubMaster[0][index01] ) );
		tempString01[12] = '\0';
		strcat( mTribe01SubMasterInfo, tempString01 );
	}
	strcpy( mTribe02SubMasterInfo, "" );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		strcpy( tempString01, "@@@@@@@@@@@@" );
		CopyMemory( &tempString01[0], &tTribeInfo->mTribeSubMaster[1][index01][0], strlen( tTribeInfo->mTribeSubMaster[1][index01] ) );
		tempString01[12] = '\0';
		strcat( mTribe02SubMasterInfo, tempString01 );
	}
	strcpy( mTribe03SubMasterInfo, "" );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		strcpy( tempString01, "@@@@@@@@@@@@" );
		CopyMemory( &tempString01[0], &tTribeInfo->mTribeSubMaster[2][index01][0], strlen( tTribeInfo->mTribeSubMaster[2][index01] ) );
		tempString01[12] = '\0';
		strcat( mTribe03SubMasterInfo, tempString01 );
	}
	strcpy( mTribe04SubMasterInfo, "" );
	for( index01 = 0 ; index01 < MAX_TRIBE_SUBMASTER_NUM ; index01++ )
	{
		strcpy( tempString01, "@@@@@@@@@@@@" );
		CopyMemory( &tempString01[0], &tTribeInfo->mTribeSubMaster[3][index01][0], strlen( tTribeInfo->mTribeSubMaster[3][index01] ) );
		tempString01[12] = '\0';
		strcat( mTribe04SubMasterInfo, tempString01 );
	}
	sprintf( mDATA.mQUERY, "update %s set mUpdateTime=now(),mTribeVoteInfo='%s',mTribe01Master='%s',mTribe01SubMasterInfo='%s',mTribe02Master='%s',mTribe02SubMasterInfo='%s',mTribe03Master='%s',mTribe03SubMasterInfo='%s',mTribe04Master='%s',mTribe04SubMasterInfo='%s' where aWorldNumber = %d", mSERVER_INFO.mDB_1_Table02, mTribeVoteInfo, tTribeInfo->mTribeMaster[0], mTribe01SubMasterInfo, tTribeInfo->mTribeMaster[1], mTribe02SubMasterInfo, tTribeInfo->mTribeMaster[2], mTribe03SubMasterInfo, tTribeInfo->mTribeMaster[3], mTribe04SubMasterInfo, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_14()
{
	sprintf(mDATA.mQUERY, "update avatarinfo SET aRankPoints=0, aRankAbility=0 WHERE aWorldNumber=%d ", mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_15()
{
	sprintf(mDATA.mQUERY, "update memberinfo SET uLoginState=0 ");
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;

}

BOOL MyDB::DB_PROCESS_16(int tTowerSort, int tTowerValue)
{
	switch (tTowerSort)
	{
	case 0:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe1Tower1=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 1:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe1Tower2=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 2:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe1Tower3=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 3:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe2Tower1=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 4:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe2Tower2=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 5:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe2Tower3=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 6:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe3Tower1=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 7:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe3Tower2=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 8:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe3Tower3=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 9:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe4Tower1=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 10:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe4Tower2=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	case 11:
		sprintf(mDATA.mQUERY, "update worldinfo SET mTribe4Tower3=%d WHERE aWorldNumber=%d ", tTowerValue , mSERVER_INFO.mWorldNumber);
		break;
	}
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}
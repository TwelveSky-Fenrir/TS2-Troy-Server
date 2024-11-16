#include "Shengming.h"

MyDB mDB;

MyDB::MyDB( void )
{

}
BOOL MyDB::Init(void)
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

BOOL MyDB::DB_PROCESS_01( char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tGuildName[MAX_GUILD_NAME_LENGTH], int tGuildRole, char tCallName[MAX_CALL_NAME_LENGTH] )
{
	sprintf( mDATA.mQUERY, "update %s set aGuildName='%s',aGuildRole=%d,aCallName='%s' where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table01, tGuildName, tGuildRole, tCallName, tAvatarName, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_02( char tGuildName[MAX_GUILD_NAME_LENGTH] )
{
	int gNameNum;

	sprintf( mDATA.mQUERY, "select count(gName) from %s where gName='%s' AND aWorldNumber = %d ", mSERVER_INFO.mDB_2_Table02, tGuildName , mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	gNameNum = mDATA.GetInt(1);

	if( gNameNum != 0 )
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_03( char tGuildName[MAX_GUILD_NAME_LENGTH], char tMasterName[MAX_AVATAR_NAME_LENGTH] )
{
	int iAffected;
	char gMember[851];	

	memset(&gMember[0] , '@' , 850);
	CopyMemory( &gMember[0], &tMasterName[0], strlen( tMasterName ) );
	gMember[12] = '0';
	gMember[850] = '\0';

	sprintf( mDATA.mQUERY, "insert into %s values (now() , %d ,'%s',1,'%s','','','%s','','','','' )", mSERVER_INFO.mDB_2_Table02, mSERVER_INFO.mWorldNumber, tGuildName, tMasterName, gMember );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_04( char tGuildName[MAX_GUILD_NAME_LENGTH], GUILD_INFO *tGuildInfo )
{
	int index01;
	int index02;
	char gName[MAX_GUILD_NAME_LENGTH];
	long gGrade;
	char gMaster01[MAX_AVATAR_NAME_LENGTH];
	char gSubMaster01[MAX_AVATAR_NAME_LENGTH];
	char gSubMaster02[MAX_AVATAR_NAME_LENGTH];
	char gMember[851];
	char gNotice01[MAX_GUILD_NOTICE_LENGTH];
	char gNotice02[MAX_GUILD_NOTICE_LENGTH];
	char gNotice03[MAX_GUILD_NOTICE_LENGTH];
	char gNotice04[MAX_GUILD_NOTICE_LENGTH];

	sprintf( mDATA.mQUERY, "select gName,gGrade,gMaster01,gSubMaster01,gSubMaster02,gMember,gNotice01,gNotice02,gNotice03,gNotice04 from %s where gName='%s' AND aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tGuildName ,  mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	strncpy(gName, mDATA.GetString(1), MAX_GUILD_NAME_LENGTH);
	gGrade = mDATA.GetInt(2);
	strncpy(gMaster01, mDATA.GetString(3), MAX_AVATAR_NAME_LENGTH);
	strncpy(gSubMaster01, mDATA.GetString(4), MAX_AVATAR_NAME_LENGTH);
	strncpy(gSubMaster02, mDATA.GetString(5), MAX_AVATAR_NAME_LENGTH);
	strncpy(gMember, mDATA.GetString(6), 851);
	strncpy(gNotice01, mDATA.GetString(7), MAX_GUILD_NOTICE_LENGTH);
	strncpy(gNotice02, mDATA.GetString(8), MAX_GUILD_NOTICE_LENGTH);
	strncpy(gNotice03, mDATA.GetString(9), MAX_GUILD_NOTICE_LENGTH);
	strncpy(gNotice04, mDATA.GetString(10), MAX_GUILD_NOTICE_LENGTH);


	strcpy( tGuildInfo->gName, gName );
	tGuildInfo->gGrade = gGrade;
	strcpy( tGuildInfo->gMaster01, gMaster01 );
	strcpy( tGuildInfo->gSubMaster01, gSubMaster01 );
	strcpy( tGuildInfo->gSubMaster02, gSubMaster02 );
	for( index01 = 0 ; index01 < MAX_GUILD_AVATAR_NUM ; index01++ )
	{
		CopyMemory( &tGuildInfo->gMemberName[index01][0], &gMember[( index01 * 17 + 0 )], 12 );
		for( index02 = 0 ; index02 < 12 ; index02++ )
		{
			if (::IsDBCSLeadByte (tGuildInfo->gMemberName[index01][index02]) == TRUE) 
			{
				if (index02 != 11)
				{
					index02++;
				}
				continue;
			}

			if( tGuildInfo->gMemberName[index01][index02] == '@' )
			{
				break;
			}
		}
		tGuildInfo->gMemberName[index01][index02] = '\0';
		if( gMember[( index01 * 17 + 12 )] != '@' )
		{
			tGuildInfo->gMemberRole[index01] = gMember[( index01 * 17 + 12 )] - '0';
		}
		else
		{
			tGuildInfo->gMemberRole[index01] = 0;
		}
		CopyMemory( &tGuildInfo->gMemberCall[index01][0], &gMember[( index01 * 17 + 13 )], 4 );
		for( index02 = 0 ; index02 < 4 ; index02++ )
		{
			if (::IsDBCSLeadByte (tGuildInfo->gMemberCall[index01][index02]) == TRUE) 
			{
				if (index02 != 3)
				{
					index02++;
				}
				continue;
			}

			if( tGuildInfo->gMemberCall[index01][index02] == '@' )
			{
				break;
			}
		}
		tGuildInfo->gMemberCall[index01][index02] = '\0';
	}
	strcpy( tGuildInfo->gNotice[0], gNotice01 );
	strcpy( tGuildInfo->gNotice[1], gNotice02 );
	strcpy( tGuildInfo->gNotice[2], gNotice03 );
	strcpy( tGuildInfo->gNotice[3], gNotice04 );
	tGuildInfo->gScore1 = 0;
	tGuildInfo->gBuffEffectTime = 0;
	return TRUE;
}

BOOL MyDB::DB_PROCESS_05( char tGuildName[MAX_GUILD_NAME_LENGTH], GUILD_INFO *tGuildInfo )
{
	int index01;
	int iAffected;
	char gMember[851];

	memset(&gMember[0] , '@' , 850);
	for( index01 = 0 ; index01 < MAX_GUILD_AVATAR_NUM ; index01++ )
	{
		if( strcmp( tGuildInfo->gMemberName[index01], "" ) == 0 )
		{
			continue;
		}
		CopyMemory( &gMember[( index01 * 17 + 0 )], &tGuildInfo->gMemberName[index01][0], strlen( tGuildInfo->gMemberName[index01] ) );
		gMember[( index01 * 17 + 12 )] = tGuildInfo->gMemberRole[index01] + '0';
		CopyMemory( &gMember[( index01 * 17 + 13 )], &tGuildInfo->gMemberCall[index01][0], strlen( tGuildInfo->gMemberCall[index01] ) );
	}
	gMember[850] = '\0';
	sprintf( mDATA.mQUERY, "update %s set gGrade=%d ,gSubMaster01='%s', gSubMaster02='%s', gMember='%s', gNotice01='%s', gNotice02='%s', gNotice03='%s', gNotice04='%s' where gName='%s' AND aWorldNumber = %d" , mSERVER_INFO.mDB_2_Table02, tGuildInfo->gGrade, tGuildInfo->gSubMaster01, tGuildInfo->gSubMaster02, gMember, tGuildInfo->gNotice[0], tGuildInfo->gNotice[1], tGuildInfo->gNotice[2], tGuildInfo->gNotice[3], tGuildInfo->gName, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_06( char tGuildName[MAX_GUILD_NAME_LENGTH] )
{
	sprintf( mDATA.mQUERY, "delete from %s where gName='%s' AND aWorldNumber = %d ", mSERVER_INFO.mDB_2_Table02, tGuildName , mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_07( char tID[MAX_USER_ID_LENGTH], int *tCash )
{
	sprintf( mDATA.mQUERY, "SELECT uCash FROM %s WHERE uID='%s'", mSERVER_INFO.mDB2_1_Table01, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	*tCash = mDATA.GetInt(1);

	return TRUE;
}

BOOL MyDB::DB_PROCESS_08( char tID[MAX_USER_ID_LENGTH], int tCash )
{
	sprintf( mDATA.mQUERY, "update %s SET uCash = uCash + %d WHERE uID='%s'", mSERVER_INFO.mDB2_1_Table01, tCash, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_09(char tGuildName[MAX_GUILD_NAME_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tAvatarName2[MAX_AVATAR_NAME_LENGTH], char tAvatarName3[MAX_AVATAR_NAME_LENGTH])
{
	sprintf(mDATA.mQUERY, "update %s set gMaster01='%s',gSubMaster01='%s',gSubMaster02='%s' where gName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tAvatarName, tAvatarName2, tAvatarName3, tGuildName, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}
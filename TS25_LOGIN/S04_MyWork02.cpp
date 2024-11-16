#include "Shengming.h"

WORKER_FUNCTION W_FUNCTION[256];

//W_LOGIN_SEND
void W_LOGIN_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tID[MAX_USER_ID_LENGTH];
	char tPassword[MAX_USER_PASSWORD_LENGTH];
	int tVersion;
	int index01;
	int index02;
	int index03;
	int tResult;
	char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	char HWID[HW_PROFILE_GUIDLEN];

	CopyMemory( &tID[0], &tPacket[1], MAX_USER_ID_LENGTH );
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory( &tPassword[0], &tPacket[1 + MAX_USER_ID_LENGTH], MAX_USER_PASSWORD_LENGTH );
	tPassword[( MAX_USER_PASSWORD_LENGTH - 1 )] = '\0';
	CopyMemory( &tVersion, &tPacket[1 + MAX_USER_ID_LENGTH + MAX_USER_PASSWORD_LENGTH], 4 );
	CopyMemory(&HWID, &tPacket[5 + MAX_USER_ID_LENGTH + MAX_USER_PASSWORD_LENGTH], HW_PROFILE_GUIDLEN);
    ZeroMemory(&mUSER[tUserIndex].mAvatarInfo, sizeof(AVATAR_INFO) * 3);

	__LogMgr()->Log("tID:%s   pw:%s    tVersion:%d  %d  %d",tID,tPassword,tVersion,MAX_USER_ID_LENGTH,MAX_USER_PASSWORD_LENGTH);

	if( mGAME.mMaxPlayerNum == 0 )
	{
		mTRANSFER.B_LOGIN_RECV( 1, &tID[0], 0, 0, "0000");
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
        __LogMgr()->Log ("![WARNING - (1)] The server is not yet ready - Maximum User Number is 0.\n");
		return;
	}
	if( mGAME.mPresentPlayerNum >= mGAME.mMaxPlayerNum )
	{
		mTRANSFER.B_LOGIN_RECV( 3, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
        __LogMgr()->Log ("![WARNING - (3)] You cannot connect to exceed the maximum user number of connections.\n");
		return;
	}
	if( tVersion != (mSERVER_INFO.mServerVersion) )
	{
		mTRANSFER.B_LOGIN_RECV( 4, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
		return;
	}

	// Auto Acc Reg
	//mDB.CreateAutoAccount(tID, tPassword);

	// GiftInfo Account Register
	mDB.CreateGiftAccount(tID);

	mDB.GetAccountInfo( &mUSER[tUserIndex].mIP[0], &tID[0], &tPassword[0], &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].uMousePassword[0], &mUSER[tUserIndex].uUserSort, &mUSER[tUserIndex].uSaveMoney, &mUSER[tUserIndex].uSaveMoney2, mUSER[tUserIndex].uSaveItem, mUSER[tUserIndex].uSaveSocket, mUSER[tUserIndex].mAvatarInfo, &mUSER[tUserIndex].mAuthInfo, &tResult );
	if( tResult != 0 )
	{
		mTRANSFER.B_LOGIN_RECV( tResult, &tID[0], 0, 0, "0000");
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
        __LogMgr()->Log ("![WARNING - (%d)] Login failed by database.\n", tResult);
		return;
	}

	mPLAYUSER_COM.U_REGISTER_USER_FOR_LOGIN_1_SEND( &mUSER[tUserIndex].mIP[0], &mUSER[tUserIndex].uID[0], mUSER[tUserIndex].uUserSort, &mUSER[tUserIndex].mAuthInfo, HWID);
	switch( mPLAYUSER_COM.mRecv_Result )
	{
	case 0 :
		break;
	case 1 :
		mTRANSFER.B_LOGIN_RECV( 5, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
        __LogMgr()->Log ("Account already in use.\n");
		return;
	case 2 :
		mTRANSFER.B_LOGIN_RECV( 6, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
		__LogMgr()->Log("The server is full.\n");
		return;
	case 3 :
		mTRANSFER.B_LOGIN_RECV( 7, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
		__LogMgr()->Log("Failed to change login state.\n");
		return;
	default :
		mTRANSFER.B_LOGIN_RECV( 8, &tID[0], 0, 0, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
		{
			mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		}
		return;
	}

	mUSER[tUserIndex].mCheckValidState = TRUE;
	mUSER[tUserIndex].mRegisterTime = GetTickCount();
	mUSER[tUserIndex].mPlayUserIndex = mPLAYUSER_COM.mRecv_PlayUserIndex;
	mUSER[tUserIndex].mSecondLoginTryNum = 0;
	mUSER[tUserIndex].mSecondLoginSort = 1;
	mUSER[tUserIndex].mCheckDemandGiftInfo = FALSE;
	mUSER[tUserIndex].mMoveZoneResult = 0;
	if( strcmp( mUSER[tUserIndex].uMousePassword, "" ) == 0 )
	{
		strcpy( tMousePassword, "" );
	}
	else
	{
		strcpy( tMousePassword, "****" );
	}
	
	mTRANSFER.B_LOGIN_RECV( 0, &mUSER[tUserIndex].uID[0], mUSER[tUserIndex].uUserSort, mUSER[tUserIndex].mSecondLoginSort, &tMousePassword[0] );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
	for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
	{
		if( strcmp( &mUSER[tUserIndex].mAvatarInfo[index01].aName[0], "" ) == 0 )
		{
			continue;
		}
		if( mUSER[tUserIndex].mAvatarInfo[index01].aExpandInventoryDate < mGAME.ReturnNowDate() )
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aExpandInventoryDate = 0;
		}
		if( mUSER[tUserIndex].mAvatarInfo[index01].aExpandStoreDate < mGAME.ReturnNowDate() )
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aExpandStoreDate = 0;
		}
		if (mUSER[tUserIndex].mAvatarInfo[index01].aAutoHunt7Day < mGAME.ReturnNowDate())
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aAutoHunt7Day = 0;
		}
		if (mUSER[tUserIndex].mAvatarInfo[index01].aAutoBuffScroll < mGAME.ReturnNowDate())
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aAutoBuffScroll = 0;
		}
		if (mUSER[tUserIndex].mAvatarInfo[index01].aPetInventoryDate < mGAME.ReturnNowDate())
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aPetInventoryDate = 0;
		}
		if (mUSER[tUserIndex].mAvatarInfo[index01].aProxyShopTime < mGAME.ReturnNowDate())
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aProxyShopTime = 0;
		}
		for (index02 = 0; index02 < 10; index02++)
		{
			if (mUSER[tUserIndex].mAvatarInfo[index01].aTimedCostumeInventory[index02] > 0)
			{
				if (mUSER[tUserIndex].mAvatarInfo[index01].aTimedCostumeInventory[index02] < mGAME.ReturnNowDate())
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aTimedCostumeInventory[index02] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aCostume[index02] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aCostumeIndex = -1;
				}
			}
		}

		for( index02 = 0 ; index02 < MAX_EQUIP_SLOT_NUM ; index02++ )
		{
			if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].aEquip[index02][0] ) )
			{
				mUSER[tUserIndex].mAvatarInfo[index01].aEquip[index02][0] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aEquip[index02][1] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aEquip[index02][2] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aEquip[index02][3] = 0;
			}
		}
		for( index02 = 0 ; index02 < 2 ; index02++ )
		{
			for( index03 = 0 ; index03 < MAX_INVENTORY_SLOT_NUM ; index03++ )
			{
				if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][0] ) )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][0] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][1] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][2] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][3] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][4] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aInventory[index02][index03][5] = 0;
				}
			}
		}
		for( index02 = 0 ; index02 < MAX_TRADE_SLOT_NUM ; index02++ )
		{
			if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].aTrade[index02][0] ) )
			{
				mUSER[tUserIndex].mAvatarInfo[index01].aTrade[index02][0] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aTrade[index02][1] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aTrade[index02][2] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].aTrade[index02][3] = 0;
			}
		}
		for( index02 = 0 ; index02 < 2 ; index02++ )
		{
			for( index03 = 0 ; index03 < MAX_STORE_ITEM_SLOT_NUM ; index03++ )
			{
				if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].aStoreItem[index02][index03][0] ) )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aStoreItem[index02][index03][0] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aStoreItem[index02][index03][1] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aStoreItem[index02][index03][2] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aStoreItem[index02][index03][3] = 0;
				}
			}
		}
		for( index02 = 0 ; index02 < 3 ; index02++ )
		{
			for( index03 = 0 ; index03 < MAX_HOT_KEY_NUM ; index03++ )
			{
				switch( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] )
				{
				case 1 :
					if( ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] < 1 ) || ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] < 1 ) )
					{
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] = 0;
					}
					break;
				case 2 :
					if( ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] < 1 ) || ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] != 0 ) )
					{
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] = 0;
					}
					break;
				case 3 :
					if( ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] < 1 ) || ( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] < 1 ) )
					{
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] = 0;
					}
					if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] ) )
					{
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] = 0;
						mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] = 0;
					}
					break;
				default :
					mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][0] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][1] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aHotKey[index02][index03][2] = 0;
					break;
				}
			}
		}
		if( mUSER[tUserIndex].mAvatarInfo[index01].aSearchAndBuyDate < mGAME.ReturnNowDate() )
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aSearchAndBuyDate = 0;
		}
		for( index02 = 0 ; index02 < MAX_SAVE_ITEM_SLOT_NUM ; index02++ )
		{
			if( mGAME.CheckDeleteItem( mUSER[tUserIndex].mAvatarInfo[index01].uSaveItem[index02][0] ) )
			{
				mUSER[tUserIndex].mAvatarInfo[index01].uSaveItem[index02][0] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].uSaveItem[index02][1] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].uSaveItem[index02][2] = 0;
				mUSER[tUserIndex].mAvatarInfo[index01].uSaveItem[index02][3] = 0;
			}
		}
		if (0 == index01)
		{
			CopyMemory(mUSER[tUserIndex].uSaveItem, mUSER[tUserIndex].mAvatarInfo[0].uSaveItem, (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
		}

	}
    mDB.DB_PROCESS_11( &mUSER[tUserIndex].uID[0], mUSER[tUserIndex].uSaveItem );

	for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
	{
		if( strcmp( &mUSER[tUserIndex].mAvatarInfo[index01].aName[0], "" ) == 0 )
		{
			continue;
		}
		else
		{
			switch( mUSER[tUserIndex].mAvatarInfo[index01].aTribe )
			{
			case 0 :
				if( mZONEMAININFO.ReturnZoneTribeInfo1( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] ) != 0 )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] = 1;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[1] = 5;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[2] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[3] = 4;
				}
				break;
			case 1 :
				if( mZONEMAININFO.ReturnZoneTribeInfo1( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] ) != 1 )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] = 6;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[1] = -190;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[2] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[3] = 1270;
				}
				break;
			case 2 :
				if( mZONEMAININFO.ReturnZoneTribeInfo1( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] ) != 2 )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] = 11;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[1] = 447;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[2] = 1;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[3] = 440;
				}
				break;
			case 3 :
				if( mZONEMAININFO.ReturnZoneTribeInfo1( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] ) != 3 )
				{
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[0] = 140;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[1] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[2] = 0;
					mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[3] = -6;
				}
				break;
			}
		}
		if( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[4] < 1 )
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[4] = 1;
		}
		if( mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[5] < 0 )
		{
			mUSER[tUserIndex].mAvatarInfo[index01].aLogoutInfo[5] = 0;
		}
	}
	for( index01 = 0 ; index01 < MAX_USER_AVATAR_NUM ; index01++ )
	{
		mTRANSFER.B_USER_AVATAR_INFO( &mUSER[tUserIndex].mAvatarInfo[index01] );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
	}
}
//W_CLIENT_OK_FOR_LOGIN_SEND
void W_CLIENT_OK_FOR_LOGIN_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();
}
//W_CREATE_MOUSE_PASSWORD_SEND
void W_CREATE_MOUSE_PASSWORD_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( strcmp( mUSER[tUserIndex].uMousePassword, "" ) != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	CopyMemory( &tMousePassword[0], &tPacket[1], MAX_MOUSE_PASSWORD_LENGTH );

	int index01;

	if( strlen( tMousePassword ) != 4 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		if( ( tMousePassword[index01] != '1' ) &&  ( tMousePassword[index01] != '2' ) &&  ( tMousePassword[index01] != '3' ) &&  ( tMousePassword[index01] != '4' ) &&  ( tMousePassword[index01] != '5' ) &&  ( tMousePassword[index01] != '6' ) &&  ( tMousePassword[index01] != '7' ) && ( tMousePassword[index01] != '8' ) && ( tMousePassword[index01] != '9' ) && ( tMousePassword[index01] != '0' ) )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
	}
	if( !mDB.DB_PROCESS_03( &mUSER[tUserIndex].uID[0], &tMousePassword[0] ) )
	{
		mTRANSFER.B_CREATE_MOUSE_PASSWORD_RECV( 1, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	strcpy( mUSER[tUserIndex].uMousePassword, tMousePassword );
	mUSER[tUserIndex].mSecondLoginSort = 0;
	mTRANSFER.B_CREATE_MOUSE_PASSWORD_RECV( 0, &mUSER[tUserIndex].uMousePassword[0] );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_CHANGE_MOUSE_PASSWORD_SEND
void W_CHANGE_MOUSE_PASSWORD_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( strcmp( mUSER[tUserIndex].uMousePassword, "" ) == 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	char tChangeMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	CopyMemory( &tMousePassword[0], &tPacket[1], MAX_MOUSE_PASSWORD_LENGTH );
	CopyMemory( &tChangeMousePassword[0], &tPacket[( 1 + MAX_MOUSE_PASSWORD_LENGTH )], MAX_MOUSE_PASSWORD_LENGTH );

	int index01;

	if( strlen( tMousePassword ) != 4 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		if( ( tMousePassword[index01] != '1' ) &&  ( tMousePassword[index01] != '2' ) &&  ( tMousePassword[index01] != '3' ) &&  ( tMousePassword[index01] != '4' ) &&  ( tMousePassword[index01] != '5' ) &&  ( tMousePassword[index01] != '6' ) &&  ( tMousePassword[index01] != '7' ) && ( tMousePassword[index01] != '8' ) && ( tMousePassword[index01] != '9' ) && ( tMousePassword[index01] != '0' ) )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
	}
	if( strlen( tChangeMousePassword ) != 4 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		if( ( tChangeMousePassword[index01] != '1' ) &&  ( tChangeMousePassword[index01] != '2' ) &&  ( tChangeMousePassword[index01] != '3' ) &&  ( tChangeMousePassword[index01] != '4' ) &&  ( tChangeMousePassword[index01] != '5' ) &&  ( tChangeMousePassword[index01] != '6' ) &&  ( tChangeMousePassword[index01] != '7' ) && ( tChangeMousePassword[index01] != '8' ) && ( tChangeMousePassword[index01] != '9' ) && ( tChangeMousePassword[index01] != '0' ) )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
	}
	if( strcmp( mUSER[tUserIndex].uMousePassword, tMousePassword ) != 0 )
	{
		mGAMELOG.GL_502_MISMATCH_MOUSE_PASSWORD( &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].uMousePassword[0], &tMousePassword[0] );
		mTRANSFER.B_CHANGE_MOUSE_PASSWORD_RECV( 1, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		mUSER[tUserIndex].mSecondLoginTryNum++;
		if( mUSER[tUserIndex].mSecondLoginTryNum == 3 )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			mPLAYUSER_COM.U_BLOCK_USER_FOR_LOGIN_1_SEND(&mUSER[tUserIndex].uID[0] );
			return;
		}
		return;
	}
	if( !mDB.DB_PROCESS_03( &mUSER[tUserIndex].uID[0], &tChangeMousePassword[0] ) )
	{
		mTRANSFER.B_CHANGE_MOUSE_PASSWORD_RECV( 2, "0000" );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	strcpy( mUSER[tUserIndex].uMousePassword, tChangeMousePassword );
	mUSER[tUserIndex].mSecondLoginSort = 0;
	mTRANSFER.B_CHANGE_MOUSE_PASSWORD_RECV( 0, &mUSER[tUserIndex].uMousePassword[0] );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_LOGIN_MOUSE_PASSWORD_SEND
void W_LOGIN_MOUSE_PASSWORD_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( strcmp( mUSER[tUserIndex].uMousePassword, "" ) == 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tMousePasswordInput[MAX_MOUSE_PASSWORD_LENGTH];
	CopyMemory( &tMousePasswordInput[0], &tPacket[1], MAX_MOUSE_PASSWORD_LENGTH );

	int index01;

	if( strlen( tMousePasswordInput ) != 4 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	for( index01 = 0 ; index01 < 4 ; index01++ )
	{
		if( ( tMousePasswordInput[index01] != '1' ) &&  ( tMousePasswordInput[index01] != '2' ) &&  ( tMousePasswordInput[index01] != '3' ) &&  ( tMousePasswordInput[index01] != '4' ) &&  ( tMousePasswordInput[index01] != '5' ) &&  ( tMousePasswordInput[index01] != '6' ) &&  ( tMousePasswordInput[index01] != '7' ) && ( tMousePasswordInput[index01] != '8' ) && ( tMousePasswordInput[index01] != '9' ) && ( tMousePasswordInput[index01] != '0' ) )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
	}
	if( strcmp( mUSER[tUserIndex].uMousePassword, tMousePasswordInput ) != 0 )
	{
		mGAMELOG.GL_502_MISMATCH_MOUSE_PASSWORD( &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].uMousePassword[0], &tMousePasswordInput[0] );
		mTRANSFER.B_LOGIN_MOUSE_PASSWORD_RECV( 1 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		mUSER[tUserIndex].mSecondLoginTryNum++;
		if( mUSER[tUserIndex].mSecondLoginTryNum == 3 )
		{
			mGAMELOG.GL_504_MOUSE_PASS_THREE_OUT(mUSER[tUserIndex].uID);
			mPLAYUSER_COM.U_BLOCK_USER_FOR_LOGIN_1_SEND(&mUSER[tUserIndex].uID[0] );
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
		return;
	}
	mUSER[tUserIndex].mSecondLoginSort = 0;
	mTRANSFER.B_LOGIN_MOUSE_PASSWORD_RECV( 0 );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_CREATE_AVATAR_SEND
void W_CREATE_AVATAR_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if (!mUSER[tUserIndex].mCheckValidState)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (mUSER[tUserIndex].mSecondLoginSort != 0)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (mUSER[tUserIndex].mMoveZoneResult == 1)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tAvatarPost;
	AVATAR_INFO tAvatarInfo;
	CopyMemory(&tAvatarPost, &tPacket[1], 4);
	CopyMemory(&tAvatarInfo, &tPacket[5], sizeof(AVATAR_INFO));
	mGAME.SafeAvatarInfoData(&tAvatarInfo);

	if ((tAvatarPost < 0) || (tAvatarPost > 2) || (strcmp(mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, "") != 0) || (strcmp(tAvatarInfo.aName, "") == 0) || (tAvatarInfo.aTribe < 0) || (tAvatarInfo.aTribe > 2) || (tAvatarInfo.aHeadType < 0) || (tAvatarInfo.aHeadType > 6) || (tAvatarInfo.aFaceType < 0) || (tAvatarInfo.aFaceType > 2))
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (!mGAME.CheckNameString(tAvatarInfo.aName))
	{
		// mLog("[CheckNameString] Non English Chars not allowed");
		mTRANSFER.B_CREATE_AVATAR_RECV(2, &tAvatarInfo);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}

	int index01;
	int index02;
	WORLD_INFO tWorldInfo;
	int tWeaponItemIndex;
	int tResult;

	if (!mDB.DB_PROCESS_12(&tWorldInfo))
	{
		mTRANSFER.B_CREATE_AVATAR_RECV(1, &tAvatarInfo);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
#if 1
	switch (tAvatarInfo.aTribe)
	{
	case 0:
		if ((tWorldInfo.mTribePoint[0] >= 100) && (tWorldInfo.mTribePoint[0] > tWorldInfo.mTribePoint[3]))
		{
			if ((tWorldInfo.mTribePoint[0] > (tWorldInfo.mTribePoint[1] + tWorldInfo.mTribePoint[2])) && (tWorldInfo.mTribePoint[0] > (tWorldInfo.mTribePoint[1] + tWorldInfo.mTribePoint[3])) && (tWorldInfo.mTribePoint[0] > (tWorldInfo.mTribePoint[2] + tWorldInfo.mTribePoint[3])))
			{
				mTRANSFER.B_CREATE_AVATAR_RECV(3, &tAvatarInfo);
				mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
				return;
			}
		}
		break;
	case 1:
		if ((tWorldInfo.mTribePoint[1] >= 100) && (tWorldInfo.mTribePoint[1] > tWorldInfo.mTribePoint[3]))
		{
			if ((tWorldInfo.mTribePoint[1] > (tWorldInfo.mTribePoint[0] + tWorldInfo.mTribePoint[2])) && (tWorldInfo.mTribePoint[1] > (tWorldInfo.mTribePoint[0] + tWorldInfo.mTribePoint[3])) && (tWorldInfo.mTribePoint[1] > (tWorldInfo.mTribePoint[2] + tWorldInfo.mTribePoint[3])))
			{
				mTRANSFER.B_CREATE_AVATAR_RECV(3, &tAvatarInfo);
				mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
				return;
			}
		}
		break;
	case 2:
		if ((tWorldInfo.mTribePoint[2] >= 100) && (tWorldInfo.mTribePoint[2] > tWorldInfo.mTribePoint[3]))
		{
			if ((tWorldInfo.mTribePoint[2] > (tWorldInfo.mTribePoint[0] + tWorldInfo.mTribePoint[1])) && (tWorldInfo.mTribePoint[2] > (tWorldInfo.mTribePoint[0] + tWorldInfo.mTribePoint[3])) && (tWorldInfo.mTribePoint[2] > (tWorldInfo.mTribePoint[1] + tWorldInfo.mTribePoint[3])))
			{
				mTRANSFER.B_CREATE_AVATAR_RECV(3, &tAvatarInfo);
				mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
				return;
			}
		}
		break;
	}
#endif
	if (!mDB.DB_PROCESS_15(tAvatarInfo.aTribe))
	{
		mTRANSFER.B_CREATE_AVATAR_RECV(3, &tAvatarInfo);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}

	tAvatarInfo.aVisibleState = 1;
	tAvatarInfo.aSpecialState = 0;
	tAvatarInfo.aPlayTime1 = 0;
	tAvatarInfo.aPlayTime2 = 0;
	tAvatarInfo.aKillOtherTribe = 0;
	tAvatarInfo.aPreviousTribe = tAvatarInfo.aTribe;
	tAvatarInfo.aLevel1 = 100;
	tAvatarInfo.aLevel2 = 0;
	tAvatarInfo.aGeneralExperience1 = 7825069;
	tAvatarInfo.aGeneralExperience2 = 0;
	tAvatarInfo.aVit = 1;
	tAvatarInfo.aStr = 1;
	tAvatarInfo.aInt = 1;
	tAvatarInfo.aDex = 1;
	tAvatarInfo.aEatLifePotion = 400;
	tAvatarInfo.aEatManaPotion = 400;
	tAvatarInfo.aStateBonusPoint = 510;
	tAvatarInfo.aSkillPoint = 999999;
	tWeaponItemIndex = tAvatarInfo.aEquip[7][0];
	for (index01 = 0; index01 < MAX_EQUIP_SLOT_NUM; index01++)
	{
		tAvatarInfo.aEquip[index01][0] = 0;
		tAvatarInfo.aEquip[index01][1] = 0;
		tAvatarInfo.aEquip[index01][2] = 0;
		tAvatarInfo.aEquip[index01][3] = 0;
	}
	switch (tAvatarInfo.aTribe)
	{
	case 0:
		if ((tWeaponItemIndex != 5) && (tWeaponItemIndex != 6) && (tWeaponItemIndex != 7))
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
		if (tWeaponItemIndex == 5)
		{
			SET_WEAPON(84193, 20, 0);
		}
		if (tWeaponItemIndex == 6)
		{
			SET_WEAPON(84196, 20, 0);
		}
		if (tWeaponItemIndex == 7)
		{
			SET_WEAPON(84199, 20, 0);
		}
		SET_ARMOR(84202, 20, 41644);
		SET_GLOVES(84205, 20, 41644);
		SET_BOOTS(84208, 20, 41644);
		SET_RING(84214, 20, 41644);
		SET_AMULET(84211, 20, 41644);
		SET_CAPE(1407, 0, 41644);
		SET_PET(547, 100, 20000000);
		break;
	case 1:
		if ((tWeaponItemIndex != 11) && (tWeaponItemIndex != 12) && (tWeaponItemIndex != 13))
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
		if (tWeaponItemIndex == 11)
		{
			SET_WEAPON(85193, 20, 0);
		}
		if (tWeaponItemIndex == 12)
		{
			SET_WEAPON(85196, 20, 0);
		}
		if (tWeaponItemIndex == 13)
		{
			SET_WEAPON(85199, 20, 0);
		}
		SET_ARMOR(85202, 20, 41644);
		SET_GLOVES(85205, 20, 41644);
		SET_BOOTS(85208, 20, 41644);
		SET_RING(85214, 20, 41644);
		SET_AMULET(85211, 20, 41644);
		SET_CAPE(1407, 0, 41644);
		SET_PET(547, 100, 20000000);
		break;
	case 2:
		if ((tWeaponItemIndex != 17) && (tWeaponItemIndex != 18) && (tWeaponItemIndex != 19))
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
		if (tWeaponItemIndex == 17)
		{
			SET_WEAPON(86193, 20, 0);
		}
		if (tWeaponItemIndex == 18)
		{
			SET_WEAPON(86196, 20, 0);
		}
		if (tWeaponItemIndex == 19)
		{
			SET_WEAPON(86199, 20, 0);
		}
		SET_ARMOR(86202, 20, 41644);
		SET_GLOVES(86205, 20, 41644);
		SET_BOOTS(86208, 20, 41644);
		SET_RING(86214, 20, 41644);
		SET_AMULET(86211, 20, 41644);
		SET_CAPE(1407, 0, 41644);
		SET_PET(547, 100, 20000000);
		break;
	}
	for (index01 = 0; index01 < MAX_EQUIP_SLOT_NUM; index01++)
	{
		tAvatarInfo.aEquipSocket[index01][0] = 0;
		tAvatarInfo.aEquipSocket[index01][1] = 0;
		tAvatarInfo.aEquipSocket[index01][2] = 0;
		tAvatarInfo.aEquipSocket[index01][3] = 0;
		tAvatarInfo.aEquipSocket[index01][4] = 0;
	}
	tAvatarInfo.aExpandInventoryDate = mGAME.ReturnAddDate(mGAME.ReturnNowDate(), 7);
	tAvatarInfo.aMoney = 0;
	tAvatarInfo.aMoney2 = 0;
	for (index01 = 0; index01 < 2; index01++)
	{
		for (index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
		{
			tAvatarInfo.aInventory[index01][index02][0] = 0;
			tAvatarInfo.aInventory[index01][index02][1] = 0;
			tAvatarInfo.aInventory[index01][index02][2] = 0;
			tAvatarInfo.aInventory[index01][index02][3] = 0;
			tAvatarInfo.aInventory[index01][index02][4] = 0;
			tAvatarInfo.aInventory[index01][index02][5] = 0;
		}
	}
	for (index01 = 0; index01 < 2; index01++)
	{
		for (index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
		{
			tAvatarInfo.aInventorySocket[index01][index02][0] = 0;
			tAvatarInfo.aInventorySocket[index01][index02][1] = 0;
			tAvatarInfo.aInventorySocket[index01][index02][2] = 0;
			tAvatarInfo.aInventorySocket[index01][index02][3] = 0;
			tAvatarInfo.aInventorySocket[index01][index02][4] = 0;
		}
	}
	tAvatarInfo.aInventory[0][0][0] = 1026;
	tAvatarInfo.aInventory[0][0][1] = 0;
	tAvatarInfo.aInventory[0][0][2] = 0;
	tAvatarInfo.aInventory[0][0][3] = 12;
	tAvatarInfo.aInventory[0][0][4] = 0;
	tAvatarInfo.aInventory[0][0][5] = 0;
	tAvatarInfo.aTradeMoney = 0;
	tAvatarInfo.aTradeMoney2 = 0;
	for (index01 = 0; index01 < MAX_TRADE_SLOT_NUM; index01++)
	{
		tAvatarInfo.aTrade[index01][0] = 0;
		tAvatarInfo.aTrade[index01][1] = 0;
		tAvatarInfo.aTrade[index01][2] = 0;
		tAvatarInfo.aTrade[index01][3] = 0;
	}
	for (index01 = 0; index01 < MAX_TRADE_SLOT_NUM; index01++)
	{
		tAvatarInfo.aTradeSocket[index01][0] = 0;
		tAvatarInfo.aTradeSocket[index01][1] = 0;
		tAvatarInfo.aTradeSocket[index01][2] = 0;
		tAvatarInfo.aTradeSocket[index01][3] = 0;
		tAvatarInfo.aTradeSocket[index01][4] = 0;
	}
	tAvatarInfo.aExpandStoreDate = mGAME.ReturnAddDate(mGAME.ReturnNowDate(), 7);
	tAvatarInfo.aStoreMoney = 0;
	tAvatarInfo.aStoreMoney2 = 0;

	for (index01 = 0; index01 < 2; index01++)
	{
		for (index02 = 0; index02 < MAX_STORE_ITEM_SLOT_NUM; index02++)
		{
			tAvatarInfo.aStoreItem[index01][index02][0] = 0;
			tAvatarInfo.aStoreItem[index01][index02][1] = 0;
			tAvatarInfo.aStoreItem[index01][index02][2] = 0;
			tAvatarInfo.aStoreItem[index01][index02][3] = 0;
		}
	}
	for (index01 = 0; index01 < 2; index01++)
	{
		for (index02 = 0; index02 < MAX_STORE_ITEM_SLOT_NUM; index02++)
		{
			tAvatarInfo.aStoreSocket[index01][index02][0] = 0;
			tAvatarInfo.aStoreSocket[index01][index02][1] = 0;
			tAvatarInfo.aStoreSocket[index01][index02][2] = 0;
			tAvatarInfo.aStoreSocket[index01][index02][3] = 0;
			tAvatarInfo.aStoreSocket[index01][index02][4] = 0;
		}
	}
	for (index01 = 0; index01 < MAX_SKILL_SLOT_NUM; index01++)
	{
		tAvatarInfo.aSkill[index01][0] = 0;
		tAvatarInfo.aSkill[index01][1] = 0;
	}
	for (index01 = 0; index01 < 3; index01++)
	{
		for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
		{
			tAvatarInfo.aHotKey[index01][index02][0] = 0;
			tAvatarInfo.aHotKey[index01][index02][1] = 0;
			tAvatarInfo.aHotKey[index01][index02][2] = 0;
		}
	}
	switch (tAvatarInfo.aTribe)
	{
	case 0:
		tAvatarInfo.aSkill[0][0] = 1;
		tAvatarInfo.aSkill[0][1] = 1;
		// tAvatarInfo.aSkill[1][0] = 2; // Run Skill
		// tAvatarInfo.aSkill[1][1] = 20;
		tAvatarInfo.aHotKey[0][0][0] = 1;
		tAvatarInfo.aHotKey[0][0][1] = 1;
		tAvatarInfo.aHotKey[0][0][2] = 1;
		break;
	case 1:
		tAvatarInfo.aSkill[0][0] = 20;
		tAvatarInfo.aSkill[0][1] = 1;
		tAvatarInfo.aHotKey[0][0][0] = 20;
		tAvatarInfo.aHotKey[0][0][1] = 1;
		tAvatarInfo.aHotKey[0][0][2] = 1;
		break;
	case 2:
		tAvatarInfo.aSkill[0][0] = 39;
		tAvatarInfo.aSkill[0][1] = 1;
		tAvatarInfo.aHotKey[0][0][0] = 39;
		tAvatarInfo.aHotKey[0][0][1] = 1;
		tAvatarInfo.aHotKey[0][0][2] = 1;
		break;
	}
	for (int i = 1; i < 10; i++)
	{
		tAvatarInfo.aHotKey[0][i][0] = 4;
		tAvatarInfo.aHotKey[0][i][1] = 99;
		tAvatarInfo.aHotKey[0][i][2] = 3;

		tAvatarInfo.aHotKey[1][i][0] = 28;
		tAvatarInfo.aHotKey[1][i][1] = 99;
		tAvatarInfo.aHotKey[1][i][2] = 3;
	}
	tAvatarInfo.aQuestInfo[0] = 0;
	tAvatarInfo.aQuestInfo[1] = 0;
	tAvatarInfo.aQuestInfo[2] = 0;
	tAvatarInfo.aQuestInfo[3] = 0;
	tAvatarInfo.aQuestInfo[4] = 0;
	for (index01 = 0; index01 < MAX_FRIEND_NUM; index01++)
	{
		strcpy(tAvatarInfo.aFriend[index01], "");
	}
	strcpy(tAvatarInfo.aTeacher, "");
	strcpy(tAvatarInfo.aStudent, "");
	tAvatarInfo.aTeacherPoint = 0;
	strcpy(tAvatarInfo.aGuildName, "");
	tAvatarInfo.aGuildRole = 0;
	strcpy(tAvatarInfo.aCallName, "");
	tAvatarInfo.aGuildMarkNum = 0;
	tAvatarInfo.aGuildMarkEffect = 1;
	switch (tAvatarInfo.aTribe)
	{
	case 0:
		tAvatarInfo.aLogoutInfo[0] = 1;
		tAvatarInfo.aLogoutInfo[1] = 5;
		tAvatarInfo.aLogoutInfo[2] = 0;
		tAvatarInfo.aLogoutInfo[3] = 4;
		tAvatarInfo.aLogoutInfo[4] = 30;
		tAvatarInfo.aLogoutInfo[5] = 21;
		break;
	case 1:
		tAvatarInfo.aLogoutInfo[0] = 6;
		tAvatarInfo.aLogoutInfo[1] = -190;
		tAvatarInfo.aLogoutInfo[2] = 0;
		tAvatarInfo.aLogoutInfo[3] = 1270;
		tAvatarInfo.aLogoutInfo[4] = 30;
		tAvatarInfo.aLogoutInfo[5] = 21;
		break;
	case 2:
		tAvatarInfo.aLogoutInfo[0] = 11;
		tAvatarInfo.aLogoutInfo[1] = 447;
		tAvatarInfo.aLogoutInfo[2] = 1;
		tAvatarInfo.aLogoutInfo[3] = 440;
		tAvatarInfo.aLogoutInfo[4] = 30;
		tAvatarInfo.aLogoutInfo[5] = 21;
		break;
	}
	tAvatarInfo.aProtectForDeath = 0;
	tAvatarInfo.aProtectForDestroy = 0;
	tAvatarInfo.aDoubleExpTime1 = 0;
	tAvatarInfo.aDoubleExpTime2 = 0;
	tAvatarInfo.aDoubleKillNumTime = 0;
	tAvatarInfo.aDoubleKillExpTime = 0;
	tAvatarInfo.aNineTowerKeyNum = 0;
	tAvatarInfo.aZone101TypeTime = 0;
	tAvatarInfo.aZone125TypeTime = 0;
	tAvatarInfo.aZone126TypeTime = 0;
	tAvatarInfo.aKillMonsterNum = 0;
	tAvatarInfo.aKillMonsterNum2 = 0;
	tAvatarInfo.aSearchAndBuyDate = 0;
	tAvatarInfo.aLifePotionConvertNum = 0;
	tAvatarInfo.aChiPotionConvertNum = 0;
	tAvatarInfo.aTribeVoteDate = 0;
	tAvatarInfo.aEatStrengthPotion = 0;
	tAvatarInfo.aEatAgilityPotion = 0;
	tAvatarInfo.aPat_Exp_x2_Time = 0; // Pet Exp Boost Scroll
	tAvatarInfo.aAutoLifeRatio = 0;
	tAvatarInfo.aAutoChiRatio = 0;
	for (index01 = 0; index01 < MAX_AVATAR_ANIMAL_NUM; index01++)
	{
		tAvatarInfo.aAnimal[index01] = 0;
	}
	tAvatarInfo.aAnimalIndex = -1;
	tAvatarInfo.aCostumeIndex = -1;
	tAvatarInfo.aAnimalTime = 0;
	tAvatarInfo.aUpgradeValue = 0;
	tAvatarInfo.aCapsuleOnlineTime = 0;
	tAvatarInfo.aCPProtectionCharm = 0;
	tAvatarInfo.aEatElementAtkDefPotion = 0;
	tAvatarInfo.aExpPill = 0;
	tAvatarInfo.aDamageBoostScroll = 0;
	tAvatarInfo.aHealthBoostScroll = 0;
	tAvatarInfo.aCriticalBoostScroll = 0;
	tAvatarInfo.aMountAbsorbTime = 0;
	tAvatarInfo.aWingProtectionScroll = 0;
	tAvatarInfo.aPreventRefineBreak = 0;
	tAvatarInfo.aIslandOfBloodTime = 0;
	tAvatarInfo.aIslandOfSoul1Time = 0;
	tAvatarInfo.aIslandOfSoul2Time = 0;
	tAvatarInfo.aIslandOfSoul3Time = 0;
	tAvatarInfo.aIslandOfSoul4Time = 0;
	tAvatarInfo.aIslandOfSoul5Time = 0;
	tAvatarInfo.aIslandOfSoul6Time = 0;
	tAvatarInfo.iUseOrnament = 0;
	tAvatarInfo.iGoldOrnamentRemainsTime = 0;
	tAvatarInfo.iSilverOrnamentRemainsTime = 0;
	tAvatarInfo.aLifeOrDeath = 0;
	tAvatarInfo.aRankPoints = 0;
	tAvatarInfo.aRankAbility = 0;
	tAvatarInfo.aRebirth = 0;
	tAvatarInfo.aTitle = 0;
	tAvatarInfo.aAutoBuffScroll = 9999;
	tAvatarInfo.aAutoHunt7Day = 9999;
	tAvatarInfo.aAutoHunt5Hour = 0;
	tAvatarInfo.aDoubleBuffTime = 0;
	tAvatarInfo.aFactionNoticeScroll = 0;
	tAvatarInfo.aFactionReturnScroll = 0;
	tAvatarInfo.aPetInventoryDate = 0;
	tAvatarInfo.aHornVeinUnlockCount = 0;
	tAvatarInfo.aHornVeinShield = 0;
	tAvatarInfo.aSoulCostumeCapsulePoint = 0;
	tAvatarInfo.aMetastatisLevel = 0;
	tAvatarInfo.aMetastatisVit = 0;
	tAvatarInfo.aMetastatisInt = 0;
	tAvatarInfo.aMetastatisStr = 0;
	tAvatarInfo.aMetastatisDex = 0;
	tAvatarInfo.aHwangoldan = 0;
	tAvatarInfo.aSungoldan = 0;
	tAvatarInfo.aThousandMoonBuff = 0;
	tAvatarInfo.aMetastatisVitOrb = 0;
	tAvatarInfo.aMetastatisIntOrb = 0;
	tAvatarInfo.aMetastatisStrOrb = 0;
	tAvatarInfo.aMetastatisDexOrb = 0;
	tAvatarInfo.aWolcheonTime = 0;
	tAvatarInfo.aCheonhadoHallTime = 0;
	tAvatarInfo.aSkillUpgradePoints = 0;
	tAvatarInfo.aProxyShopTime = 9999;
	tAvatarInfo.aRebatePoint = 0;
	tAvatarInfo.aEnchantTalisman = 0;
	tAvatarInfo.aEnchantTalismanSP = 0;
	tAvatarInfo.aWingEnchantTalisman = 0;


	tAvatarInfo.uSaveMoney = mUSER[tUserIndex].uSaveMoney;
	tAvatarInfo.uSaveMoney2 = mUSER[tUserIndex].uSaveMoney2;

	for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
	{
		tAvatarInfo.uSaveItem[index01][0] = mUSER[tUserIndex].uSaveItem[index01][0];
		tAvatarInfo.uSaveItem[index01][1] = mUSER[tUserIndex].uSaveItem[index01][1];
		tAvatarInfo.uSaveItem[index01][2] = mUSER[tUserIndex].uSaveItem[index01][2];
		tAvatarInfo.uSaveItem[index01][3] = mUSER[tUserIndex].uSaveItem[index01][3];
	}
	for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
	{
		tAvatarInfo.aSaveSocket[index01][0] = mUSER[tUserIndex].uSaveSocket[index01][0];
		tAvatarInfo.aSaveSocket[index01][1] = mUSER[tUserIndex].uSaveSocket[index01][1];
		tAvatarInfo.aSaveSocket[index01][2] = mUSER[tUserIndex].uSaveSocket[index01][2];
		tAvatarInfo.aSaveSocket[index01][3] = mUSER[tUserIndex].uSaveSocket[index01][3];
		tAvatarInfo.aSaveSocket[index01][4] = mUSER[tUserIndex].uSaveSocket[index01][4];
	}
	strcpy(tAvatarInfo.aPartyName, "");
	mDB.CreateCharacter(tUserIndex, tAvatarPost, &tAvatarInfo, &tResult);
	if (tResult != 0)
	{
		mTRANSFER.B_CREATE_AVATAR_RECV(tResult, &tAvatarInfo);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	CopyMemory(&mUSER[tUserIndex].mAvatarInfo[tAvatarPost], &tAvatarInfo, sizeof(AVATAR_INFO));
	mTRANSFER.B_CREATE_AVATAR_RECV(0, &tAvatarInfo);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
//W_DELETE_AVATAR_SEND
void W_DELETE_AVATAR_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if (!mUSER[tUserIndex].mCheckValidState)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (mUSER[tUserIndex].mSecondLoginSort != 0)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (mUSER[tUserIndex].mMoveZoneResult == 1)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tAvatarPost;
	int index01;
	int index02;
	CopyMemory(&tAvatarPost, &tPacket[1], 4);

	if ((tAvatarPost < 0) || (tAvatarPost > 2) || (strcmp(mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, "") == 0))
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}

	TRIBE_INFO tTribeInfo;

	if (!mDB.GetTribeInfo(&tTribeInfo))
	{
		mLog("![WARNING - (1)] Database failed to delete character.\n");
		mTRANSFER.B_DELETE_AVATAR_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mGAME.ReturnTribeRole(&tTribeInfo, &mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName[0], mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aTribe) != 0)
	{
		mLog("![WARNING - (2) Because the character can not delete the leader of group.\n");
		mTRANSFER.B_DELETE_AVATAR_RECV(2);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (strcmp(mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aGuildName, "") != 0)
	{
		mLog("![WARNING - (3) You can not delete the character joined the guild.\n");
		mTRANSFER.B_DELETE_AVATAR_RECV(3);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	// if( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aLevel1 >= 40 )
	//{
	//	mTRANSFER.B_DELETE_AVATAR_RECV( 4 );
	//	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
	//	return;
	// }
	mPLAYUSER_COM.U_DEMAND_PROXY_SHOP_INFO_SEND(mUSER[tUserIndex].uID, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName);
	if (mPLAYUSER_COM.mRecv_Result != 0)
	{
		mTRANSFER.B_DELETE_AVATAR_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	for (index01 = 0; index01 < 5; index01++)
	{
		for (index02 = 0; index02 < 5; index02++)
		{
			if (mPLAYUSER_COM.mRecv_mProxyInfo.mItemInfo[index01][index02][0] > 0)
			{
				mTRANSFER.B_DELETE_AVATAR_RECV(5);
				mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
				return;
			}
		}
	}
	if (mPLAYUSER_COM.mRecv_mProxyInfo.mMoney > 0)
	{
		mTRANSFER.B_DELETE_AVATAR_RECV(5);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mPLAYUSER_COM.mRecv_mProxyInfo.mMoney2 > 0)
	{
		mTRANSFER.B_DELETE_AVATAR_RECV(5);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (!mDB.DeleteCharacter(tUserIndex, tAvatarPost))
	{
		mLog("![WARNING - (1) Database failed to delete character.\n");
		mTRANSFER.B_DELETE_AVATAR_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (!mDB.DeleteProxyShopData(mUSER[tUserIndex].uID, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName))
	{
		mLog("Failed To Delete Proxyshopinfo");
		mTRANSFER.B_DELETE_AVATAR_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	strcpy(mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, "");
	mTRANSFER.B_DELETE_AVATAR_RECV(0);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
//W_CHANGE_AVATAR_NAME_SEND
void W_CHANGE_AVATAR_NAME_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mMoveZoneResult == 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int index01;
	int index02;
	int tAvatarPost;
	char tChangeAvatarName[MAX_AVATAR_NAME_LENGTH];
	int tPage;
	int tIndex;
	CopyMemory( &tAvatarPost, &tPacket[1], 4 );
	CopyMemory( &tChangeAvatarName[0], &tPacket[5], MAX_AVATAR_NAME_LENGTH );
	tChangeAvatarName[( MAX_AVATAR_NAME_LENGTH - 1 )] = '\0';
	CopyMemory( &tPage, &tPacket[( 5 + MAX_AVATAR_NAME_LENGTH )], 4 );
	CopyMemory( &tIndex, &tPacket[( 9 + MAX_AVATAR_NAME_LENGTH )], 4 );

	TRIBE_INFO tTribeInfo;
	int tResult;
    bool isChangeNameIntegration = false;

	if(!(tPage == -1 && tIndex == -1 ))
	{
		if( ( tAvatarPost < 0 ) || ( tAvatarPost > 2 ) 
			|| ( strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, "" ) == 0 ) 
			|| ( strcmp( tChangeAvatarName, "" ) == 0 ) 
			|| ( strcmp( tChangeAvatarName, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName ) == 0 ) 
			|| ( tPage < 0 ) 
			|| ( tPage > 1 ) 
			|| ( tIndex < 0 ) 
			|| ( tIndex > ( MAX_INVENTORY_SLOT_NUM - 1 ) ) )
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}

		if( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][0] != 1133 )
		{
			mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 8 );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
	}
	else
    {
    	if (mGAME.CheckNameString( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName ) == FALSE)
        {
        	isChangeNameIntegration = true;
        }
        else
        {
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
        }
    }
	if( !mGAME.CheckNameString( tChangeAvatarName ) )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 6 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );

		return;
	}
	if( strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aGuildName, "" ) != 0  )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 7 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );

		return;
	}
	if( !mDB.GetTribeInfo( &tTribeInfo ) )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 3 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	if( mGAME.ReturnTribeRole( &tTribeInfo, &mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName[0], mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aTribe ) != 0 )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 3 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	for(int i = 0 ; i < MAX_FRIEND_NUM ; ++i)
	{
		if(strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aFriend[i], "" ) != 0  )
		{
			mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 8 );
			mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
			return;
		}
	}
	if( strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aTeacher, "" ) != 0  )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 9 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	if( strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aStudent, "" ) != 0  )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 9 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	mPLAYUSER_COM.U_DEMAND_PROXY_SHOP_INFO_SEND(mUSER[tUserIndex].uID, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName);
	if (mPLAYUSER_COM.mRecv_Result != 0)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	for (index01 = 0; index01 < 5; index01++)
	{
		for (index02 = 0; index02 < 5; index02++)
		{
			if (mPLAYUSER_COM.mRecv_mProxyInfo.mItemInfo[index01][index02][0] > 0)
			{
				mTRANSFER.B_CHANGE_AVATAR_NAME_RECV(5);
				mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
				return;
			}
		}
	}
	if (mPLAYUSER_COM.mRecv_mProxyInfo.mMoney > 0)
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV(4);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mPLAYUSER_COM.mRecv_mProxyInfo.mMoney2 > 0)
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV(4);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	mDB.ChangeCharacterName( &mUSER[tUserIndex].uID[0], tAvatarPost, &mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName[0], &tChangeAvatarName[0], &tResult );
	if( tResult != 0 )
	{
		mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 2 );
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		return;
	}
	if (!mDB.UpdateProxyShopData(mUSER[tUserIndex].uID, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, tChangeAvatarName))
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if (!mDB.UpdateHeroRank(mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, tChangeAvatarName))
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mGAMELOG.GL_501_CHANGE_AVATAR_NAME( &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName[0], &tChangeAvatarName[0] );
	strcpy( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, tChangeAvatarName );
	if (isChangeNameIntegration == false)
    {
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][0] = 0;
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][1] = 0;
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][2] = 0;
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][3] = 0;
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][4] = 0;
        mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory[tPage][tIndex][5] = 0;
        mDB.DB_PROCESS_08( &mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName[0], mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aInventory );
    }
	mTRANSFER.B_CHANGE_AVATAR_NAME_RECV( 0 );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_DEMAND_GIFT_SEND
void W_DEMAND_GIFT_SEND( int tUserIndex )
{
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mMoveZoneResult == 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

 	if( !mDB.DB_PROCESS_09( &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].mGiftInfo[0] ) )
 	{
 		mUSER[tUserIndex].mCheckDemandGiftInfo = FALSE;
 		mTRANSFER.B_DEMAND_GIFT_RECV( 1, &mUSER[tUserIndex].mGiftInfo[0] );
 		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
 		return;
 	}
	mUSER[tUserIndex].mCheckDemandGiftInfo = TRUE;
	mTRANSFER.B_DEMAND_GIFT_RECV( 0, &mUSER[tUserIndex].mGiftInfo[0] );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_WANT_GIFT_SEND
void W_WANT_GIFT_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( !mUSER[tUserIndex].mCheckDemandGiftInfo )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mMoveZoneResult == 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tSort;
	int tGiftIndex;
	int index01;
	int index02;
	int tGiftInfoCheck;

	CopyMemory(&tSort, &tPacket[1], 4);
	CopyMemory(&tGiftIndex, &tPacket[5], 4);

	switch (tSort)
	{
	case 1:
		if (tGiftIndex < 0 || tGiftIndex > 9)
		{
			mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
			return;
		}
		if (mUSER[tUserIndex].mGiftInfo[tGiftIndex][0] < 1)
		{
			mTRANSFER.B_WANT_GIFT_RECV(1);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
			return;
		}
		if ((mUSER[tUserIndex].mGiftInfo[tGiftIndex][0] < 1) || (mUSER[tUserIndex].mGiftInfo[tGiftIndex][0] > 99999))
		{
			mTRANSFER.B_WANT_GIFT_RECV(2);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
			return;
		}
		index02 = 0;
		for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
		{
			if (mUSER[tUserIndex].uSaveItem[index01][0] < 1)
			{
				index02++;
			}
		}
		if (index02 == 0) // Storage Full
		{
			mTRANSFER.B_WANT_GIFT_RECV(2);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
			return;
		}

		for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
		{
			if (mUSER[tUserIndex].uSaveItem[index01][0] > 0)
			{
				continue;
			}
			mUSER[tUserIndex].uSaveItem[index01][0] = mUSER[tUserIndex].mGiftInfo[tGiftIndex][0];
			mUSER[tUserIndex].uSaveItem[index01][1] = 0;
			mUSER[tUserIndex].uSaveItem[index01][2] = 0;
			mUSER[tUserIndex].uSaveItem[index01][3] = 0;
			break;
		}
		mGAMELOG.GL_503_GIFT(&mUSER[tUserIndex].uID[0], mUSER[tUserIndex].mGiftInfo[tGiftIndex][0]);
		CopyMemory(&mUSER[tUserIndex].mAvatarInfo[0].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
		CopyMemory(&mUSER[tUserIndex].mAvatarInfo[1].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
		CopyMemory(&mUSER[tUserIndex].mAvatarInfo[2].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
		mUSER[tUserIndex].mGiftInfo[tGiftIndex][0] = 0;
		mDB.DB_PROCESS_10(&mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].mGiftInfo[0]);
		mDB.DB_PROCESS_11(&mUSER[tUserIndex].uID[0], mUSER[tUserIndex].uSaveItem);
		mTRANSFER.B_WANT_GIFT_RECV(0);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;

	case 2:
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
}
//W_DEMAND_ZONE_SERVER_INFO_1
void W_DEMAND_ZONE_SERVER_INFO_1( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mMoveZoneResult == 1 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tAvatarPost;
	CopyMemory( &tAvatarPost, &tPacket[1], 4 );

	if( ( tAvatarPost < 0 ) || ( tAvatarPost > 2 ) || ( strcmp( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, "" ) == 0 ) )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mCENTER_COM.U_GET_ZONE_SERVER_INFO_1( mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aLogoutInfo[0] );
	if( mCENTER_COM.mRecv_Result != 0 )
	{
		mTRANSFER.B_DEMAND_ZONE_SERVER_INFO_1_RESULT( 1, &mCENTER_COM.mRecv_IP[0], mCENTER_COM.mRecv_Port, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aLogoutInfo[0]);
		mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
		__LogMgr()->Log ("!Did not receive the information about zone(%d) server address [%s:%d].\n", mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aLogoutInfo[0], mCENTER_COM.mRecv_IP, mCENTER_COM.mRecv_Port);
		return;
	}
	mPLAYUSER_COM.U_REGISTER_USER_FOR_LOGIN_3_SEND( mUSER[tUserIndex].mPlayUserIndex, &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].mAvatarInfo[tAvatarPost] );
	if( mPLAYUSER_COM.mRecv_Result != 0 )
	{
		__LogMgr()->Log ("!Failed to register a character on the playuser server(%d).\n", mPLAYUSER_COM.mRecv_Result);
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mRegisterTime = GetTickCount();
	mUSER[tUserIndex].mMoveZoneResult = 1;
	mTRANSFER.B_DEMAND_ZONE_SERVER_INFO_1_RESULT( 0, &mCENTER_COM.mRecv_IP[0], mCENTER_COM.mRecv_Port, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aLogoutInfo[0] );
	mUSER[tUserIndex].Send( TRUE, (char *) &mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize );
}
//W_FAIL_MOVE_ZONE_1_SEND
void W_FAIL_MOVE_ZONE_1_SEND( int tUserIndex )
{
	char *tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if( !mUSER[tUserIndex].mCheckValidState )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mSecondLoginSort != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	if( mUSER[tUserIndex].mMoveZoneResult == 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();
	mUSER[tUserIndex].mMoveZoneResult = 0;
	mPLAYUSER_COM.U_REGISTER_USER_FOR_LOGIN_2_SEND( mUSER[tUserIndex].mPlayUserIndex, &mUSER[tUserIndex].uID[0] );
	if( mPLAYUSER_COM.mRecv_Result != 0 )
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mUSER[tUserIndex].mRegisterTime = GetTickCount();
}
//W_DEMAND_WEBMALL_SEND
void W_DEMAND_WEBMALL_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if (!mUSER[tUserIndex].mCheckValidState)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	mTRANSFER.B_DEMAND_WEBMALL_SEND(1, mUSER[tUserIndex].uGameWebMallCash, 40, &mGAME.mGameWebMall);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
//W_BUY_WEBMALL_SEND
void W_BUY_WEBMALL_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[8];
	if (!mUSER[tUserIndex].mCheckValidState)
	{
		mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
		return;
	}
	int tItemIndex;
	int index01;
	int index02;
	int index03;
	int index04;
	CopyMemory(&tItemIndex, &tPacket[1], 4);

	if (mUSER[tUserIndex].uGameWebMallCash < mGAME.mGameWebMall.mWebMall[tItemIndex][1])
	{
		mTRANSFER.B_BUY_WEBMALL_SEND(1, mUSER[tUserIndex].uGameWebMallCash);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mGAME.mGameWebMall.mWebMall[tItemIndex][0] < 1)
	{
		mTRANSFER.B_BUY_WEBMALL_SEND(7, mUSER[tUserIndex].uGameWebMallCash);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}

	index02 = 0;
	for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
	{
		if (mUSER[tUserIndex].uSaveItem[index01][0] < 1)
		{
			index02++;
		}
	}
	if (index02 == 0)
	{
		mTRANSFER.B_BUY_WEBMALL_SEND(7, mUSER[tUserIndex].uGameWebMallCash);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}

	for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
	{
		if (mUSER[tUserIndex].uSaveItem[index01][0] > 0)
		{
			continue;
		}
		mUSER[tUserIndex].uSaveItem[index01][0] = mGAME.mGameWebMall.mWebMall[tItemIndex][0];
		mUSER[tUserIndex].uSaveItem[index01][1] = 0;
		mUSER[tUserIndex].uSaveItem[index01][2] = 0;
		mUSER[tUserIndex].uSaveItem[index01][3] = 0;
		break;
	}
	mUSER[tUserIndex].uGameWebMallCash -= mGAME.mGameWebMall.mWebMall[tItemIndex][1];
	CopyMemory(&mUSER[tUserIndex].mAvatarInfo[0].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
	CopyMemory(&mUSER[tUserIndex].mAvatarInfo[1].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
	CopyMemory(&mUSER[tUserIndex].mAvatarInfo[2].uSaveItem[0][0], &mUSER[tUserIndex].uSaveItem[0][0], (MAX_SAVE_ITEM_SLOT_NUM * 4 * 4));
	mDB.DB_PROCESS_11(&mUSER[tUserIndex].uID[0], mUSER[tUserIndex].uSaveItem);
	mDB.DB_PROCESS_22(mUSER[tUserIndex].uID, mUSER[tUserIndex].uGameWebMallCash);
	mTRANSFER.B_BUY_WEBMALL_SEND(0, mUSER[tUserIndex].uGameWebMallCash);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
void W_ACCOUNT_CREATE_SEND(int tUserIndex)
{
	mUSER[tUserIndex].Quit(__FILE__, __FUNCTION__, __LINE__);
	return;
}
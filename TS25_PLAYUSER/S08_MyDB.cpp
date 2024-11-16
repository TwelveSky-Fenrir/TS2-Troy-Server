#include "Shengming.h"

MyDB mDB;

MyDB::MyDB( void )
{

}

BOOL MyDB::Init( void )
{
	if (!mDATA.Init(mSERVER_INFO.mDB_1_IP, mSERVER_INFO.mDB_1_PORT, DATABASE_NAME, mSERVER_INFO.mDB_1_ID, mSERVER_INFO.mDB_1_PASSWORD))
	{
		return FALSE;
	}
	if (!mThread.Init(mSERVER_INFO.mDB_1_IP, mSERVER_INFO.mDB_1_PORT, DATABASE_NAME, mSERVER_INFO.mDB_1_ID, mSERVER_INFO.mDB_1_PASSWORD))
	{
		return FALSE;
	}

	return TRUE;
}

void MyDB::Free( void )
{

}

void MyDB::MakeQueryForSave(int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO* tAvatarInfo)
{
	int index01;
	int index02;
	char tempString01[1000];
	char uSaveItem[701];
	char aEquip[526];
	char aInventory[3457];
	char aTrade[201];
	char aStoreItem[1401];
	char aSkill[241];
	char aHotKey[421];
	char aQuestInfo[26];
	char aFriend[121];
	char aAuto[82];
	char aBuff[49];
	char aPetInv[101];
	char aMountData[91];
	char aMountAbility[81];
	char aTradeSocket[401];
	char aEquipSocket[1051];
	char aStoreSocket[2801];
	char aSaveSocket[1401];
	char aInventorySocket[6401]; // 2 * 64 * %0xd%0xd
	char aBooze[51];
	char aBoozeCount[21];

	switch (tSort)
	{
	case 1:
		uSaveItem[0] = '\0';
		for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
		{
			sprintf(tempString01, "%05d%03d%09d%08d", (tAvatarInfo->uSaveItem[index01][0] % 100000), (tAvatarInfo->uSaveItem[index01][1] % 1000), (tAvatarInfo->uSaveItem[index01][2] % 1000000000), (tAvatarInfo->uSaveItem[index01][3] % 100000000));
			strcat(uSaveItem, tempString01);
		}
		// aSaveSocket
		memset(aSaveSocket, 0, sizeof(aSaveSocket));
		aSaveSocket[0] = '\0';
		for (index01 = 0; index01 < 28; index01++)
		{
			sprintf(tempString01, "%010d%010d%010d%010d%010d", (tAvatarInfo->aSaveSocket[index01][0]), (tAvatarInfo->aSaveSocket[index01][1]), (tAvatarInfo->aSaveSocket[index01][2]), (tAvatarInfo->aSaveSocket[index01][3]), (tAvatarInfo->aSaveSocket[index01][4]));
			strcat(aSaveSocket, tempString01);
		}
		sprintf(mThread.mQUERY,"update %s set uSaveMoney=%d, uSaveMoney2=%d, uSaveItem='%s', uSaveSocket='%s' where uID='%s' AND aWorldNumber = '%d'; ", mSERVER_INFO.mDB_1_Table07, tAvatarInfo->uSaveMoney, tAvatarInfo->uSaveMoney2, uSaveItem, aSaveSocket, tID, mSERVER_INFO.mWorldNumber);
		return;
	case 2:
		aEquip[0] = '\0';
		for (index01 = 0; index01 < MAX_EQUIP_SLOT_NUM; index01++)
		{
			sprintf(tempString01, "%05d%03d%09d%08d", (tAvatarInfo->aEquip[index01][0] % 100000), (tAvatarInfo->aEquip[index01][1] % 1000), (tAvatarInfo->aEquip[index01][2] % 1000000000), (tAvatarInfo->aEquip[index01][3] % 100000000));
			strcat(aEquip, tempString01);
		}
		aInventory[0] = '\0';
		for (index01 = 0; index01 < 2; index01++)
		{
			for (index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
			{
				sprintf(tempString01, "%05d%01d%01d%03d%09d%08d", (tAvatarInfo->aInventory[index01][index02][0] % 100000), (tAvatarInfo->aInventory[index01][index02][1] % 10), (tAvatarInfo->aInventory[index01][index02][2] % 10), (tAvatarInfo->aInventory[index01][index02][3] % 1000), (tAvatarInfo->aInventory[index01][index02][4] % 1000000000), (tAvatarInfo->aInventory[index01][index02][5] % 100000000));
				strcat(aInventory, tempString01);
			}
		}
		aTrade[0] = '\0';
		for (index01 = 0; index01 < MAX_TRADE_SLOT_NUM; index01++)
		{
			sprintf(tempString01, "%05d%03d%09d%08d", (tAvatarInfo->aTrade[index01][0] % 100000), (tAvatarInfo->aTrade[index01][1] % 1000), (tAvatarInfo->aTrade[index01][2] % 1000000000), (tAvatarInfo->aTrade[index01][3] % 100000000));
			strcat(aTrade, tempString01);
		}
		aStoreItem[0] = '\0';
		for (index01 = 0; index01 < 2; index01++)
		{
			for (index02 = 0; index02 < MAX_STORE_ITEM_SLOT_NUM; index02++)
			{
				sprintf(tempString01, "%05d%03d%09d%08d", (tAvatarInfo->aStoreItem[index01][index02][0] % 100000), (tAvatarInfo->aStoreItem[index01][index02][1] % 1000), (tAvatarInfo->aStoreItem[index01][index02][2] % 1000000000), (tAvatarInfo->aStoreItem[index01][index02][3] % 100000000));
				strcat(aStoreItem, tempString01);
			}
		}
		aSkill[0] = '\0';
		for (index01 = 0; index01 < MAX_SKILL_SLOT_NUM; index01++)
		{
			sprintf(tempString01, "%03d%03d", (tAvatarInfo->aSkill[index01][0] % 1000), (tAvatarInfo->aSkill[index01][1] % 1000));
			strcat(aSkill, tempString01);
		}
		aHotKey[0] = '\0';
		for (index01 = 0; index01 < 3; index01++)
		{
			for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
			{
				sprintf(tempString01, "%05d%03d%02d", (tAvatarInfo->aHotKey[index01][index02][0] % 100000), (tAvatarInfo->aHotKey[index01][index02][1] % 1000), (tAvatarInfo->aHotKey[index01][index02][2] % 100));
				strcat(aHotKey, tempString01);
			}
		}
		aQuestInfo[0] = '\0';
		sprintf(tempString01, "%05d%05d%05d%05d%05d", (tAvatarInfo->aQuestInfo[0] % 100000), (tAvatarInfo->aQuestInfo[1] % 100000), (tAvatarInfo->aQuestInfo[2] % 100000), (tAvatarInfo->aQuestInfo[3] % 100000), (tAvatarInfo->aQuestInfo[4] % 100000));
		strcat(aQuestInfo, tempString01);
		// FillMemory( &aFriend[0], ( MAX_FRIEND_NUM * ( MAX_AVATAR_NAME_LENGTH - 1 ) ), '@' );
		memset(aFriend, '@', (MAX_FRIEND_NUM * (MAX_AVATAR_NAME_LENGTH - 1)));
		for (index01 = 0; index01 < MAX_FRIEND_NUM; index01++)
		{
			CopyMemory(&aFriend[(index01 * 12 + 0)], &tAvatarInfo->aFriend[index01][0], strlen(tAvatarInfo->aFriend[index01]));
		}
		aFriend[120] = '\0';
		// AutoHunt
		memset(aAuto, 0, 82);
		snprintf(aAuto, 82,"%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d%03d", tAvatarInfo->aAutoHuntUNK, tAvatarInfo->aAutoHuntData[0][0], tAvatarInfo->aAutoHuntData[0][1], tAvatarInfo->aAutoHuntData[1][0], tAvatarInfo->aAutoHuntData[1][1], tAvatarInfo->aAutoHuntData[2][0], tAvatarInfo->aAutoHuntData[2][1], tAvatarInfo->aAutoHuntData[3][0], tAvatarInfo->aAutoHuntData[3][1], tAvatarInfo->aAutoHuntData[4][0], tAvatarInfo->aAutoHuntData[4][1], tAvatarInfo->aAutoHuntData[5][0], tAvatarInfo->aAutoHuntData[5][1], tAvatarInfo->aAutoHuntData[6][0], tAvatarInfo->aAutoHuntData[6][1], tAvatarInfo->aAutoHuntData[7][0], tAvatarInfo->aAutoHuntData[7][1], tAvatarInfo->aStandStillOrMovingHunt, tAvatarInfo->aAutoSkillAttack[0][0], tAvatarInfo->aAutoSkillAttack[0][1], tAvatarInfo->aAutoSkillAttack[1][0], tAvatarInfo->aAutoSkillAttack[1][1], tAvatarInfo->aNumberOfMonsters, tAvatarInfo->aItemPickUp, tAvatarInfo->aInsufficientBag, tAvatarInfo->aActUponDeath, tAvatarInfo->aTakePetFood);

		// Auto Buff
		memset(aBuff, 0, 49);
		aBuff[0] = '\0';
		for (index01 = 0; index01 < 8; index01++)
		{
			for (index02 = 0; index02 < 2; index02++)
			{
				sprintf(tempString01, "%03d", tAvatarInfo->aAutoBuffScrollSkillSlots[index01][index02]);
				strcat(aBuff, tempString01);
			}
		}

		// Pet Inventory
		memset(aPetInv, 0, 101);
		aPetInv[0] = '\0';
		for (index01 = 0; index01 < 20; index01++)
		{
			sprintf(tempString01, "%05d", tAvatarInfo->aPetInventoryData[index01]);
			strcat(aPetInv, tempString01);
		}

		// Mount Activity and Exp
		memset(aMountData, 0, 91);
		aMountData[0] = '\0';
		for (index01 = 0; index01 < 10; index01++)
		{
			sprintf(tempString01, "%09d", tAvatarInfo->aAnimalExpActivity[index01]);
			strcat(aMountData, tempString01);
		}

		// Mount Ability
		memset(aMountAbility, 0, 81);
		aMountAbility[0] = '\0';
		for (index01 = 0; index01 < 10; index01++)
		{
			sprintf(tempString01, "%08d", tAvatarInfo->aAnimalAbilityStats[index01]);
			strcat(aMountAbility, tempString01);
		}

		// If Query causes problem to Playuser. Switch DB Engine from InnoDB to MyISAM
		// aTradeSocket
		memset(aTradeSocket, 0, sizeof(aTradeSocket));
		aTradeSocket[0] = '\0';
		for (index01 = 0; index01 < 8; index01++)
		{
			sprintf(tempString01, "%010d%010d%010d%010d%010d", (tAvatarInfo->aTradeSocket[index01][0]), (tAvatarInfo->aTradeSocket[index01][1]), (tAvatarInfo->aTradeSocket[index01][2]), (tAvatarInfo->aTradeSocket[index01][3]), (tAvatarInfo->aTradeSocket[index01][4]));
			strcat(aTradeSocket, tempString01);
		}

		// aEquipSocket
		memset(aEquipSocket, 0, sizeof(aEquipSocket));
		aEquipSocket[0] = '\0';
		for (index01 = 0; index01 < 13; index01++)
		{
			sprintf(tempString01, "%010d%010d%010d%010d%010d", (tAvatarInfo->aEquipSocket[index01][0]), (tAvatarInfo->aEquipSocket[index01][1]), (tAvatarInfo->aEquipSocket[index01][2]), (tAvatarInfo->aEquipSocket[index01][3]), (tAvatarInfo->aEquipSocket[index01][4]));
			strcat(aEquipSocket, tempString01);
		}

		// aStoreSocket
		memset(aStoreSocket, 0, sizeof(aStoreSocket));
		aStoreSocket[0] = '\0';
		for (index01 = 0; index01 < 2; index01++)
		{
			for (index02 = 0; index02 < 28; index02++)
			{
				sprintf(tempString01, "%010d%010d%010d%010d%010d", (tAvatarInfo->aStoreSocket[index01][index02][0]), (tAvatarInfo->aStoreSocket[index01][index02][1]), (tAvatarInfo->aStoreSocket[index01][index02][2]), (tAvatarInfo->aStoreSocket[index01][index02][3]), (tAvatarInfo->aStoreSocket[index01][index02][4]));
				strcat(aStoreSocket, tempString01);
			}
		}

		// aInventorySocket
		memset(aInventorySocket, 0, sizeof(aInventorySocket));
		aInventorySocket[0] = '\0';
		for (index01 = 0; index01 < 2; index01++)
		{
			for (index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
			{
				sprintf(tempString01, "%010d%010d%010d%010d%010d", (tAvatarInfo->aInventorySocket[index01][index02][0]), (tAvatarInfo->aInventorySocket[index01][index02][1]), (tAvatarInfo->aInventorySocket[index01][index02][2]), (tAvatarInfo->aInventorySocket[index01][index02][3]), (tAvatarInfo->aInventorySocket[index01][index02][4]));
				strcat(aInventorySocket, tempString01);
			}
		}

		// Booze
		memset(aBooze, 0, 51);
		aBooze[0] = '\0';
		for (index01 = 0; index01 < 10; index01++)
		{
			sprintf(tempString01, "%05d", tAvatarInfo->aWineBottle[index01]);
			strcat(aBooze, tempString01);
		}

		// aBoozeCount
		memset(aBoozeCount, 0, 21);
		for (index01 = 0; index01 < 10; index01++)
		{
			sprintf(tempString01, "%02d", tAvatarInfo->aWineBottle1Quantity[index01]);
			strcat(aBoozeCount, tempString01);
		}

		sprintf(
			mThread.mQUERY, "update %s set aVisibleState=%d,aSpecialState=%d,aPlayTime1=%d,aPlayTime2=%d"
			",aKillOtherTribe=%d,aTribe=%d,aPreviousTribe=%d,aGender=%d,aHeadType=%d,aFaceType=%d,aLevel1=%d,aLevel2=%d"
			",aGeneralExperience1=%d,aGeneralExperience2=%d,aVit=%d,aStr=%d,aInt=%d,aDex=%d,aEatLifePotion=%d"
			",aEatManaPotion=%d,aStateBonusPoint=%d,aSkillPoint=%d,aEquip='%s',aExpandInventoryDate=%d,aMoney=%d"
			",aInventory='%s',aTradeMoney=%d,aTrade='%s',aExpandStoreDate=%d,aStoreMoney=%d,aStoreItem='%s',aSkill='%s'"
			",aHotKey='%s',aQuestInfo='%s',aFriend='%s',aTeacher='%s',aStudent='%s',aTeacherPoint=%d,aGuildMarkNum=%d"
			",aGuildMarkEffect=%d,aLogoutInfo01=%d,aLogoutInfo02=%d,aLogoutInfo03=%d,aLogoutInfo04=%d,aLogoutInfo05=%d"
			",aLogoutInfo06=%d,aProtectForDeath=%d,aProtectForDestroy=%d,aDoubleExpTime1=%d,aDoubleExpTime2=%d"
			",aDoubleKillNumTime=%d,aDoubleKillExpTime=%d,aNineTowerKeyNum=%d,aZone101TypeTime=%d"
			",aZone125TypeTime=%d,aZone126TypeTime=%d,aKillMonsterNum=%d,aSearchAndBuyDate=%d"
			",aAutoLifeRatio=%d,aAutoManaRatio=%d,aAnimal01=%d,aAnimal02=%d,aAnimal03=%d,aAnimal04=%d,aAnimal05=%d"
			",aAnimal06=%d,aAnimal07=%d,aAnimal08=%d,aAnimal09=%d,aAnimal10=%d,aAnimalIndex=%d,aAnimalTime=%d"
			",aCostume01=%d,aCostume02=%d,aCostume03=%d,aCostume04=%d,aCostume05=%d,aCostume06=%d,aCostume07=%d,aCostume08=%d,aCostume09=%d,aCostume10=%d"
			",aCostumeIndex=%d,aHalo=%d,aRebirth=%d,aTitle=%d,aMoney2=%d,aStoreMoney2=%d,aTradeMoney2=%d,aEatElementAtkDefPotion=%d"
			",aExpPill=%d,aDamageBoostScroll=%d,aHealthBoostScroll=%d,aCriticalBoostScroll=%d,aMountAbsorbTime=%d,aEatStrengthPotion=%d"
			",aEatAgilityPotion=%d,aWingProtectionScroll=%d,aPreventRefineBreak=%d,aIOBTime=%d,aIOS1Time=%d,aIOS2Time=%d,aIOS3Time=%d,aIOS4Time=%d"
			",aIOS5Time=%d,aIOS6Time=%d,iUseOrnament=%d,iGoldOrnamentTime=%d,iSilverOrnamentTime=%d,aLifeOrDeath=%d,aRankPoints=%d,aRankAbility=%d"
			",aAutoBuffDate=%d,aAutoHuntDate=%d,aAutoHuntHour=%d,aDoubleBuffTime=%d,aDailyWars=%d,aDailyPVPKill=%d,aDailyPVMKill=%d,aDailyOnTime=%d"
			",aCPProtCharm=%d,aAutoHunt='%s',aAutoBuffData='%s',aPetInventory='%s',aMountExpActivity='%s',aMountAbilities='%s',aExpandPetInventory=%d"
			",aFactionNoticeScroll=%d,aFactionReturnScroll=%d,aTradeSocket='%s',aEquipSocket='%s',aStoreSocket='%s',aInventorySocket='%s'"
			",aTribeVoteDate=%d,aPetExpBoostScroll=%d,aLuckyUpgrade=%d,aLuckyCombine=%d,aLuckyDrop=%d,aDoubleIOBKey=%d,aBooze='%s',aBoozeCount='%s'"
			",aRageCount=%d,aRageBurstPill=%d,aDoubleRageGain=%d,aCapsuleMallPoints=%d,aCapsuleOnlineTime=%d,aPKPoints=%d,aBeginnerRewardState=%d"
			",aWarriorPill=%d,aPremium=%d,aProxyShopTime=%d,aPreventImproveDown=%d,aHornVeinUnlockCount=%d,aMetastatisLevel=%d,aMetastatisVit=%d"
			",aMetastatisInt=%d,aMetastatisStr=%d,aMetastatisDex=%d,aHornVeinShield=%d,aVitOrb=%d,aIntOrb=%d,aStrOrb=%d,aDexOrb=%d"
			",aHwangoldan=%d,aSungoldan=%d,aEnchantTalisman=%d,aEnchantTalismanSP=%d,aWingTalisman=%d"
			" where aName='%s' AND aWorldNumber = '%d';",
			mSERVER_INFO.mDB_1_Table09,
			tAvatarInfo->aVisibleState,
			tAvatarInfo->aSpecialState,
			tAvatarInfo->aPlayTime1,
			tAvatarInfo->aPlayTime2,
			tAvatarInfo->aKillOtherTribe,
			tAvatarInfo->aTribe,
			tAvatarInfo->aPreviousTribe,
			tAvatarInfo->aGender,
			tAvatarInfo->aHeadType,
			tAvatarInfo->aFaceType,
			tAvatarInfo->aLevel1,
			tAvatarInfo->aLevel2,
			tAvatarInfo->aGeneralExperience1,
			tAvatarInfo->aGeneralExperience2,
			tAvatarInfo->aVit,
			tAvatarInfo->aStr,
			tAvatarInfo->aInt,
			tAvatarInfo->aDex,
			tAvatarInfo->aEatLifePotion,
			tAvatarInfo->aEatManaPotion,
			tAvatarInfo->aStateBonusPoint,
			tAvatarInfo->aSkillPoint,
			aEquip,
			tAvatarInfo->aExpandInventoryDate,
			tAvatarInfo->aMoney,
			aInventory,
			tAvatarInfo->aTradeMoney,
			aTrade,
			tAvatarInfo->aExpandStoreDate,
			tAvatarInfo->aStoreMoney,
			aStoreItem,
			aSkill,
			aHotKey,
			aQuestInfo,
			aFriend,
			tAvatarInfo->aTeacher,
			tAvatarInfo->aStudent,
			tAvatarInfo->aTeacherPoint,
			tAvatarInfo->aGuildMarkNum,
			tAvatarInfo->aGuildMarkEffect,
			tAvatarInfo->aLogoutInfo[0],
			tAvatarInfo->aLogoutInfo[1],
			tAvatarInfo->aLogoutInfo[2],
			tAvatarInfo->aLogoutInfo[3],
			tAvatarInfo->aLogoutInfo[4],
			tAvatarInfo->aLogoutInfo[5],
			tAvatarInfo->aProtectForDeath,
			tAvatarInfo->aProtectForDestroy,
			tAvatarInfo->aDoubleExpTime1,
			tAvatarInfo->aDoubleExpTime2,
			tAvatarInfo->aDoubleKillNumTime,
			tAvatarInfo->aDoubleKillExpTime,
			tAvatarInfo->aNineTowerKeyNum,
			tAvatarInfo->aZone101TypeTime,
			tAvatarInfo->aZone125TypeTime,
			tAvatarInfo->aZone126TypeTime,
			tAvatarInfo->aKillMonsterNum,
			tAvatarInfo->aSearchAndBuyDate,
			tAvatarInfo->aAutoLifeRatio,
			tAvatarInfo->aAutoChiRatio,
			tAvatarInfo->aAnimal[0],
			tAvatarInfo->aAnimal[1],
			tAvatarInfo->aAnimal[2],
			tAvatarInfo->aAnimal[3],
			tAvatarInfo->aAnimal[4],
			tAvatarInfo->aAnimal[5],
			tAvatarInfo->aAnimal[6],
			tAvatarInfo->aAnimal[7],
			tAvatarInfo->aAnimal[8],
			tAvatarInfo->aAnimal[9],
			tAvatarInfo->aAnimalIndex,
			tAvatarInfo->aAnimalTime,
			tAvatarInfo->aCostume[0],
			tAvatarInfo->aCostume[1],
			tAvatarInfo->aCostume[2],
			tAvatarInfo->aCostume[3],
			tAvatarInfo->aCostume[4],
			tAvatarInfo->aCostume[5],
			tAvatarInfo->aCostume[6],
			tAvatarInfo->aCostume[7],
			tAvatarInfo->aCostume[8],
			tAvatarInfo->aCostume[9],
			tAvatarInfo->aCostumeIndex,
			tAvatarInfo->aUpgradeValue,
			tAvatarInfo->aRebirth,
			tAvatarInfo->aTitle,
			tAvatarInfo->aMoney2,
			tAvatarInfo->aStoreMoney2,
			tAvatarInfo->aTradeMoney2,
			tAvatarInfo->aEatElementAtkDefPotion,
			tAvatarInfo->aExpPill,
			tAvatarInfo->aDamageBoostScroll,
			tAvatarInfo->aHealthBoostScroll,
			tAvatarInfo->aCriticalBoostScroll,
			tAvatarInfo->aMountAbsorbTime,
			tAvatarInfo->aEatStrengthPotion,
			tAvatarInfo->aEatAgilityPotion,
			tAvatarInfo->aWingProtectionScroll,
			tAvatarInfo->aPreventRefineBreak,
			tAvatarInfo->aIslandOfBloodTime,
			tAvatarInfo->aIslandOfSoul1Time,
			tAvatarInfo->aIslandOfSoul2Time,
			tAvatarInfo->aIslandOfSoul3Time,
			tAvatarInfo->aIslandOfSoul4Time,
			tAvatarInfo->aIslandOfSoul5Time,
			tAvatarInfo->aIslandOfSoul6Time,
			tAvatarInfo->iUseOrnament,
			tAvatarInfo->iGoldOrnamentRemainsTime,
			tAvatarInfo->iSilverOrnamentRemainsTime,
			tAvatarInfo->aLifeOrDeath,
			tAvatarInfo->aRankPoints,
			tAvatarInfo->aRankAbility,
			tAvatarInfo->aAutoBuffScroll,
			tAvatarInfo->aAutoHunt7Day,
			tAvatarInfo->aAutoHunt5Hour,
			tAvatarInfo->aDoubleBuffTime,
			tAvatarInfo->aDailyWarCount,
			tAvatarInfo->aDailyPVPCount,
			tAvatarInfo->aDailyPVMKillCount,
			tAvatarInfo->aDailyOnlineTime,
			tAvatarInfo->aCPProtectionCharm,
			aAuto,
			aBuff,
			aPetInv,
			aMountData,
			aMountAbility,
			tAvatarInfo->aPetInventoryDate,
			tAvatarInfo->aFactionNoticeScroll,
			tAvatarInfo->aFactionReturnScroll,
			aTradeSocket,
			aEquipSocket,
			aStoreSocket,
			aInventorySocket,
			tAvatarInfo->aTribeVoteDate,
			tAvatarInfo->aPat_Exp_x2_Time,
			tAvatarInfo->aLuckyUpgrade,
			tAvatarInfo->aLuckyCombine,
			tAvatarInfo->aDoubleDropTime,
			tAvatarInfo->aDoubleIslandOfBloodTimeUse,
			aBooze,
			aBoozeCount,
			tAvatarInfo->aFuryCount,
			tAvatarInfo->aRageBurstPill,
			tAvatarInfo->aDoubleRageGain,
			tAvatarInfo->aCapsulePointFromMall,
			tAvatarInfo->aCapsuleOnlineTime,
			tAvatarInfo->aPK,
			tAvatarInfo->aBeginnerPackageIcon,
			tAvatarInfo->aHeroPill,
			tAvatarInfo->aPremiumService,
			tAvatarInfo->aProxyShopTime,
			tAvatarInfo->aPreventImproveDown,
			tAvatarInfo->aHornVeinUnlockCount,
			tAvatarInfo->aMetastatisLevel,
			tAvatarInfo->aMetastatisVit,
			tAvatarInfo->aMetastatisInt,
			tAvatarInfo->aMetastatisStr,
			tAvatarInfo->aMetastatisDex,
			tAvatarInfo->aHornVeinShield,
			tAvatarInfo->aMetastatisVitOrb,
			tAvatarInfo->aMetastatisIntOrb,
			tAvatarInfo->aMetastatisStrOrb,
			tAvatarInfo->aMetastatisDexOrb,
			tAvatarInfo->aHwangoldan,
			tAvatarInfo->aSungoldan,
			tAvatarInfo->aEnchantTalisman,
			tAvatarInfo->aEnchantTalismanSP,
			tAvatarInfo->aWingEnchantTalisman

			,
			tAvatarInfo->aName, mSERVER_INFO.mWorldNumber);
		return;
	case 3:
		sprintf(mThread.mQUERY, "update %s set uLoginState=0, uUpdateTime=now() where uID='%s'; ", mSERVER_INFO.mDB_2_Table01, tID);
		return;
	default:
		strcpy(mThread.mQUERY, "");
		return;
	}
}

BOOL MyDB::DB_PROCESS_01( char tID[MAX_USER_ID_LENGTH], char *tIp )
{
	sprintf( mDATA.mQUERY, "update %s set uLoginState=1,uUpdateTime=now(),uIP='%s' where uID='%s'; ", mSERVER_INFO.mDB_2_Table01, tIp, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_02( char tID[MAX_USER_ID_LENGTH])
{
	sprintf( mDATA.mQUERY, "update %s set uLoginState=0, uUpdateTime=now() where uID='%s'; ", mSERVER_INFO.mDB_2_Table01, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_03( int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO *tAvatarInfo, AUTH_INFO *tAuthInfo )
{
	int iAffected;
	int iCounts;
	long tAvatarNameNum;
	long tIDNum;
	char tQuery[MAX_QUERY_BUFFER_SIZE];
	MYSQL_ROW row;
	MYSQL_RES *res = NULL;

	MakeQueryForSave( 1, &tID[0], tAvatarInfo);
	if (!mThread.Execute())
	{
		return FALSE;
	}

	MakeQueryForSave( 2, &tID[0], tAvatarInfo);
	if (!mThread.Execute())
	{
		return FALSE;
	}

	sprintf( mThread.mQUERY, "SELECT count(uID) FROM %s WHERE uID='%s';", mSERVER_INFO.mDB_2_Table02, tID);
	if (!mThread.Execute())
	{
		return FALSE;
	}
	if (!mThread.Fetch())
	{
		return FALSE;
	}
	tIDNum = mThread.GetInt(1);
	if (tIDNum == 0)
	{
		sprintf(mThread.mQUERY,
			"insert into %s values ('%s',%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d);", mSERVER_INFO.mDB_2_Table02, tID,
			tAuthInfo->AuthType, tAuthInfo->FindFlag, tAuthInfo->MoveFlag, tAuthInfo->MoveZoneFlag, tAuthInfo->CallFlag,
			tAuthInfo->HideFlag, tAuthInfo->ShowFlag, tAuthInfo->KickFlag, tAuthInfo->BlockFlag, tAuthInfo->MonCallFlag, tAuthInfo->EquipFlag,
			tAuthInfo->UnequipFlag, tAuthInfo->YchatFlag, tAuthInfo->NchatFlag, tAuthInfo->NoticeFlag, tAuthInfo->ItemFlag, tAuthInfo->MoneyFlag,
			tAuthInfo->ExpFlag, tAuthInfo->DieFlag, tAuthInfo->GodFlag, tAuthInfo->ChatFlag, tAuthInfo->TradeFlag, tAuthInfo->ShopFlag,
			tAuthInfo->PShopFlag, tAuthInfo->GItemFlag, tAuthInfo->DItemFlag, tAuthInfo->AttackFlag, tAuthInfo->UZonemoveFlag, tAuthInfo->tLoginRewardState, tAuthInfo->tLoginRewardDay);
	}
	else
	{
		sprintf(mThread.mQUERY,
			"update %s set AuthType=%d,FindFlag=%d,MoveFlag=%d,MoveZoneFlag=%d,CallFlag=%d,HideFlag=%d,ShowFlag=%d,KickFlag=%d,BlockFlag=%d,MonCallFlag=%d"
			",EquipFlag=%d,UnequipFlag=%d,YchatFlag=%d,NchatFlag=%d,NoticeFlag=%d,ItemFlag=%d,MoneyFlag=%d,ExpFlag=%d,DieFlag=%d,GodFlag=%d,ChatFlag=%d"
			",TradeFlag=%d,ShopFlag=%d,PShopFlag=%d,GItemFlag=%d,DItemFlag=%d,AttackFlag=%d,UZonemoveFlag=%d,tLoginRewardState=%d,tLoginRewardDay=%d"
			" where uID='%s';",
			mSERVER_INFO.mDB_2_Table02, tAuthInfo->AuthType, tAuthInfo->FindFlag, tAuthInfo->MoveFlag, tAuthInfo->MoveZoneFlag, tAuthInfo->CallFlag,
			tAuthInfo->HideFlag, tAuthInfo->ShowFlag, tAuthInfo->KickFlag, tAuthInfo->BlockFlag, tAuthInfo->MonCallFlag, tAuthInfo->EquipFlag,
			tAuthInfo->UnequipFlag, tAuthInfo->YchatFlag, tAuthInfo->NchatFlag, tAuthInfo->NoticeFlag, tAuthInfo->ItemFlag, tAuthInfo->MoneyFlag,
			tAuthInfo->ExpFlag, tAuthInfo->DieFlag, tAuthInfo->GodFlag, tAuthInfo->ChatFlag, tAuthInfo->TradeFlag, tAuthInfo->ShopFlag,
			tAuthInfo->PShopFlag, tAuthInfo->GItemFlag, tAuthInfo->DItemFlag, tAuthInfo->AttackFlag, tAuthInfo->UZonemoveFlag, tAuthInfo->tLoginRewardState, tAuthInfo->tLoginRewardDay,
			tID);
	}
	if (!mThread.Execute())
	{
		return FALSE;
	}

	if( tSort == 1 )
	{
		MakeQueryForSave( 3, &tID[0], tAvatarInfo);
		if (!mThread.Execute())
		{
			return FALSE;
		}
	}
	

	return TRUE;
}

BOOL MyDB::DB_PROCESS_05( int tUserNum )
{
	sprintf( mDATA.mQUERY, "update %s set mMaxUserNum=%d WHERE aWorldNumber = '%d'", mSERVER_INFO.mDB_1_Table01, tUserNum, mSERVER_INFO.mWorldNumber );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::BanAccount( char tID[MAX_USER_ID_LENGTH] )
{
	sprintf( mDATA.mQUERY, "update %s set uBlockInfo=99999999 where uID='%s'; ", mSERVER_INFO.mDB_2_Table01, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::BanAccountWithHWID( char tID[MAX_USER_ID_LENGTH], int tPlayUserIndex)
{
	sprintf( mDATA.mQUERY, "update %s set uBlockInfo=99999999 where uID='%s'; ", mSERVER_INFO.mDB_2_Table01, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	sprintf( mDATA.mQUERY, "insert into hwidban values ('%s', '%s')", mGAME.mHardwareID[tPlayUserIndex], tID);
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

	sprintf( mDATA.mQUERY, "select mTribeVoteInfo,mTribe01Master,mTribe01SubMasterInfo,mTribe02Master,mTribe02SubMasterInfo,mTribe03Master,mTribe03SubMasterInfo,mTribe04Master,mTribe04SubMasterInfo from %s WHERE aWorldNumber = %d", mSERVER_INFO.mDB_1_Table08, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	strncpy(mTribeVoteInfo, mDATA.GetString(1), 1041);
	strncpy(mTribe01Master, mDATA.GetString(2), MAX_AVATAR_NAME_LENGTH - 1);
	strncpy(mTribe01SubMasterInfo, mDATA.GetString(3), 145);
	strncpy(mTribe02Master, mDATA.GetString(4), MAX_AVATAR_NAME_LENGTH - 1);
	strncpy(mTribe02SubMasterInfo, mDATA.GetString(5), 145);
	strncpy(mTribe03Master, mDATA.GetString(6), MAX_AVATAR_NAME_LENGTH - 1);
	strncpy(mTribe03SubMasterInfo, mDATA.GetString(7), 145);
	strncpy(mTribe04Master, mDATA.GetString(8), MAX_AVATAR_NAME_LENGTH - 1);
	strncpy(mTribe04SubMasterInfo, mDATA.GetString(9), 145);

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
		__LogMgr()->Log ("!TribeVoteInfo, the length of the problem was different in %s.\n",
			__FUNCTION__);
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
		__LogMgr()->Log ("!Tribe01SubMasterInfo, the length of the problem was different in %s.\n",
			__FUNCTION__);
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
		__LogMgr()->Log ("!Tribe02SubMasterInfo, the length of the problem was different in %s.\n",
			__FUNCTION__);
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
		__LogMgr()->Log ("!Tribe03SubMasterInfo, the length of the problem was different in %s.\n",
			__FUNCTION__);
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
		__LogMgr()->Log ("!Tribe04SubMasterInfo, the length of the problem was different in %s.\n",
			__FUNCTION__);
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
	strcpy( tTribeInfo->mTribeMaster[1], mTribe01Master );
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
	strcpy( tTribeInfo->mTribeMaster[2], mTribe01Master );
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
	strcpy( tTribeInfo->mTribeMaster[3], mTribe01Master );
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

BOOL MyDB::DB_PROCESS_16(int tFaction, int tFactionPoint)
{
	sprintf(mDATA.mQUERY, "update worldinfo set mTribe%dPoint=%d ", tFaction, tFactionPoint);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_17(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char* tProxyShopInfo, int tMoney, int tMoney2, char* tProxyShopSocketInfo)
{
	char tIsExist = 0;

	sprintf(mDATA.mQUERY, "select count(*) from proxyshopinfo where uID='%s' and aName='%s'", tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tIsExist = mDATA.GetInt(1);

	if (0 == tIsExist)
	{
		sprintf(mDATA.mQUERY, "insert into proxyshopinfo (uID,aName,tProxyInfo,tProxyMoney,tProxyMoney2,tProxySocketInfo) values ('%s','%s','%s','%d','%d','%s')", tID, tAvatarName, tProxyShopInfo, tMoney, tMoney2, tProxyShopSocketInfo);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}
	else
	{
		sprintf(mDATA.mQUERY, "update proxyshopinfo set tProxyInfo='%s',tProxyMoney=%d,tProxyMoney2=%d,tProxySocketInfo='%s' where uID = '%s' and aName = '%s'", tProxyShopInfo, tMoney, tMoney2, tProxyShopSocketInfo, tID, tAvatarName);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}

	return TRUE;
}
BOOL MyDB::DB_PROCESS_18(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], PROXYSHOP_INFO* tProxyInfo)
{
	char tIsExist = 0;
	char aProxyInfo[10000];
	char aProxySocketInfo[10000];
	int index01;
	int index02;
	char tempString01[1000];

	sprintf(mDATA.mQUERY, "select count(*) from proxyshopinfo where uID='%s' and aName='%s'", tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tIsExist = mDATA.GetInt(1);

	if (tIsExist == 0)
	{
		memset(&aProxyInfo, '0', 1050);
		memset(&aProxySocketInfo, '0', 1250);
		sprintf(mDATA.mQUERY, "insert into proxyshopinfo (uID,aName,tProxyInfo,tProxyMoney,tProxyMoney2,tProxySocketInfo) values ('%s','%s','%s','0','0','%s')", tID, tAvatarName, aProxyInfo, aProxySocketInfo);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}

	sprintf(mDATA.mQUERY, "select tProxyInfo,tProxyMoney,tProxyMoney2,tProxySocketInfo from proxyshopinfo where uID='%s' and aName='%s'", tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	strncpy(aProxyInfo, mDATA.GetString(1), 1050);
	tProxyInfo->mMoney = mDATA.GetInt(2);
	tProxyInfo->mMoney2 = mDATA.GetInt(3);
	strncpy(aProxySocketInfo, mDATA.GetString(4), 1250);

	for (index01 = 0; index01 < 25; index01++)
	{
		CopyMemory(&tempString01, &aProxyInfo[index01 * 42 + 0], 6);
		tempString01[6] = '\0';
		tProxyInfo->mItemInfo[index01 / 5][index01 % 5][0] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxyInfo[index01 * 42 + 6], 9);
		tempString01[9] = '\0';
		tProxyInfo->mItemInfo[index01 / 5][index01 % 5][1] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxyInfo[index01 * 42 + 15], 9);
		tempString01[9] = '\0';
		tProxyInfo->mItemInfo[index01 / 5][index01 % 5][2] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxyInfo[index01 * 42 + 24], 9);
		tempString01[9] = '\0';
		tProxyInfo->mItemInfo[index01 / 5][index01 % 5][3] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxyInfo[index01 * 42 + 33], 9);
		tempString01[9] = '\0';
		tProxyInfo->mItemInfo[index01 / 5][index01 % 5][4] = atoi(tempString01);
	}
	for (index01 = 0; index01 < 25; index01++)
	{
		CopyMemory(&tempString01, &aProxySocketInfo[index01 * 50 + 0], 10);
		tempString01[10] = '\0';
		tProxyInfo->mItemSocket[index01 / 5][index01 % 5][0] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxySocketInfo[index01 * 50 + 10], 10);
		tempString01[10] = '\0';
		tProxyInfo->mItemSocket[index01 / 5][index01 % 5][1] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxySocketInfo[index01 * 50 + 20], 10);
		tempString01[10] = '\0';
		tProxyInfo->mItemSocket[index01 / 5][index01 % 5][2] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxySocketInfo[index01 * 50 + 30], 10);
		tempString01[10] = '\0';
		tProxyInfo->mItemSocket[index01 / 5][index01 % 5][3] = atoi(tempString01);

		CopyMemory(&tempString01, &aProxySocketInfo[index01 * 50 + 40], 10);
		tempString01[10] = '\0';
		tProxyInfo->mItemSocket[index01 / 5][index01 % 5][4] = atoi(tempString01);
	}

	return TRUE;
}
BOOL MyDB::DB_PROCESS_19(char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], char* tProxyShopInfo, int tMoney, int tMoney2, char* tProxyShopSocketInfo)
{
	int tTempProxyMoney;
	int tTempProxyMoney2;
	LONGLONG tCheckValue;

	sprintf(mDATA.mQUERY, "select tProxyMoney,tProxyMoney2 from proxyshopinfo where uID='%s' and aName='%s'", tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tTempProxyMoney = mDATA.GetInt(1);
	tTempProxyMoney2 = mDATA.GetInt(2);

	tCheckValue = (LONGLONG)tTempProxyMoney + (LONGLONG)tMoney;

	if (tCheckValue > MAX_NUMBER_SIZE)
	{
		tTempProxyMoney2 += 2;
		tTempProxyMoney = tCheckValue - MAX_NUMBER_SIZE;
	}
	else
	{
		tTempProxyMoney = tTempProxyMoney + tMoney;
	}

	sprintf(mDATA.mQUERY, "update proxyshopinfo set tProxyInfo='%s',tProxyMoney=%d,tProxyMoney2=%d,tProxySocketInfo='%s' where uID = '%s' and aName = '%s'", tProxyShopInfo, tTempProxyMoney, tTempProxyMoney2, tProxyShopSocketInfo, tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}
BOOL MyDB::DB_PROCESS_20(char* tID, int tAmount)
{
	sprintf(mDATA.mQUERY, "update memberinfo set uCash=uCash + %d where uID='%s' ", tAmount, tID);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}
BOOL MyDB::DB_PROCESS_22(int tSort, HERO_RANKING_INFO* mHeroRank, char* tNameForAdd, int tHeroPoints, int tTribeForInsert, int tClaimState[4][10])
{
	int index01;
	int index02;
	char tAvatarName[4][10][MAX_AVATAR_NAME_LENGTH];
	int tPoints[4][10];
	int tTribe[4][10];
	int tIsExist = 0;
	int Claim;

	if (tSort == 1) // Get Current
	{
		for (index01 = 0; index01 < 4; index01++)
		{
			index02 = 0;
			sprintf(mDATA.mQUERY, "select * from herorankcurrent where aTribe=%d order by aPoints DESC limit 10", index01);
			if (!mDATA.Execute())
			{
				return FALSE;
			}
			while (mDATA.Fetch())
			{
				strncpy(&mHeroRank->mAvatarName[index01][index02][0], mDATA.GetString(1), MAX_AVATAR_NAME_LENGTH);
				mHeroRank->mAvatarPoint[index01][index02] = mDATA.GetInt(2);
				index02++;
			}
		}
	}
	else if (tSort == 2) // Get Old
	{
		for (index01 = 0; index01 < 4; index01++)
		{
			index02 = 0;
			sprintf(mDATA.mQUERY, "select * from herorankold where aTribe=%d order by aPoints DESC limit 10", index01);
			if (!mDATA.Execute())
			{
				return FALSE;
			}
			while (mDATA.Fetch())
			{
				strncpy(&mHeroRank->mAvatarName[index01][index02][0], mDATA.GetString(1), MAX_AVATAR_NAME_LENGTH);
				mHeroRank->mAvatarPoint[index01][index02] = mDATA.GetInt(2);
				tClaimState[index01][index02] = mDATA.GetInt(3);
				index02++;
			}
		}
	}
	else if (tSort == 3) // Transfer Current to Old For Reward
	{
		ZeroMemory(&tAvatarName, sizeof(tAvatarName));
		ZeroMemory(&tPoints, sizeof(tPoints));
		ZeroMemory(&tTribe, sizeof(tTribe));

		for (index01 = 0; index01 < 4; index01++)
		{
			index02 = 0;
			sprintf(mDATA.mQUERY, "select * from herorankcurrent where aTribe=%d order by aPoints DESC limit 10", index01);
			if (!mDATA.Execute())
			{
				return FALSE;
			}
			while (mDATA.Fetch())
			{
				strncpy(&tAvatarName[index01][index02][0], mDATA.GetString(1), MAX_AVATAR_NAME_LENGTH);
				tPoints[index01][index02] = mDATA.GetInt(2);
				tTribe[index01][index02] = mDATA.GetInt(3);
				index02++;
			}
		}

		sprintf(mDATA.mQUERY, "delete from herorankcurrent");
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		sprintf(mDATA.mQUERY, "delete from herorankold");
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		for (index01 = 0; index01 < 4; index01++)
		{
			for (index02 = 0; index02 < 10; index02++)
			{
				if (strcmp(tAvatarName[index01][index02], "") == 0)
				{
					continue;
				}
				sprintf(mDATA.mQUERY, "insert into herorankold (aName, aPoints, aTribe, aClaimState) values ('%s', '%d', '%d', '0')", tAvatarName[index01][index02], tPoints[index01][index02], tTribe[index01][index02]);
				if (!mDATA.Execute())
				{
					return FALSE;
				}
			}
		}
	}
	else if (tSort == 4) // To Add Points
	{
		sprintf(mDATA.mQUERY, "select count(*) from herorankcurrent where aName='%s'", tNameForAdd);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
		if (!mDATA.Fetch())
		{
			return FALSE;
		}
		tIsExist = mDATA.GetInt(1);

		if (tIsExist == 0)
		{
			sprintf(mDATA.mQUERY, "insert into herorankcurrent (aName, aPoints, aTribe) values ('%s', '%d', '%d')", tNameForAdd, tHeroPoints, tTribeForInsert);
			if (!mDATA.Execute())
			{
				return FALSE;
			}
		}
		else
		{
			sprintf(mDATA.mQUERY, "update herorankcurrent set aPoints=aPoints + %d where aName='%s'", tHeroPoints, tNameForAdd);
			if (!mDATA.Execute())
			{
				return FALSE;
			}
		}
	}
	else if (tSort == 5) // Claim
	{
		sprintf(mDATA.mQUERY, "update herorankold set aClaimState=1 where aName='%s'", tNameForAdd);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}
	else if (tSort == 6) // Change Tribe due to Clan Transfer
	{
		sprintf(mDATA.mQUERY, "update herorankcurrent set aTribe=%d where aName='%s'", tTribeForInsert, tNameForAdd);
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		sprintf(mDATA.mQUERY, "update herorankold set aTribe=%d where aName='%s'", tTribeForInsert, tNameForAdd);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}

	return TRUE;
}
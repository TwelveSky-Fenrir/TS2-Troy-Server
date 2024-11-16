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

void MyDB::MakeQueryForInsert(int tSort, char tID[MAX_USER_ID_LENGTH], AVATAR_INFO* tAvatarInfo)
{
	int index01;
	int index02;
	char tempString01[1000];
	char tTableName[100];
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
	char aEquipSocket[651];
	char aStoreSocket[2801];
	char aSaveSocket[1401];
	char aInventorySocket[6401]; // 2 * 64 * %0xd%0xd
	char aBooze[51];
	char aBoozeCount[21];

	switch (tSort)
	{
	case 1:
		strcpy(tTableName, mSERVER_INFO.mDB_2_Table03);
		break;
	case 2:
		strcpy(tTableName, mSERVER_INFO.mDB_2_Table04);
		break;
	default:
		strcpy(mDATA.mQUERY, "");
		return;
	}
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
	::memset(aFriend, '@', MAX_FRIEND_NUM * (MAX_AVATAR_NAME_LENGTH - 1));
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

	sprintf(mDATA.mQUERY,
		"insert into %s values ( "
		"now(), "
		"'%s', "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"'%s', "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"'%s', "
		"%d, "
		"%d, "
		"'%s', "
		"%d, "
		"'%s', "
		"%d, "
		"%d, "
		"'%s', "
		"'%s', "
		"'%s', "
		"'%s', "
		"'%s', "
		"'%s', "
		"'%s', "
		"%d, "
		"'%s', "
		"%d, "
		"'%s', "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, "
		"%d, " // costumeIndex
		"%d, "
		"%d, "
		"%d, " // aTitle
		"%d, "
		"%d, "
		"%d, " // aTradeMoney2
		"%d, " // aEatElementAtkDefPotion
		"%d, " // aExpPill
		"%d, " // Damage boost
		"%d, " // Health Boost
		"%d, " // Critical Boost
		"%d,"  // Absorption Pill
		"%d,"  // aEatStrengthPotion
		"%d,"  // aEatAgilityPotion
		"%d,"  // WingProtectionScroll
		"%d,"  // PreventRefineBreak
		"%d,"  // IOB
		"%d,"  // IOS1
		"%d,"  // IOS2
		"%d,"  // IOS3
		"%d,"  // IOS4
		"%d,"  // IOS5
		"%d,"  // IOS6
		"%d,"  // iUseOrnament
		"%d,"  // iGoldOrnamentTime
		"%d,"  // iSilverOrnamentTime
		"%d,"  // LifeOrDeath
		"%d,"  // aRankPoints
		"%d,"  // aRankAbility
		"%d,"  // aAutoBuffDate
		"%d,"  // aAutoHuntDate
		"%d,"  // aAutoHuntHour
		"%d,"  // aDoubleBuffTime
		"%d,"  // aDailyWarCount
		"%d,"  // aDailyPVPKill
		"%d,"  // aDailyPVMKill
		"%d,"  // aDailyOnTime
		"%d,"  // aCPProtCharm
		"%s,"  // aAutoHunt
		"%s,"  // aAutoBuffData
		"%s,"  // aPetInventory
		"%s,"  // aMountExpActivity
		"%s,"  // aMountAbility
		"%d,"  // aExpandPetInventory
		"%d,"  // aFactionNoticeScroll
		"%d,"  // aFactionReturnScroll
		"%s,"  // aTradeSocket
		"%s,"  // aEquipSocket
		"%s,"  // aStoreSocket
		"%s," // aInventorySocket
		"%d," // aTribeVoteDate
		"%d," // aPetExpBoostScroll
		"%d," // aLuckyUpgrade
		"%d," // aLuckyCombine
		"%d," // aLuckyDrop
		"%d," // aDoubleIOBKey
		"%s," // aBooze
		"%s," // aBoozeCount
		"%d," // aFuryCount
		"%d," // aRageBurstPill
		"%d," // aDoubleRageGain
		"%d," // aCapsuleMallPoints
		"%d," // aCapsuleOnlineTime
		"%d," // aPKPoints
		"%d," // aBeginnerRewardState
		"%d," // aWarriorPill
		"%d," // aPremium
		"%d," // aProxyShopTime
		"%d,"  // aPreventImproveDown
		"%d,"  // aHornVeinUnlockCount
		"%d,"  // aMetastatisLevel
		"%d,"  // aMetastatisVit
		"%d,"  // aMetastatisInt
		"%d,"  // aMetastatisStr
		"%d,"  // aMetastatisDex
		"%d,"  // aHornVeinShield
		"%d,"  // aVitOrb
		"%d,"  // aIntOrb
		"%d,"  // aStrOrb
		"%d,"  // aDexOrb
		"%d,"  // aHwangoldan
		"%d,"  // aSungoldan
		"%d,"  // aEnchantTalisman
		"%d,"  // aEnchantTalismanSP
		"%d"  // aWingTalisman

		")",
		tTableName,
		tID,
		tAvatarInfo->aVisibleState,
		tAvatarInfo->aSpecialState,
		tAvatarInfo->aPlayTime1,
		tAvatarInfo->aPlayTime2,
		tAvatarInfo->aKillOtherTribe,
		mSERVER_INFO.mWorldNumber,
		tAvatarInfo->aName,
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
		tAvatarInfo->aGuildName,
		tAvatarInfo->aGuildRole,
		tAvatarInfo->aCallName,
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

	);
}

BOOL MyDB::DB_PROCESS_01( void )
{
	int tMaxPlayerNum;
	int tAddPlayerNum;
	int tGagePlayerNum;

	sprintf( mDATA.mQUERY, "SELECT mMaxUserNum, mAddUserNum, mGageUserNum FROM %s WHERE aWorldNumber = %d", mSERVER_INFO.mDB_2_Table01, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tMaxPlayerNum = mDATA.GetInt(1);
	tAddPlayerNum = mDATA.GetInt(2);
	tGagePlayerNum = mDATA.GetInt(3);
	
	if( tMaxPlayerNum < 1 )
	{
		mGAME.mMaxPlayerNum = 0;
		mGAME.mAddPlayerNum = 0;
		mGAME.mGagePlayerNum = tGagePlayerNum;
		mGAME.mPresentPlayerNum = -1;
	}
	else
	{
		mGAME.mMaxPlayerNum = tMaxPlayerNum;
		mGAME.mAddPlayerNum = tAddPlayerNum;
		mGAME.mGagePlayerNum = tGagePlayerNum;
		if( mGAME.mPresentPlayerNum == -1 )
		{
			mGAME.mPresentPlayerNum = 0;
		}
	}

	for(int index01 = 0; index01 < MAX_SIZE_OF_RCMD; index01++) 
	{
		mGAME.mRcmdIld[index01] = 0;
		mGAME.mRcmdPtt[index01] = 0;
		mGAME.mRcmdWrd[index01] = 0;
	}
	return TRUE;
}

void MyDB::GetAccountInfo(char tIP[16], char tID[MAX_USER_ID_LENGTH], char tPassword[MAX_USER_PASSWORD_LENGTH], char uID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH], int* tUserSort, int* tSaveMoney, int* tSaveMoney2, int tSaveItem[MAX_SAVE_ITEM_SLOT_NUM][4], int tSaveSocket[MAX_SAVE_ITEM_SLOT_NUM][MAX_SOCKETSYSTEM_ARRAY], AVATAR_INFO tAvatarInfo[MAX_USER_AVATAR_NUM], AUTH_INFO* tAuthInfo, int* tResult)
{
	int index00;
	int index01;
	int index02;
	int index03;
	int aWorldNumber = 0;
	char tempString01[1000];
	char tempBuffer[4];
	long uLoginState;
	char uIP[16];
	char uPassword[MAX_USER_PASSWORD_LENGTH];
	char uMousePassword[MAX_MOUSE_PASSWORD_LENGTH];
	long uBlockInfo;
	long uUserSort;
	long uPremiumServerExpirationDate;
	int uGameWebMallCash;
	long uIDNum;
	long uSaveMoney;
	long uSaveMoney2;
	char uSaveItem[701];
	char aName[MAX_USER_AVATAR_NUM][MAX_AVATAR_NAME_LENGTH];
	char uIDForCheck[MAX_USER_ID_LENGTH];
	char aEquip[526];
	char aInventory[3457];
	char aTrade[201];
	char aStoreItem[1401];
	char aSkill[241];
	char aHotKey[421];
	char aQuestInfo[26];
	char aFriend[121];
	char gMember[851];
	char aAuto[82];
	char aBuff[49];
	char aPetInv[101];
	char aMountData[91];
	char aMountAbility[81];
	char aTradeSocket[401];
	char aEquipSocket[1051];
	char aStoreSocket[2801];
	char uSaveSocket[1401];
	char aInventorySocket[6401];
	char aBooze[51];
	char aBoozeCount[21];
	bool RealGuild[MAX_USER_AVATAR_NUM];
	bool CheckGuild[MAX_USER_AVATAR_NUM];

	sprintf(mDATA.mQUERY, "select uLoginState, uIP ,a.uID, uPassword, ifnull(uMousePassword, ''), uBlockInfo, uUserSort, ifnull(AuthType, 0), ifnull(FindFlag, 0), ifnull(MoveFlag,0),ifnull(MoveZoneFlag,0), ifnull(CallFlag,0), ifnull(HideFlag,0), ifnull(ShowFlag,0),ifnull(KickFlag,0), ifnull(BlockFlag,0), ifnull(MonCallFlag,0), ifnull(EquipFlag,0),ifnull(UnequipFlag,0), ifnull(YchatFlag,0), ifnull(NchatFlag,0), ifnull(NoticeFlag,0),ifnull(ItemFlag,0), ifnull(MoneyFlag,0), ifnull(ExpFlag,0), ifnull(DieFlag,0),ifnull(GodFlag,0), ifnull(ChatFlag,0), ifnull(TradeFlag,0), ifnull(ShopFlag,0), ifnull(PShopFlag,0), ifnull(GItemFlag,0), ifnull(DItemFlag,0), ifnull(AttackFlag,0), ifnull(UZonemoveFlag,0) from %s a left join %s b on a.uID = b.uID where a.uID='%s';", mSERVER_INFO.mDB_1_Table01, mSERVER_INFO.mDB_1_Table08, tID);
	if (!mDATA.Execute())
	{
		*tResult = __LINE__;
		return;
	}
	if (!mDATA.Fetch())
	{
		*tResult = 1;
		return;
	}
	uLoginState = mDATA.GetInt(1);
	snprintf(uIP, 16, "%s", mDATA.GetString(2));
	snprintf(uID, MAX_USER_ID_LENGTH, "%s", mDATA.GetString(3));
	snprintf(uPassword, MAX_USER_PASSWORD_LENGTH, "%s", mDATA.GetString(4));
	snprintf(uMousePassword, MAX_MOUSE_PASSWORD_LENGTH, "%s", mDATA.GetString(5));
	uBlockInfo = mDATA.GetInt(6);
	uUserSort = mDATA.GetInt(7);
	tAuthInfo->AuthType = mDATA.GetInt(8);
	tAuthInfo->FindFlag = mDATA.GetInt(9);
	tAuthInfo->MoveFlag = mDATA.GetInt(10);
	tAuthInfo->MoveZoneFlag = mDATA.GetInt(11);
	tAuthInfo->CallFlag = mDATA.GetInt(12);
	tAuthInfo->HideFlag = mDATA.GetInt(13);
	tAuthInfo->ShowFlag = mDATA.GetInt(14);
	tAuthInfo->KickFlag = mDATA.GetInt(15);
	tAuthInfo->BlockFlag = mDATA.GetInt(16);
	tAuthInfo->MonCallFlag = mDATA.GetInt(17);
	tAuthInfo->EquipFlag = mDATA.GetInt(18);
	tAuthInfo->UnequipFlag = mDATA.GetInt(19);
	tAuthInfo->YchatFlag = mDATA.GetInt(20);
	tAuthInfo->NchatFlag = mDATA.GetInt(21);
	tAuthInfo->NoticeFlag = mDATA.GetInt(22);
	tAuthInfo->ItemFlag = mDATA.GetInt(23);
	tAuthInfo->MoneyFlag = mDATA.GetInt(24);
	tAuthInfo->ExpFlag = mDATA.GetInt(25);
	tAuthInfo->DieFlag = mDATA.GetInt(26);
	tAuthInfo->GodFlag = mDATA.GetInt(27);
	tAuthInfo->ChatFlag = mDATA.GetInt(28);
	tAuthInfo->TradeFlag = mDATA.GetInt(29);
	tAuthInfo->ShopFlag = mDATA.GetInt(30);
	tAuthInfo->PShopFlag = mDATA.GetInt(31);
	tAuthInfo->GItemFlag = mDATA.GetInt(32);
	tAuthInfo->DItemFlag = mDATA.GetInt(33);
	tAuthInfo->AttackFlag = mDATA.GetInt(34);
	tAuthInfo->UZonemoveFlag = mDATA.GetInt(35);
	
	if (strcmp(tPassword, uPassword) != 0)
	{
		*tResult = 2;
		return;
	}
	/*if( uLoginState == 1 ) // Disable Temporarily to prevent forever stuck. Playuser will prevent login if really logged in.
	{
		*tResult = 8;
		return;
	}*/
	if (uBlockInfo >= mGAME.ReturnNowDate())
	{
		*tResult = 3;
		return;
	}
	if (uUserSort > 0)
	{
		tAuthInfo->AuthType = 1;
	}
	strcpy(tMousePassword, uMousePassword);
	*tUserSort = uUserSort;




	sprintf(mDATA.mQUERY, "select count(uID) from %s where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, uID, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		*tResult = __LINE__;
		return;
	}
	if (!mDATA.Fetch())
	{
		*tResult = __LINE__;
		return;
	}
	uIDNum = mDATA.GetInt(1);

	::memset(uSaveItem, '0', 700);
	::memset(uSaveSocket, '0', sizeof(uSaveSocket) - 1);
	if (uIDNum == 0)
	{
		uSaveMoney = 0;
		uSaveMoney2 = 0;
		uSaveItem[700] = '\0';
		uSaveSocket[sizeof(uSaveSocket) - 1] = '\0';
		strcpy(aName[0], "");
		strcpy(aName[1], "");
		strcpy(aName[2], "");
		sprintf(mDATA.mQUERY, "insert into %s values ( now(),%d, '%s',%d,%d,'%s','%s','%s','%s','%s')", mSERVER_INFO.mDB_2_Table02, mSERVER_INFO.mWorldNumber, uID, uSaveMoney, uSaveMoney2, uSaveItem, uSaveSocket, aName[0], aName[1], aName[2]);
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			return;
		}
	}
	else
	{
		sprintf(mDATA.mQUERY, "select uSaveMoney,uSaveMoney2,uSaveItem,uSaveSocket,aName01,aName02,aName03 from %s where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, uID, mSERVER_INFO.mWorldNumber);
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			return;
		}
		if (!mDATA.Fetch())
		{
			*tResult = __LINE__;
			return;
		}
		uSaveMoney = mDATA.GetInt(1);
		uSaveMoney2 = mDATA.GetInt(2);
		snprintf(uSaveItem, 701, "%s", mDATA.GetString(3));
		snprintf(uSaveSocket, sizeof(uSaveSocket), "%s", mDATA.GetString(4));
		snprintf(aName[0], MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(5));
		snprintf(aName[1], MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(6));
		snprintf(aName[2], MAX_AVATAR_NAME_LENGTH, "%s", mDATA.GetString(7));
	}
	*tSaveMoney = uSaveMoney;
	*tSaveMoney2 = uSaveMoney2;
	for (index01 = 0; index01 < MAX_SAVE_ITEM_SLOT_NUM; index01++)
	{
		CopyMemory(&tempString01[0], &uSaveItem[(index01 * 25 + 0)], 5);
		tempString01[5] = '\0';
		tSaveItem[index01][0] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveItem[(index01 * 25 + 5)], 3);
		tempString01[3] = '\0';
		tSaveItem[index01][1] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveItem[(index01 * 25 + 8)], 9);
		tempString01[9] = '\0';
		tSaveItem[index01][2] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveItem[(index01 * 25 + 17)], 8);
		tempString01[8] = '\0';
		tSaveItem[index01][3] = atoi(tempString01);
	}
	// aSaveSocket
	for (index01 = 0; index01 < 28; index01++)
	{
		CopyMemory(&tempString01[0], &uSaveSocket[index01 * 50 + 0], 10);
		tempString01[10] = '\0';
		tSaveSocket[index01 % 28][0] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveSocket[index01 * 50 + 10], 10);
		tempString01[10] = '\0';
		tSaveSocket[index01 % 28][1] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveSocket[index01 * 50 + 20], 10);
		tempString01[10] = '\0';
		tSaveSocket[index01 % 28][2] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveSocket[index01 * 50 + 30], 10);
		tempString01[10] = '\0';
		tSaveSocket[index01 % 28][3] = atoi(tempString01);
		CopyMemory(&tempString01[0], &uSaveSocket[index01 * 50 + 40], 10);
		tempString01[10] = '\0';
		tSaveSocket[index01 % 28][4] = atoi(tempString01);
	}
	for (index01 = 0; index01 < MAX_USER_AVATAR_NUM; index01++)
	{
		RealGuild[index01] = false;
		CheckGuild[index01] = false;
		memset(gMember, 0, 851);
		strcpy(tAvatarInfo[index01].aName, aName[index01]);
		if (strcmp(tAvatarInfo[index01].aName, "") == 0)
		{
			continue;
		}
		sprintf(mDATA.mQUERY, "SELECT IFNULL(b.aWorldNumber, %d), IFNULL(b.gMember, ''), a.* FROM %s a LEFT OUTER JOIN guildinfo b ON a.aGuildName = b.gName WHERE a.aName='%s' AND a.aWorldNumber = %d", mSERVER_INFO.mWorldNumber, mSERVER_INFO.mDB_2_Table03, tAvatarInfo[index01].aName, mSERVER_INFO.mWorldNumber);
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			return;
		}
		if (!mDATA.Fetch())
		{
			*tResult = __LINE__;
			return;
		}
		aWorldNumber = mDATA.GetInt(1);
		if (aWorldNumber == mSERVER_INFO.mWorldNumber)
		{
			RealGuild[index01] = true;
			snprintf(gMember, 851, "%s", mDATA.GetString(2));
		}
		else if (!RealGuild[index01])
		{
			strcpy(gMember, "");
		}
		strncpy(uIDForCheck, mDATA.GetString(4), MAX_USER_ID_LENGTH - 1);
		tAvatarInfo[index01].aVisibleState = mDATA.GetInt(5);
		tAvatarInfo[index01].aSpecialState = mDATA.GetInt(6);
		tAvatarInfo[index01].aPlayTime1 = mDATA.GetInt(7);
		tAvatarInfo[index01].aPlayTime2 = mDATA.GetInt(8);
		tAvatarInfo[index01].aKillOtherTribe = mDATA.GetInt(9);
		tAvatarInfo[index01].aTribe = mDATA.GetInt(12);
		tAvatarInfo[index01].aPreviousTribe = mDATA.GetInt(13);
		tAvatarInfo[index01].aGender = mDATA.GetInt(14);
		tAvatarInfo[index01].aHeadType = mDATA.GetInt(15);
		tAvatarInfo[index01].aFaceType = mDATA.GetInt(16);
		tAvatarInfo[index01].aLevel1 = mDATA.GetInt(17);
		tAvatarInfo[index01].aLevel2 = mDATA.GetInt(18);
		tAvatarInfo[index01].aGeneralExperience1 = mDATA.GetInt(19);
		tAvatarInfo[index01].aGeneralExperience2 = mDATA.GetInt(20);
		tAvatarInfo[index01].aVit = mDATA.GetInt(21);
		tAvatarInfo[index01].aStr = mDATA.GetInt(22);
		tAvatarInfo[index01].aInt = mDATA.GetInt(23);
		tAvatarInfo[index01].aDex = mDATA.GetInt(24);
		tAvatarInfo[index01].aEatLifePotion = mDATA.GetInt(25);
		tAvatarInfo[index01].aEatManaPotion = mDATA.GetInt(26);
		tAvatarInfo[index01].aStateBonusPoint = mDATA.GetInt(27);
		tAvatarInfo[index01].aSkillPoint = mDATA.GetInt(28);
		strncpy(aEquip, mDATA.GetString(29), 526);
		tAvatarInfo[index01].aExpandInventoryDate = mDATA.GetInt(30);
		tAvatarInfo[index01].aMoney = mDATA.GetInt(31);
		strncpy(aInventory, mDATA.GetString(32), 3457);
		tAvatarInfo[index01].aTradeMoney = mDATA.GetInt(33);
		strncpy(aTrade, mDATA.GetString(34), 201);
		tAvatarInfo[index01].aExpandStoreDate = mDATA.GetInt(35);
		tAvatarInfo[index01].aStoreMoney = mDATA.GetInt(36);
		strncpy(aStoreItem, mDATA.GetString(37), 1401);
		strncpy(aSkill, mDATA.GetString(38), 241);
		strncpy(aHotKey, mDATA.GetString(39), 421);
		strncpy(aQuestInfo, mDATA.GetString(40), 26);
		strncpy(aFriend, mDATA.GetString(41), 121);
		strncpy(tAvatarInfo[index01].aTeacher, mDATA.GetString(42), MAX_AVATAR_NAME_LENGTH - 1);
		strncpy(tAvatarInfo[index01].aStudent, mDATA.GetString(43), MAX_AVATAR_NAME_LENGTH - 1);
		tAvatarInfo[index01].aTeacherPoint = mDATA.GetInt(44);
		strncpy(tAvatarInfo[index01].aGuildName, mDATA.GetString(45), MAX_GUILD_NAME_LENGTH - 1);
		tAvatarInfo[index01].aGuildRole = mDATA.GetInt(46);
		strncpy(tAvatarInfo[index01].aCallName, mDATA.GetString(47), MAX_CALL_NAME_LENGTH - 1);
		tAvatarInfo[index01].aGuildMarkNum = mDATA.GetInt(48);
		tAvatarInfo[index01].aGuildMarkEffect = mDATA.GetInt(49);
		tAvatarInfo[index01].aLogoutInfo[0] = mDATA.GetInt(50);
		tAvatarInfo[index01].aLogoutInfo[1] = mDATA.GetInt(51);
		tAvatarInfo[index01].aLogoutInfo[2] = mDATA.GetInt(52);
		tAvatarInfo[index01].aLogoutInfo[3] = mDATA.GetInt(53);
		tAvatarInfo[index01].aLogoutInfo[4] = mDATA.GetInt(54);
		tAvatarInfo[index01].aLogoutInfo[5] = mDATA.GetInt(55);
		tAvatarInfo[index01].aProtectForDeath = mDATA.GetInt(56);
		tAvatarInfo[index01].aProtectForDestroy = mDATA.GetInt(57);
		tAvatarInfo[index01].aDoubleExpTime1 = mDATA.GetInt(58);
		tAvatarInfo[index01].aDoubleExpTime2 = mDATA.GetInt(59);
		tAvatarInfo[index01].aDoubleKillNumTime = mDATA.GetInt(60);
		tAvatarInfo[index01].aDoubleKillExpTime = mDATA.GetInt(61);
		tAvatarInfo[index01].aNineTowerKeyNum = mDATA.GetInt(62);
		tAvatarInfo[index01].aZone101TypeTime = mDATA.GetInt(63);
		tAvatarInfo[index01].aZone125TypeTime = mDATA.GetInt(64);
		tAvatarInfo[index01].aZone126TypeTime = mDATA.GetInt(65);
		tAvatarInfo[index01].aKillMonsterNum = mDATA.GetInt(66);
		tAvatarInfo[index01].aSearchAndBuyDate = mDATA.GetInt(67);
		tAvatarInfo[index01].aAutoLifeRatio = mDATA.GetInt(68);
		tAvatarInfo[index01].aAutoChiRatio = mDATA.GetInt(69);
		tAvatarInfo[index01].aAnimal[0] = mDATA.GetInt(70);
		tAvatarInfo[index01].aAnimal[1] = mDATA.GetInt(71);
		tAvatarInfo[index01].aAnimal[2] = mDATA.GetInt(72);
		tAvatarInfo[index01].aAnimal[3] = mDATA.GetInt(73);
		tAvatarInfo[index01].aAnimal[4] = mDATA.GetInt(74);
		tAvatarInfo[index01].aAnimal[5] = mDATA.GetInt(75);
		tAvatarInfo[index01].aAnimal[6] = mDATA.GetInt(76);
		tAvatarInfo[index01].aAnimal[7] = mDATA.GetInt(77);
		tAvatarInfo[index01].aAnimal[8] = mDATA.GetInt(78);
		tAvatarInfo[index01].aAnimal[9] = mDATA.GetInt(79);
		tAvatarInfo[index01].aAnimalIndex = mDATA.GetInt(80);
		tAvatarInfo[index01].aAnimalTime = mDATA.GetInt(81);
		tAvatarInfo[index01].aCostume[0] = mDATA.GetInt(82);
		tAvatarInfo[index01].aCostume[1] = mDATA.GetInt(83);
		tAvatarInfo[index01].aCostume[2] = mDATA.GetInt(84);
		tAvatarInfo[index01].aCostume[3] = mDATA.GetInt(85);
		tAvatarInfo[index01].aCostume[4] = mDATA.GetInt(86);
		tAvatarInfo[index01].aCostume[5] = mDATA.GetInt(87);
		tAvatarInfo[index01].aCostume[6] = mDATA.GetInt(88);
		tAvatarInfo[index01].aCostume[7] = mDATA.GetInt(89);
		tAvatarInfo[index01].aCostume[8] = mDATA.GetInt(90);
		tAvatarInfo[index01].aCostume[9] = mDATA.GetInt(91);
		tAvatarInfo[index01].aCostumeIndex = mDATA.GetInt(92);
		tAvatarInfo[index01].aUpgradeValue = mDATA.GetInt(93);
		tAvatarInfo[index01].aRebirth = mDATA.GetInt(94);
		tAvatarInfo[index01].aTitle = mDATA.GetInt(95);
		tAvatarInfo[index01].aMoney2 = mDATA.GetInt(96);
		tAvatarInfo[index01].aStoreMoney2 = mDATA.GetInt(97);
		tAvatarInfo[index01].aTradeMoney2 = mDATA.GetInt(98);
		tAvatarInfo[index01].aEatElementAtkDefPotion = mDATA.GetInt(99);
		tAvatarInfo[index01].aExpPill = mDATA.GetInt(100);
		tAvatarInfo[index01].aDamageBoostScroll = mDATA.GetInt(101);
		tAvatarInfo[index01].aHealthBoostScroll = mDATA.GetInt(102);
		tAvatarInfo[index01].aCriticalBoostScroll = mDATA.GetInt(103);
		tAvatarInfo[index01].aMountAbsorbTime = mDATA.GetInt(104);
		tAvatarInfo[index01].aEatStrengthPotion = mDATA.GetInt(105);
		tAvatarInfo[index01].aEatAgilityPotion = mDATA.GetInt(106);
		tAvatarInfo[index01].aWingProtectionScroll = mDATA.GetInt(107);
		tAvatarInfo[index01].aPreventRefineBreak = mDATA.GetInt(108);
		tAvatarInfo[index01].aIslandOfBloodTime = mDATA.GetInt(109);
		tAvatarInfo[index01].aIslandOfSoul1Time = mDATA.GetInt(110);
		tAvatarInfo[index01].aIslandOfSoul2Time = mDATA.GetInt(111);
		tAvatarInfo[index01].aIslandOfSoul3Time = mDATA.GetInt(112);
		tAvatarInfo[index01].aIslandOfSoul4Time = mDATA.GetInt(113);
		tAvatarInfo[index01].aIslandOfSoul5Time = mDATA.GetInt(114);
		tAvatarInfo[index01].aIslandOfSoul6Time = mDATA.GetInt(115);
		tAvatarInfo[index01].iUseOrnament = mDATA.GetInt(116);
		tAvatarInfo[index01].iGoldOrnamentRemainsTime = mDATA.GetInt(117);
		tAvatarInfo[index01].iSilverOrnamentRemainsTime = mDATA.GetInt(118);
		tAvatarInfo[index01].aLifeOrDeath = mDATA.GetInt(119);
		tAvatarInfo[index01].aRankPoints = mDATA.GetInt(120);
		tAvatarInfo[index01].aRankAbility = mDATA.GetInt(121);
		tAvatarInfo[index01].aAutoBuffScroll = mDATA.GetInt(122);
		tAvatarInfo[index01].aAutoHunt7Day = mDATA.GetInt(123);
		tAvatarInfo[index01].aAutoHunt5Hour = mDATA.GetInt(124);
		tAvatarInfo[index01].aDoubleBuffTime = mDATA.GetInt(125);
		tAvatarInfo[index01].aDailyWarCount = mDATA.GetInt(126);
		tAvatarInfo[index01].aDailyPVPCount = mDATA.GetInt(127);
		tAvatarInfo[index01].aDailyPVMKillCount = mDATA.GetInt(128);
		tAvatarInfo[index01].aDailyOnlineTime = mDATA.GetInt(129);
		tAvatarInfo[index01].aCPProtectionCharm = mDATA.GetInt(130);
		strncpy(aAuto, mDATA.GetString(131), 82);
		strncpy(aBuff, mDATA.GetString(132), 49);
		strncpy(aPetInv, mDATA.GetString(133), 101);
		strncpy(aMountData, mDATA.GetString(134), 91);
		strncpy(aMountAbility, mDATA.GetString(135), 81);
		tAvatarInfo[index01].aPetInventoryDate = mDATA.GetInt(136);
		tAvatarInfo[index01].aFactionNoticeScroll = mDATA.GetInt(137);
		tAvatarInfo[index01].aFactionReturnScroll = mDATA.GetInt(138);
		strncpy(aTradeSocket, mDATA.GetString(139), sizeof(aTradeSocket));
		strncpy(aEquipSocket, mDATA.GetString(140), sizeof(aEquipSocket));
		strncpy(aStoreSocket, mDATA.GetString(141), sizeof(aStoreSocket));
		strncpy(aInventorySocket, mDATA.GetString(142), sizeof(aInventorySocket));
		tAvatarInfo[index01].aTribeVoteDate = mDATA.GetInt(143);
		tAvatarInfo[index01].aPat_Exp_x2_Time = mDATA.GetInt(144);
		tAvatarInfo[index01].aLuckyUpgrade = mDATA.GetInt(145);
		tAvatarInfo[index01].aLuckyCombine = mDATA.GetInt(146);
		tAvatarInfo[index01].aDoubleDropTime = mDATA.GetInt(147);
		tAvatarInfo[index01].aDoubleIslandOfBloodTimeUse = mDATA.GetInt(148);
		strncpy(aBooze, mDATA.GetString(149), 51);
		strncpy(aBoozeCount, mDATA.GetString(150), 21);
		tAvatarInfo[index01].aFuryCount = mDATA.GetInt(151);
		tAvatarInfo[index01].aRageBurstPill = mDATA.GetInt(152);
		tAvatarInfo[index01].aDoubleRageGain = mDATA.GetInt(153);
		tAvatarInfo[index01].aCapsulePointFromMall = mDATA.GetInt(154);
		tAvatarInfo[index01].aCapsuleOnlineTime = mDATA.GetInt(155);
		tAvatarInfo[index01].aPK = mDATA.GetInt(156);
		tAvatarInfo[index01].aBeginnerPackageIcon = mDATA.GetInt(157);
		tAvatarInfo[index01].aHeroPill = mDATA.GetInt(158);
		tAvatarInfo[index01].aPremiumService = mDATA.GetInt(159);
		tAvatarInfo[index01].aProxyShopTime = mDATA.GetInt(160);
		tAvatarInfo[index01].aPreventImproveDown = mDATA.GetInt(161);
		tAvatarInfo[index01].aHornVeinUnlockCount = mDATA.GetInt(162);
		tAvatarInfo[index01].aMetastatisLevel = mDATA.GetInt(163);
		tAvatarInfo[index01].aMetastatisVit = mDATA.GetInt(164);
		tAvatarInfo[index01].aMetastatisInt = mDATA.GetInt(165);
		tAvatarInfo[index01].aMetastatisStr = mDATA.GetInt(166);
		tAvatarInfo[index01].aMetastatisDex = mDATA.GetInt(167);
		tAvatarInfo[index01].aHornVeinShield = mDATA.GetInt(168);
		tAvatarInfo[index01].aMetastatisVitOrb = mDATA.GetInt(169);
		tAvatarInfo[index01].aMetastatisIntOrb = mDATA.GetInt(170);
		tAvatarInfo[index01].aMetastatisStrOrb = mDATA.GetInt(171);
		tAvatarInfo[index01].aMetastatisDexOrb = mDATA.GetInt(172);
		tAvatarInfo[index01].aHwangoldan = mDATA.GetInt(173);
		tAvatarInfo[index01].aSungoldan = mDATA.GetInt(174);
		tAvatarInfo[index01].aEnchantTalisman = mDATA.GetInt(175);
		tAvatarInfo[index01].aEnchantTalismanSP = mDATA.GetInt(176);
		tAvatarInfo[index01].aWingEnchantTalisman = mDATA.GetInt(177);

		if ((strstr(gMember, tAvatarInfo[index01].aName) == NULL) && (RealGuild[index01]) && (strlen(tAvatarInfo[index01].aGuildName) > 0))
		{
			strcpy(tAvatarInfo[index01].aGuildName, "");
			tAvatarInfo[index01].aGuildRole = 0;
			strcpy(tAvatarInfo[index01].aCallName, "");
			CheckGuild[index01] = true;
		}
		if (CheckGuild[index01])
		{
			sprintf(mDATA.mQUERY,"UPDATE avatarinfo SET aGuildName = '', aGuildRole = 0, aCallName = '' WHERE aName = '%s' AND aWorldNumber = %d ", tAvatarInfo[index01].aName, mSERVER_INFO.mWorldNumber);
			if (!mDATA.Execute())
			{
				*tResult = __LINE__;
				return;
			}
		}
		if (strcmp(uIDForCheck, uID) != 0)
		{
			mPLAYUSER_COM.U_BLOCK_USER_FOR_LOGIN_1_SEND(uID);
			*tResult = 10;
			return;
		}
		tAvatarInfo[index01].aPlayTime2 = 0;
		for (index02 = 0; index02 < MAX_EQUIP_SLOT_NUM; index02++)
		{
			CopyMemory(&tempString01[0], &aEquip[(index02 * 25 + 0)], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aEquip[index02][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquip[(index02 * 25 + 5)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aEquip[index02][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquip[(index02 * 25 + 8)], 9);
			tempString01[9] = '\0';
			tAvatarInfo[index01].aEquip[index02][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquip[(index02 * 25 + 17)], 8);
			tempString01[8] = '\0';
			tAvatarInfo[index01].aEquip[index02][3] = atoi(tempString01);
		}
		for (index02 = 0; index02 < (MAX_INVENTORY_SLOT_NUM * 2); index02++)
		{
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 0)], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 5)], 1);
			tempString01[1] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 6)], 1);
			tempString01[1] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 7)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][3] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 10)], 9);
			tempString01[9] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][4] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventory[(index02 * 27 + 19)], 8);
			tempString01[8] = '\0';
			tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][5] = atoi(tempString01);
			if (tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][0] == 0)
			{
				tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][1] = 0;
				tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][2] = 0;
				tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][3] = 0;
				tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][4] = 0;
				tAvatarInfo[index01].aInventory[(index02 / MAX_INVENTORY_SLOT_NUM)][(index02 % MAX_INVENTORY_SLOT_NUM)][5] = 0;
			}
		}
		for (index02 = 0; index02 < MAX_TRADE_SLOT_NUM; index02++)
		{
			CopyMemory(&tempString01[0], &aTrade[(index02 * 25 + 0)], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aTrade[index02][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTrade[(index02 * 25 + 5)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aTrade[index02][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTrade[(index02 * 25 + 8)], 9);
			tempString01[9] = '\0';
			tAvatarInfo[index01].aTrade[index02][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTrade[(index02 * 25 + 17)], 8);
			tempString01[8] = '\0';
			tAvatarInfo[index01].aTrade[index02][3] = atoi(tempString01);
		}
		for (index02 = 0; index02 < (MAX_STORE_ITEM_SLOT_NUM * 2); index02++)
		{
			CopyMemory(&tempString01[0], &aStoreItem[(index02 * 25 + 0)], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aStoreItem[(index02 / MAX_STORE_ITEM_SLOT_NUM)][(index02 % MAX_STORE_ITEM_SLOT_NUM)][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreItem[(index02 * 25 + 5)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aStoreItem[(index02 / MAX_STORE_ITEM_SLOT_NUM)][(index02 % MAX_STORE_ITEM_SLOT_NUM)][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreItem[(index02 * 25 + 8)], 9);
			tempString01[9] = '\0';
			tAvatarInfo[index01].aStoreItem[(index02 / MAX_STORE_ITEM_SLOT_NUM)][(index02 % MAX_STORE_ITEM_SLOT_NUM)][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreItem[(index02 * 25 + 17)], 8);
			tempString01[8] = '\0';
			tAvatarInfo[index01].aStoreItem[(index02 / MAX_STORE_ITEM_SLOT_NUM)][(index02 % MAX_STORE_ITEM_SLOT_NUM)][3] = atoi(tempString01);
		}
		for (index02 = 0; index02 < MAX_SKILL_SLOT_NUM; index02++)
		{
			CopyMemory(&tempString01[0], &aSkill[(index02 * 6 + 0)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aSkill[index02][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aSkill[(index02 * 6 + 3)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aSkill[index02][1] = atoi(tempString01);
		}
		for (index02 = 0; index02 < (MAX_HOT_KEY_NUM * 3); index02++)
		{
			CopyMemory(&tempString01[0], &aHotKey[(index02 * 10 + 0)], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aHotKey[(index02 / MAX_HOT_KEY_NUM)][(index02 % MAX_HOT_KEY_NUM)][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aHotKey[(index02 * 10 + 5)], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aHotKey[(index02 / MAX_HOT_KEY_NUM)][(index02 % MAX_HOT_KEY_NUM)][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aHotKey[(index02 * 10 + 8)], 2);
			tempString01[2] = '\0';
			tAvatarInfo[index01].aHotKey[(index02 / MAX_HOT_KEY_NUM)][(index02 % MAX_HOT_KEY_NUM)][2] = atoi(tempString01);
		}
		CopyMemory(&tempString01[0], &aQuestInfo[0], 5);
		tempString01[5] = '\0';
		tAvatarInfo[index01].aQuestInfo[0] = atoi(tempString01);
		CopyMemory(&tempString01[0], &aQuestInfo[5], 5);
		tempString01[5] = '\0';
		tAvatarInfo[index01].aQuestInfo[1] = atoi(tempString01);
		CopyMemory(&tempString01[0], &aQuestInfo[10], 5);
		tempString01[5] = '\0';
		tAvatarInfo[index01].aQuestInfo[2] = atoi(tempString01);
		CopyMemory(&tempString01[0], &aQuestInfo[15], 5);
		tempString01[5] = '\0';
		tAvatarInfo[index01].aQuestInfo[3] = atoi(tempString01);
		CopyMemory(&tempString01[0], &aQuestInfo[20], 5);
		tempString01[5] = '\0';
		tAvatarInfo[index01].aQuestInfo[4] = atoi(tempString01);
		for (index02 = 0; index02 < MAX_FRIEND_NUM; index02++)
		{
			CopyMemory(&tAvatarInfo[index01].aFriend[index02][0], &aFriend[(index02 * 12 + 0)], 12);
			for (index03 = 0; index03 < 12; index03++)
			{
				if (::IsDBCSLeadByte(tAvatarInfo[index01].aFriend[index02][index03]) == TRUE)
				{
					if (index03 != 11)
					{
						index03++;
					}
					continue;
				}

				if (tAvatarInfo[index01].aFriend[index02][index03] == '@')
				{
					break;
				}
			}
			tAvatarInfo[index01].aFriend[index02][index03] = '\0';
		}
		tAvatarInfo[index01].uSaveMoney = *tSaveMoney;
		tAvatarInfo[index01].uSaveMoney2 = *tSaveMoney2;
		for (index02 = 0; index02 < MAX_SAVE_ITEM_SLOT_NUM; index02++)
		{
			tAvatarInfo[index01].uSaveItem[index02][0] = tSaveItem[index02][0];
			tAvatarInfo[index01].uSaveItem[index02][1] = tSaveItem[index02][1];
			tAvatarInfo[index01].uSaveItem[index02][2] = tSaveItem[index02][2];
			tAvatarInfo[index01].uSaveItem[index02][3] = tSaveItem[index02][3];
		}
		for (index02 = 0; index02 < MAX_SAVE_ITEM_SLOT_NUM; index02++)
		{
			tAvatarInfo[index01].aSaveSocket[index02][0] = tSaveSocket[index02][0];
			tAvatarInfo[index01].aSaveSocket[index02][1] = tSaveSocket[index02][1];
			tAvatarInfo[index01].aSaveSocket[index02][2] = tSaveSocket[index02][2];
			tAvatarInfo[index01].aSaveSocket[index02][3] = tSaveSocket[index02][3];
			tAvatarInfo[index01].aSaveSocket[index02][4] = tSaveSocket[index02][4];
		}
		// AutoHunt
		for (index02 = 0; index02 < 27; index02++)
		{
			::memcpy(tempBuffer, &aAuto[index02 * 3], 3);
			tempBuffer[3] = '\0';
			switch (index02)
			{
			case 0:
				tAvatarInfo[index01].aAutoHuntUNK = ::atoi(tempBuffer);
				break;
			case 1:
			case 2:
				tAvatarInfo[index01].aAutoHuntData[0][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 3:
			case 4:
				tAvatarInfo[index01].aAutoHuntData[1][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 5:
			case 6:
				tAvatarInfo[index01].aAutoHuntData[2][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 7:
			case 8:
				tAvatarInfo[index01].aAutoHuntData[3][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 9:
			case 10:
				tAvatarInfo[index01].aAutoHuntData[4][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 11:
			case 12:
				tAvatarInfo[index01].aAutoHuntData[5][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 13:
			case 14:
				tAvatarInfo[index01].aAutoHuntData[6][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 15:
			case 16:
				tAvatarInfo[index01].aAutoHuntData[7][(index02 + 1) % 2] = ::atoi(tempBuffer);
				break;
			case 17:
				tAvatarInfo[index01].aStandStillOrMovingHunt = ::atoi(tempBuffer);
				break;
			case 18:
			case 19:
				tAvatarInfo[index01].aAutoSkillAttack[0][index02 % 2] = ::atoi(tempBuffer);
				break;
			case 20:
			case 21:
				tAvatarInfo[index01].aAutoSkillAttack[1][index02 % 2] = ::atoi(tempBuffer);
				break;
			case 22:
				tAvatarInfo[index01].aNumberOfMonsters = ::atoi(tempBuffer);
				break;
			case 23:
				tAvatarInfo[index01].aItemPickUp = ::atoi(tempBuffer);
				break;
			case 24:
				tAvatarInfo[index01].aInsufficientBag = ::atoi(tempBuffer);
				break;
			case 25:
				tAvatarInfo[index01].aActUponDeath = ::atoi(tempBuffer);
				break;
			case 26:
				tAvatarInfo[index01].aTakePetFood = ::atoi(tempBuffer);
				break;
			}
		}
		// Auto Buff
		for (index02 = 0; index02 < (2 * 8); index02++)
		{
			CopyMemory(&tempString01[0], &aBuff[index02 * 3], 3);
			tempString01[3] = '\0';
			tAvatarInfo[index01].aAutoBuffScrollSkillSlots[index02 / 2][index02 % 2] = atoi(tempString01);
		}
		// PetInventory
		for (index02 = 0; index02 < 20; index02++)
		{
			CopyMemory(&tempString01[0], &aPetInv[index02 * 5], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aPetInventoryData[index02] = atoi(tempString01);
		}
		// aMountExpActivity
		for (index02 = 0; index02 < 10; index02++)
		{
			CopyMemory(&tempString01[0], &aMountData[index02 * 9], 9);
			tempString01[9] = '\0';
			tAvatarInfo[index01].aAnimalExpActivity[index02] = atoi(tempString01);
		}
		// Mount Ability
		for (index02 = 0; index02 < 10; index02++)
		{
			CopyMemory(&tempString01[0], &aMountAbility[index02 * 8], 8);
			tempString01[8] = '\0';
			tAvatarInfo[index01].aAnimalAbilityStats[index02] = atoi(tempString01);
		}
		// aTradeSocket
		for (index02 = 0; index02 < 8; index02++)
		{
			CopyMemory(&tempString01[0], &aTradeSocket[index02 * 50 + 0], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aTradeSocket[index02][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTradeSocket[index02 * 50 + 10], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aTradeSocket[index02][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTradeSocket[index02 * 50 + 20], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aTradeSocket[index02][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTradeSocket[index02 * 50 + 30], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aTradeSocket[index02][3] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aTradeSocket[index02 * 50 + 40], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aTradeSocket[index02][4] = atoi(tempString01);
		}
		// aEquipSocket
		for (index02 = 0; index02 < MAX_EQUIP_SLOT_NUM; index02++)
		{
			CopyMemory(&tempString01[0], &aEquipSocket[index02 * 50 + 0], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aEquipSocket[index02][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquipSocket[index02 * 50 + 10], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aEquipSocket[index02][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquipSocket[index02 * 50 + 20], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aEquipSocket[index02][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquipSocket[index02 * 50 + 30], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aEquipSocket[index02][3] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aEquipSocket[index02 * 50 + 40], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aEquipSocket[index02][4] = atoi(tempString01);
		}
		// aStoreSocket
		for (index02 = 0; index02 < (2 * 28); index02++)
		{
			CopyMemory(&tempString01[0], &aStoreSocket[index02 * 50 + 0], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aStoreSocket[index02 / 28][index02 % 28][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreSocket[index02 * 50 + 10], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aStoreSocket[index02 / 28][index02 % 28][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreSocket[index02 * 50 + 20], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aStoreSocket[index02 / 28][index02 % 28][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreSocket[index02 * 50 + 30], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aStoreSocket[index02 / 28][index02 % 28][3] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aStoreSocket[index02 * 50 + 40], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aStoreSocket[index02 / 28][index02 % 28][4] = atoi(tempString01);
		}
		// aInventorySocket
		for (index02 = 0; index02 < (2 * 64); index02++)
		{
			CopyMemory(&tempString01[0], &aInventorySocket[index02 * 50 + 0], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aInventorySocket[index02 / 64][index02 % 64][0] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventorySocket[index02 * 50 + 10], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aInventorySocket[index02 / 64][index02 % 64][1] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventorySocket[index02 * 50 + 20], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aInventorySocket[index02 / 64][index02 % 64][2] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventorySocket[index02 * 50 + 30], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aInventorySocket[index02 / 64][index02 % 64][3] = atoi(tempString01);
			CopyMemory(&tempString01[0], &aInventorySocket[index02 * 50 + 40], 10);
			tempString01[10] = '\0';
			tAvatarInfo[index01].aInventorySocket[index02 / 64][index02 % 64][4] = atoi(tempString01);
		}
		// aBooze
		for (index02 = 0; index02 < 10; index02++)
		{
			CopyMemory(&tempString01[0], &aBooze[index02 * 5], 5);
			tempString01[5] = '\0';
			tAvatarInfo[index01].aWineBottle[index02] = atoi(tempString01);
		}
		// aBoozeCount
		for (index02 = 0; index02 < 10; index02++)
		{
			CopyMemory(&tempString01[0], &aBoozeCount[index02 * 2], 2);
			tempString01[2] = '\0';
			tAvatarInfo[index01].aWineBottle1Quantity[index02] = atoi(tempString01);
		}
	}
	*tResult = 0;
}

BOOL MyDB::DB_PROCESS_03( char tID[MAX_USER_ID_LENGTH], char tMousePassword[MAX_MOUSE_PASSWORD_LENGTH] )
{
	sprintf( mDATA.mQUERY, "update %s set uMousePassword='%s' where uID='%s'", mSERVER_INFO.mDB_1_Table01, tMousePassword, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

void MyDB::CreateCharacter( int tUserIndex, int tAvatarPost, AVATAR_INFO *tAvatarInfo, int *tResult )
{
	__try
	{
		// insert AvatarNameInfo
		sprintf(mDATA.mQUERY, "insert into %s values ( now(),'%s' )", mSERVER_INFO.mDB_1_Table02, tAvatarInfo->aName);
		if (!mDATA.Execute())
		{
			*tResult = 2;
			return;
		}

		// insert AvatarInfo
		MakeQueryForInsert(1, &mUSER[tUserIndex].uID[0], tAvatarInfo);
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			goto FAIL;
		}

		// update masterinfo name
		switch (tAvatarPost)
		{
		case 0:
			sprintf(mDATA.mQUERY, "update %s set aName01='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tAvatarInfo->aName, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		case 1:
			sprintf(mDATA.mQUERY, "update %s set aName02='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tAvatarInfo->aName, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		case 2:
			sprintf(mDATA.mQUERY, "update %s set aName03='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tAvatarInfo->aName, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		default:
			*tResult = __LINE__;
			goto FAIL;
		}
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			goto FAIL;
		}

		// update TribeControl ( for number of faction characters created )
		switch (tAvatarInfo->aTribe)
		{
		case 0:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType0Count = aTribeType0Count + 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		case 1:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType1Count = aTribeType1Count + 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		case 2:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType2Count = aTribeType2Count + 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		default:
			*tResult = __LINE__;
			return;
		}
		if (!mDATA.Execute())
		{
			*tResult = __LINE__;
			return;
		}
		*tResult = 0;
		return;


	FAIL:
		// delete AvatarNameInfo and AvatarInfo on fail query
		sprintf(mDATA.mQUERY, "delete from %s where aName='%s'", mSERVER_INFO.mDB_1_Table02, tAvatarInfo->aName);
		mDATA.Execute();
		sprintf(mDATA.mQUERY, "delete from %s where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table03, tAvatarInfo->aName, mSERVER_INFO.mWorldNumber);
		mDATA.Execute();
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		printf("mDATA.Execute_HANDLER: %s -- %s -- %d\n", __FILE__, __FUNCTION__, __LINE__);
		*tResult = __LINE__;
	}
}

BOOL MyDB::DeleteCharacter( int tUserIndex, int tAvatarPost )
{
	int tTribeCount[3];

	__try
	{
		// update masterinfo name to blank
		switch (tAvatarPost)
		{
		case 0:
			sprintf(mDATA.mQUERY, "update %s set aName01='' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		case 1:
			sprintf(mDATA.mQUERY, "update %s set aName02='' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		case 2:
			sprintf(mDATA.mQUERY, "update %s set aName03='' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, mUSER[tUserIndex].uID, mSERVER_INFO.mWorldNumber);
			break;
		default:
			return FALSE;
		}
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		// Insert DeleteAvatarInfo
		MakeQueryForInsert(2, &mUSER[tUserIndex].uID[0], &mUSER[tUserIndex].mAvatarInfo[tAvatarPost]);
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		// delete AvatarInfo
		sprintf(mDATA.mQUERY, "delete from %s where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table03, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName, mSERVER_INFO.mWorldNumber);
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		// delete AvatarNameInfo
		sprintf(mDATA.mQUERY, "delete from %s where aName='%s'", mSERVER_INFO.mDB_1_Table02, mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aName);
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		// Decrease TribeControl Faction Character Number
		sprintf(mDATA.mQUERY, "SELECT aTribeType0Count, aTribeType1Count, aTribeType2Count FROM TribeControl WHERE aWorldNumber=%d", mSERVER_INFO.mWorldNumber);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
		if (!mDATA.Fetch())
		{
			return FALSE;
		}
		tTribeCount[0] = mDATA.GetInt(1);
		tTribeCount[1] = mDATA.GetInt(2);
		tTribeCount[2] = mDATA.GetInt(3);

		if (tTribeCount[mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aTribe] == 0)
		{
			return TRUE;
		}

		switch (mUSER[tUserIndex].mAvatarInfo[tAvatarPost].aTribe)
		{
		case 0:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType0Count = aTribeType0Count - 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		case 1:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType1Count = aTribeType1Count - 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		case 2:
			sprintf(mDATA.mQUERY, "UPDATE TribeControl SET aTribeType2Count = aTribeType2Count - 1 WHERE aWorldNumber = %d", mSERVER_INFO.mWorldNumber);
			break;
		default:
			return FALSE;
		}
		if (!mDATA.Execute())
		{
			return FALSE;
		}

		return TRUE;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		printf("mDATA.Execute_HANDLER: %s -- %s -- %d\n", __FILE__, __FUNCTION__, __LINE__);
		return FALSE;
	}
}

void MyDB::ChangeCharacterName( char tID[MAX_USER_ID_LENGTH], int tAvatarPost, char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tChangeAvatarName[MAX_AVATAR_NAME_LENGTH], int *tResult )
{
	__try
	{
		// update AvatarNameInfo table
		sprintf(mDATA.mQUERY, "update %s set aName='%s' where aName='%s'", mSERVER_INFO.mDB_1_Table02, tChangeAvatarName, tAvatarName);
		if (!mDATA.Execute())
		{
			*tResult = 1;
			printf("[%s] tResult[%d]\n", __FUNCTION__, *tResult);
			return;
		}

		// update AvatarInfo table
		sprintf(mDATA.mQUERY, "update %s set aName='%s' where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table03, tChangeAvatarName, tAvatarName, mSERVER_INFO.mWorldNumber);
		if (!mDATA.Execute())
		{
			*tResult = 2;
			printf("[%s] tResult[%d]\n", __FUNCTION__, *tResult);
			goto FAIL;
		}

		// update MasterInfo table
		switch (tAvatarPost)
		{
		case 0:
			sprintf(mDATA.mQUERY, "update %s set aName01='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tChangeAvatarName, tID, mSERVER_INFO.mWorldNumber);
			break;
		case 1:
			sprintf(mDATA.mQUERY, "update %s set aName02='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tChangeAvatarName, tID, mSERVER_INFO.mWorldNumber);
			break;
		case 2:
			sprintf(mDATA.mQUERY, "update %s set aName03='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, tChangeAvatarName, tID, mSERVER_INFO.mWorldNumber);
			break;
		default:
			*tResult = 3;
			printf("[%s] tResult[%d]\n", __FUNCTION__, *tResult);
			goto FAIL;
		}
		if (!mDATA.Execute())
		{
			*tResult = 4;
			printf("[%s] tResult[%d]\n", __FUNCTION__, *tResult);
			goto FAIL;
		}

		*tResult = 0;
		return;

	FAIL:
		// Update AvatarNameInfo and AvatarInfo back to original
		sprintf(mDATA.mQUERY, "update %s set aName='%s' where aName='%s'", mSERVER_INFO.mDB_1_Table02, tAvatarName, tChangeAvatarName);
		mDATA.Execute();
		sprintf(mDATA.mQUERY, "update %s set aName='%s' where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table03, tAvatarName, tChangeAvatarName, mSERVER_INFO.mWorldNumber);
		mDATA.Execute();
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		*tResult = __LINE__;
		printf("mDATA.Execute_HANDLER: %s -- %s -- %d\n", __FILE__, __FUNCTION__, __LINE__);
		return;
	}
}

BOOL MyDB::DB_PROCESS_08( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tInventory[2][MAX_INVENTORY_SLOT_NUM][6] )
{
	int index01;
	int index02;
	char tempString01[1000];
	char aInventory[3457];

	aInventory[0] = '\0';
	for( index01 = 0 ; index01 < 2 ; index01++ )
	{
		for( index02 = 0 ; index02 < MAX_INVENTORY_SLOT_NUM ; index02++ )
		{
			sprintf( tempString01, "%05d%01d%01d%03d%09d%08d", ( tInventory[index01][index02][0] % 100000 ), ( tInventory[index01][index02][1] % 10 ), ( tInventory[index01][index02][2] % 10 ), ( tInventory[index01][index02][3] % 1000 ), ( tInventory[index01][index02][4] % 1000000000 ), ( tInventory[index01][index02][5] % 100000000 ) );
			strcat( aInventory, tempString01 );
		}
	}
	sprintf( mDATA.mQUERY, "update %s set aInventory='%s' where aName='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table03, aInventory, tAvatarName, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_09( char tID[MAX_USER_ID_LENGTH], int tGiftInfo[10][2] )
{
	sprintf( mDATA.mQUERY, "select Gift1,Gift2,Gift3,Gift4,Gift5,Gift6,Gift7,Gift8,Gift9,Gift10 from %s where uID='%s'", mSERVER_INFO.mDB_1_Table03, tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tGiftInfo[0][0] = mDATA.GetInt(1);
	tGiftInfo[1][0] = mDATA.GetInt(2);
	tGiftInfo[2][0] = mDATA.GetInt(3);
	tGiftInfo[3][0] = mDATA.GetInt(4);
	tGiftInfo[4][0] = mDATA.GetInt(5);
	tGiftInfo[5][0] = mDATA.GetInt(6);
	tGiftInfo[6][0] = mDATA.GetInt(7);
	tGiftInfo[7][0] = mDATA.GetInt(8);
	tGiftInfo[8][0] = mDATA.GetInt(9);
	tGiftInfo[9][0] = mDATA.GetInt(10);

	return TRUE;
}

BOOL MyDB::DB_PROCESS_10( char tID[MAX_USER_ID_LENGTH], int tGiftInfo[10][2] )
{
	sprintf( mDATA.mQUERY, "update %s set Gift1=%d,Gift2=%d,Gift3=%d,Gift4=%d,Gift5=%d,Gift6=%d,Gift7=%d,Gift8=%d,Gift9=%d,Gift10=%d where uID='%s'", mSERVER_INFO.mDB_1_Table03, tGiftInfo[0][0], tGiftInfo[1][0], tGiftInfo[2][0], tGiftInfo[3][0], tGiftInfo[4][0], tGiftInfo[5][0], tGiftInfo[6][0], tGiftInfo[7][0], tGiftInfo[8][0], tGiftInfo[9][0], tID );
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_11( char tID[MAX_USER_ID_LENGTH], int tSaveItem[MAX_SAVE_ITEM_SLOT_NUM][4] )
{
	int index01;
	char tempString01[1000];
	char uSaveItem[701];

	uSaveItem[0] = '\0';
	for( index01 = 0 ; index01 < MAX_SAVE_ITEM_SLOT_NUM ; index01++ )
	{
		sprintf( tempString01, "%05d%03d%09d%08d", ( tSaveItem[index01][0] % 100000 ), ( tSaveItem[index01][1] % 1000 ), ( tSaveItem[index01][2] % 1000000000 ), ( tSaveItem[index01][3] % 100000000 ) );
		strcat( uSaveItem, tempString01 );
	}
	sprintf( mDATA.mQUERY, "update %s set uSaveItem='%s' where uID='%s' and aWorldNumber = %d", mSERVER_INFO.mDB_2_Table02, uSaveItem, tID, mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_12( WORLD_INFO *tWorldInfo )
{
	sprintf( mDATA.mQUERY, "select mZone38WinTribe,mTribe1Symbol,mTribe2Symbol,mTribe3Symbol,mTribe4Symbol,mMonsterSymbol,mTribe1Point,mTribe2Point,mTribe3Point,mTribe4Point,mCloseTime,mCloseTribe,mPossibleAlliance01Date,mPossibleAlliance01Info,mPossibleAlliance02Date,mPossibleAlliance02Info,mPossibleAlliance03Date,mPossibleAlliance03Info,mPossibleAlliance04Date,mPossibleAlliance04Info,mAlliance0101,mAlliance0102,mAlliance0201,mAlliance0202,mTribe1VoteState,mTribe2VoteState,mTribe3VoteState,mTribe4VoteState,mClose1VoteState,mClose2VoteState,mClose3VoteState,mClose4VoteState,mTribe4QuestDate,mTribe4QuestState,mTribe4QuestName from %s WHERE aWorldNumber = %d", mSERVER_INFO.mDB_1_Table06, mSERVER_INFO.mWorldNumber);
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
	strncpy(tWorldInfo->mTribe4QuestName, mDATA.GetString(35), MAX_TRIBE4_QUEST_NAME_LENGTH);

	return TRUE;
}

BOOL MyDB::GetTribeInfo( TRIBE_INFO *tTribeInfo )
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

	sprintf( mDATA.mQUERY, "select mTribeVoteInfo,mTribe01Master,mTribe01SubMasterInfo,mTribe02Master,mTribe02SubMasterInfo,mTribe03Master,mTribe03SubMasterInfo,mTribe04Master,mTribe04SubMasterInfo from %s WHERE aWorldNumber = %d", mSERVER_INFO.mDB_1_Table07, mSERVER_INFO.mWorldNumber);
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

BOOL MyDB::DB_PROCESS_15(int aTribe)
{
	int tFlag[3];

	sprintf( mDATA.mQUERY, "SELECT aCreateFlag0, aCreateFlag1, aCreateFlag2 FROM TribeControl WHERE aWorldNumber=%d", mSERVER_INFO.mWorldNumber);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tFlag[0] = mDATA.GetInt(1);
	tFlag[1] = mDATA.GetInt(2);
	tFlag[2] = mDATA.GetInt(3);

	if (tFlag[aTribe] == 0) 
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::CreateAutoAccount(char* tID, char* tPassword)
{
	int tCount = 0;

	sprintf(mDATA.mQUERY, "select count(uID) from memberinfo where uID='%s'", tID);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tCount = mDATA.GetInt(1);
	if (tCount != 0)
	{
		return FALSE;
	}

	sprintf(mDATA.mQUERY, "insert into %s (uID, uPassword) values('%s', '%s');", mSERVER_INFO.mDB_1_Table01, tID, tPassword);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::CreateGiftAccount(char* tID)
{
	int tResult;

	sprintf(mDATA.mQUERY, "select count(uID) from giftinfo where uID='%s'", tID);
	if (!mDATA.Execute())
	{
		return FALSE;
	}
	if (!mDATA.Fetch())
	{
		return FALSE;
	}
	tResult = mDATA.GetInt(1);

	if (tResult == 0)
	{
		sprintf(mDATA.mQUERY, "insert into giftinfo (uID) values('%s');", tID);
		if (!mDATA.Execute())
		{
			return FALSE;
		}
	}

	return TRUE;
}

BOOL MyDB::DB_PROCESS_22(char* tID, int uGameWebMallCash)
{
	sprintf(mDATA.mQUERY, "update memberinfo set uGameWebMallCash=%d where uID='%s'", uGameWebMallCash, tID);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::DeleteProxyShopData(char* tID, char* tAvatarName)
{
	sprintf(mDATA.mQUERY, "delete from proxyshopinfo where uID='%s' and aName='%s'", tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::UpdateProxyShopData(char* tID, char* tAvatarName, char* tAvatarChangeName)
{
	sprintf(mDATA.mQUERY, "update proxyshopinfo set aName='%s' where uID='%s' and aName='%s'", tAvatarChangeName, tID, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::UpdateHeroRank(char* tAvatarName, char* tAvatarChangeName)
{
	sprintf(mDATA.mQUERY, "update herorankcurrent set aName='%s' where aName='%s'", tAvatarChangeName, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	sprintf(mDATA.mQUERY, "update herorankold set aName='%s' where aName='%s'", tAvatarChangeName, tAvatarName);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}

BOOL MyDB::BanAccount(char* tID)
{
	sprintf(mDATA.mQUERY, "update memberinfo set uBlockInfo=99999999 where uID='%s'", tID);
	if (!mDATA.Execute())
	{
		return FALSE;
	}

	return TRUE;
}
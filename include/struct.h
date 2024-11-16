#pragma once

// Core Dumper For Windows
#include "../include/Coredump.h"

// New Feature Definitions
#define TITLE
#define CPRFC
#define REBIRTH
#define FISHING
//#define METASTATIS
//#define NANGIN
//#define CAPSULE
//#define M33
//#define __WREGION__


#define ZONE_MAX_SEND_BUFFER_SIZE									50000
#define ZONE_MAX_RECV_BUFFER_SIZE									10000

#define DATABASE_NAME												"ts25_gamedb"

#define MAX_AVATAR_NAME_LENGTH										13
#define MAX_EQUIP_SLOT_NUM											21
#define MAX_INVENTORY_SLOT_NUM										64
#define MAX_TRADE_SLOT_NUM											8
#define MAX_STORE_ITEM_SLOT_NUM										28
#define MAX_SKILL_SLOT_NUM											40
#define MAX_HOT_KEY_NUM												14
#define MAX_FRIEND_NUM												10
#define MAX_GUILD_NAME_LENGTH										13
#define MAX_CALL_NAME_LENGTH										5
#define MAX_PARTY_NAME_LENGTH										13
#define MAX_TRIBE4_QUEST_NAME_LENGTH								13
#define MAX_SAVE_ITEM_SLOT_NUM										28
#define MAX_TRIBE_VOTE_AVATAR_NUM									10
#define MAX_TRIBE_SUBMASTER_NUM										12
#define MAX_GUILD_AVATAR_NUM										50
#define MAX_GUILD_NOTICE_LENGTH										51
#define MAX_PSHOP_NAME_LENGTH										28
#define MAX_PSHOP_PAGE_NUM											5
#define MAX_PSHOP_SLOT_NUM											5

#define MAX_AVATAR_ANIMAL_NUM										10
#define MAX_CORRECT_ANSWER_NUM										5

// PLAYUSER
#define MAX_ZONE_NUMBER_NUM											350
#define MIN_VALID_ZONE_NUMBER										1
#define MAX_VALID_ZONE_NUMBER										350
#define MAX_SERVER_USER_NUM											500 // Server Maximum Capacity
#define MAX_PLAY_USER_NUM											MAX_SERVER_USER_NUM // Server Maximum Capacity
#define MAX_NUMBER_SIZE												2000000000
#define MAX_TRIBE_BANK_SLOT_NUM										50
#define MAX_HACK_NAME_LENGTH										101

// CENTER
#define MAX_BROADCAST_INFO_SIZE										100

// RELAY
#define MAX_BROADCAST_DATA_SIZE										100//100

// EXTRA
#define MAX_GUILD_WORK_SIZE											500

// GAMELOG
#define MAX_GAMELOG_LENGTH											10000

// LOGIN
#define MAX_USER_ID_LENGTH											14
#define MAX_USER_PASSWORD_LENGTH									33
#define MAX_MOUSE_PASSWORD_LENGTH									5
#define MAX_USER_CARD_NUMBER_LENGTH									33
#define MAX_USER_AVATAR_NUM											3

// ZONE
#define MAX_RADIUS_FOR_NETWORK										450.0f
#define MAX_SELL_ITEM_INFO_NUM										500
#define MAX_AVATAR_OBJECT_NUM										MAX_SERVER_USER_NUM
#define MAX_NPC_OBJECT_NUM											100

#define MAX_AVATAR_EFFECT_SORT_NUM									38

#define MAX_MONSTER_OBJECT_NUM										3000
#define MAX_MONSTER_OBJECT_BASE_1_NUM								2500
#define MAX_MONSTER_OBJECT_BASE_2_NUM								2600
#define MAX_MONSTER_OBJECT_BASE_3_NUM								2700
#define MAX_MONSTER_OBJECT_BASE_4_NUM								2800
#define MAX_MONSTER_OBJECT_BASE_5_NUM								2900

#define MAX_MONSTER_OBJECT_ATTACK_NUM								10
#define MAX_ITEM_OBJECT_NUM											3000
#define MAX_LIMIT_LEVEL_NUM											145
#define MAX_LIMIT_HIGH_LEVEL_NUM									12

#define MAX_CHAT_CONTENT_LENGTH										61
#define MAX_TRIBE_WORK_SIZE											100
#define MAX_PARTY_AVATAR_NUM										5
#define MAX_ITEM_DUPLICATION_NUM									99//99
#define MAX_PAT_ACTIVITY_SIZE										100
#define MAX_IMPROVE_ITEM_NUM										50
#define MAX_IMPROVE_ITEM_NUM_NEXT									50
#define MAX_ADD_ITEM_NUM											12
#define MAX_SOCKETSYSTEM_ARRAY										5
#define MAX_ITEM_TYPE												8
#define MAX_ITEM_SORT												36

const float ANIMAL_RATE_ONE_GRADE = 1.05f;
const float ANIMAL_RATE_TWO_GRADE = 1.1f;
const float ANIMAL_RATE_THREE_GRADE = 1.15f;
const float ANIMAL_RATE_FOUR_GRADE = 1.20f;


typedef struct
{
	int lIndex;
	int lRangeInfo[3];
	int lAttackPower;
	int lDefensePower;
	int lAttackSuccess;
	int lAttackBlock;
	int lElementAttack;
	int lLife;
	int lMana;
}
LEVEL_INFO;

typedef struct
{
	int iIndex;
	char iName[25];
	char iDescription[3][51];
	char iEmpty[2];
	int iType;
	int iSort;
	int iDataNumber2D;
	int iDataNumber3D;
	int iAddDataNumber3D;
	int iLevel;
	int iMartialLevel;
	int iEquipInfo[2];
	int iBuyCost;
	int iSellCost;
	int iBuyCPCost;
	int iLevelLimit;
	int iMartialLevelLimit;
	int iCheckMonsterDrop;
	int iCheckNPCSell;
	int iCheckNPCShop;
	int iCheckAvatarDrop;
	int iCheckAvatarTrade;
	int iCheckAvatarShop;
	int iCheckImprove;
	int iCheckHighImprove;
	int iCheckHighItem;
	int iCheckLowItem;
	int iCheckExchange;
	int iCheckItemSet;
	int iCheckExpire;
	int iCheckPossibleDestroy;
	int iStrength;
	int iWisdom;
	int iVitality;
	int iKi;
	int iLuck;
	int iAttackPower;
	int iDefensePower;
	int iAttackSucess;
	int iAttackBlock;
	int iElementAttackPower;
	int iElementDefensePower;
	int iCritical;
	int iPotionType[2];
	int iGainSkillNumber;
	int iLastAttackBonusInfo[2];
	int iCapeInfo[3];
	int iBonusSkillInfo[8][2];
	int iCheckPossibleUpgradeValue;
} 
ITEM_INFO;

typedef struct
{
	int sManaUse;
	int sRecoverInfo[2];
	int sStunAttack;
	int sStunDefense;
	int sFastRunSpeed;
	int sAttackInfo[3];
	int sRunTime;
	int sChargingDamageUp;
	int sAttackPowerUp;
	int sDefensePowerUp;
	int sAttackSuccessUp;
	int sAttackBlockUp;
	int sElementAttackUp;
	int sElementDefenseUp;
	int sAttackSpeedUp;
	int sRunSpeedUp;
	int sShieldLifeUp;
	int sLuckUp;
	int sCriticalUp;
	int sReturnSuccessUp;
	int sStunDefenseUp;
	int sDestroySuccessUp;
} 
GRADE_INFO_FOR_SKILL;

typedef struct
{
	int sIndex;
	char sName[25];
	char sDescription[10][51];
	char sEmpty[1];
	int sType;
	int sAttackType;
	int sDataNumber2D;
	int sTribeInfo[2];
	int sLearnSkillPoint;
	int sMaxUpgradePoint;
	int sTotalHitNumber;
	int sValidRadius;
	GRADE_INFO_FOR_SKILL sGradeInfo[2];
	int sIsUsingProtect;
	int sProtectValue;
}
SKILL_INFO;

typedef struct
{
	int mIndex;
	char mName[25];
	char mChatInfo[2][101];
	char mEmpty[1];
	int mType;
	int mSpecialType;
	int mDamageType;
	int mDataSortNumber3D;
	int mSize[4];
	int mSizeCategory;
	int mCheckCollision;
	int mFrameInfo[6];
	int mTotalHitNum;
	int mHitFrame[3];
	int mTotalSkillHitNum;
	int mSkillHitFrame[3];
	int mBulletInfo[2];
	int mSummonTime[2];
	int mItemLevel;
	int mMartialItemLevel;
	int mRealLevel;
	int mMartialRealLevel;
	int mGeneralExperience;
	int mPatExperience;
	int mLife;
	int mAttackType;
	int mRadiusInfo[2];
	int mWalkSpeed;
	int mRunSpeed;
	int mDeathSpeed;
	int mAttackPower;
	int mDefensePower;
	int mAttackSuccess;
	int mAttackBlock;
	int mElementAttackPower;
	int mElementDefensePower;
	int mCritical;
	int mFollowInfo[2];
	int mNewKRInfo;
	int mDropMoneyInfo[3];
	int mDropPotionInfo[5][2];
	int mDropItemInfo[12];
	int mDropQuestItemInfo[2];
	int mDropExtraItemInfo[50][2];
} 
MONSTER_INFO;

typedef struct
{
	int nIndex;
	char nName[28];
	int nSpeechNum;
	char nSpeech[5][5][51];
	char nEmpty[1];
	int nTribe;
	int nType;
	int nDataSortNumber2D;
	int nDataSortNumber3D;
	int nSize[3];
	int nMenu[100];
	int nShopInfo[3][28];
	int nSkillInfo1[3][8];
	int nSkillInfo2[3][3][3][8];
	int nGambleCostInfo[145][15];
}
NPC_INFO;

typedef struct
{
	int qIndex;
	char qSubject[51];
	int qCategory;
	int qStep;
	int qLevel;
	int qType;
	int qSort;
	int qSummonInfo[4];
	int qStartNPCNumber;
	int qKeyNPCNumber[5];
	int qEndNPCNumber;
	int qSolution[4];
	int qReward[3][2];
	int qNextIndex;
	char qStartSpeech[15][51];
	int qStartSpeechColor[15];
	char qHurrySpeech[15][51];
	int qHurrySpeechColor[15];
	char qProcessSpeech1[15][51];
	int qProcessSpeech1Color[15];
	char qProcessSpeech2[15][51];
	int qProcessSpeech2Color[15];
	char qProcessSpeech3[15][51];
	int qProcessSpeech3Color[15];
	char qProcessSpeech4[15][51];
	int qProcessSpeech4Color[15];
	char qProcessSpeech5[15][51];
	int qProcessSpeech5Color[15];
	char qSuccessSpeech[15][51];
	int qSuccessSpeechColor[15];
	char qFailureSpeech[15][51];
	int qFailureSpeechColor[15];
	char qCallSpeech[15][51];
	int qCallSpeechColor[15];
}
QUEST_INFO;

typedef struct
{
	int hIndex;
	char hKeyword[5][13];
	int hTribe;
	int hLevel;
	int h2DImage;
}
HELP_INFO;

typedef struct
{
	int sGemMode;
	int sUnknown;
	int sGemLevel;
	int sAdd;
	int sAdd2;
}
SOCKET_INFO;

typedef struct
{
	int aVisibleState;
	int aSpecialState;
	int aPlayTime1;
	int aPlayTime2;
	int aKillOtherTribe;
	char aName[13];
	char aBuff0[3];
	int aTribe;
	int aPreviousTribe;
	int aGender;
	int aHeadType;
	int aFaceType;
	int aLevel1;
	int aLevel2;
	int aGeneralExperience1;
	int aGeneralExperience2;
	int aVit;
	int aStr;
	int aInt;
	int aDex;
	int aEatLifePotion;
	int aEatManaPotion;
	int aStateBonusPoint;
	int aSkillPoint;
	int aEquip[21][4];
	int aExpandInventoryDate;
	int aMoney;
	int aInventory[2][64][6];
	int aTradeMoney;
	int aTrade[8][4];
	int aExpandStoreDate;
	int aStoreMoney;
	int aStoreItem[2][28][4];
	int aSkill[40][2];
	int aHotKey[3][14][3];
	int aQuestInfo[5];
	char aFriend[10][13];
	char aTeacher[13];
	char aStudent[13];
	int aTeacherPoint;
	char aGuildName[13];
	int aGuildRole;
	char aCallName[5];
	int aGuildMarkNum;
	int aGuildMarkEffect;
	int aLogoutInfo[6];
	int aProtectForDeath;
	int aProtectForDestroy;
	int aDoubleExpTime1;
	int aDoubleExpTime2;
	int aDoubleKillNumTime;
	int aDoubleKillExpTime;
	int aNineTowerKeyNum;
	int aZone101TypeTime;
	int aZone125TypeTime;
	int aZone126TypeTime;
	int aKillMonsterNum;
	int aKillMonsterNum2;
	int iKill_Monster_Count;
	int aSearchAndBuyDate;
	int aLifePotionConvertNum;
	int aChiPotionConvertNum;
	int aTribeVoteDate;
	int aAutoLifeRatio;
	int aAutoChiRatio;
	int aEatStrengthPotion;
	int aEatAgilityPotion;
	int aAnimal[10];
	int aAnimalIndex;
	int aAnimalTime;
	int aLuckyCombine;
	int aLuckyUpgrade;
	int aDoubleDropTime;
	int aTitle;
	int aExtinctionScroll;
	int aUpgradeValue;
	int aBeginnerPackageIcon;
	int aCapsuleOnlineTime;
	int aCapsulePVPPoint;
	int aCPProtectionCharm;
	int iUseOrnament;
	int iSilverOrnamentRemainsTime;
	int aIslandOfBloodTime;
	int aIslandOfSoul1Time;
	int aIslandOfSoul2Time;
	int aIslandOfSoul3Time;
	int aIslandOfSoul4Time;
	int aIslandOfSoul5Time;
	int aIslandOfSoul6Time;
	int aRebirth;
	int aLifeOrDeath;
	int aUltimateTicket;
	int iGoldOrnamentRemainsTime;
	int aDoubleIslandOfBloodTimeUse;
	int aSoulBoost;
	int aRegistrationTicket;
	int aRegistration;
	int aPCCafeOnlineTimeToMerit;
	int aDoubleBuffTime;
	int aExpPill;
	int aFactionReturnScroll;
	int aPat_Exp_x2_Time;
	int aDoubleKillNumTime2;
	int uSaveMoney;
	int uSaveItem[28][4];
	char aPartyName[13];
	int aCostume[10];
	int aTimedCostumeInventory[10];
	int aCostumeIndex;
	int aDamageBoostScroll;
	int aHealthBoostScroll;
	int aCriticalBoostScroll;
	int aAutoBuffScroll;
	int aAutoBuffScrollSkillSlots[8][2];
	int aCitadelTicket;
	int aTimeEffectTime;
	int aTimeEffect;
	int aTimeEffect2;
	int aInventorySocket[2][64][5];
	int aEquipSocket[21][5];
	int aTradeSocket[8][5];
	int aStoreSocket[2][28][5];
	int aSaveSocket[28][5];
	int aAutoHunt7Day;
	int aAutoHunt5Hour;
	int aAutoHuntState;
	int aAutoHuntUNK;
	int aAutoHuntData[8][2];
	int aStandStillOrMovingHunt;
	int aAutoSkillAttack[2][2];
	int aNumberOfMonsters;
	int aItemPickUp;
	int aInsufficientBag;
	int aActUponDeath;
	int aTakePetFood;
	int aTakeMountFood;
	int aMoney2;
	int aTradeMoney2;
	int aStoreMoney2;
	int uSaveMoney2;
	int aEatElementAtkDefPotion;
	int aIvyHallTimeR12;
	int aPreventRefineBreak;
	int aEvergreenPalaceTime;
	int aUnsealCharm;
	int aPK;
	int aHeavenlyWarTicket;
	int aTevushiRoad;
	int aIvyHallFishing;
	int aIvyHallRequirementStruct;
	int aProxyShopTime;
	int aMaxHPElixirEatState;
	int aMaxMPElixirEatState;
	int aMaxStrElixirEatState;
	int aMaxAgiElixirEatState;
	int aRankPoints;
	int aRankAbility;
	int aFactionNoticeScroll;
	int aAnimalExpActivity[10];
	int aAnimalAbilityStats[10];
	int aDoubleMountExpTime;
	int aVigilanteScroll;
	int aMountAbsorbTime;
	int aAbsorbState;
	int aCapsulePointFromMall;
	int aFuryCount;
	int aFuryEffectDuration;
	int aFuryState;
	int aRageBurstPill;
	int aDoubleRageGain;
	int aWarriorScroll;
	int aHeroPill;
	int aWingProtectionScroll;
	int aPreventImproveDown;
	int aPetInventoryDate;
	int aPetInventoryData[20];
	int aDailyWarCount;
	int aDailyPVPCount;
	int aDailyPVMKillCount;
	int aDailyOnlineTime;
	int aHeavenlyOrderCharm;
	int aDiamondPill;
	int aTheFortressTime;
	int aWineBottle[10];
	int aWineBottle1Quantity[10];
	int aWineDrinkIndex;
	int aActiveBoozeTime;
	int aCombineSkills[2][14];
	int aNewSkillsState;
	int aLimitedDungeonTicket;
	int aSecretSkillState;
	int aSecretSkillCooldown;
	int aPremiumService;
	int aLunaCharm;
	int aLoginEventClaimState;
	int aLoginGameWebMallPoints;
	int aAttrDungeonTicket;
	int aMountPenglai;
	int aLegendSetPassiveSocketBuffState[6];
	int aCheonganbu;
	int aLegendSetSkillForMount;
	int aHornVeinUnlockCount;
	int aHornVeinShield;
	int aLegendaryCostume[10];
	int aSoulCostumeCapsulePoint;
	int aMetastatisLevel;
	int aMetastatisVit;
	int aMetastatisInt;
	int aMetastatisStr;
	int aMetastatisDex;
	int aHwangoldan;
	int aSungoldan;
	int aThousandMoonBuff;
	int aMetastatisVitOrb;
	int aMetastatisIntOrb;
	int aMetastatisStrOrb;
	int aMetastatisDexOrb;
	int aWolcheonTime;
	int aCheonhadoHallTime;
	int aSkillUpgradePoints;

	int aRebatePoint;
	int aEnchantTalisman;
	int aEnchantTalismanSP;
	int aWingEnchantTalisman;
}
AVATAR_INFO;

typedef struct
{
	float mTrapLocation[5][3];
} 
FACTION_TRAP;

typedef struct
{
	int aAutoBuffSkillSlots[8][2];
} 
AUTOBUFF_DATA;

typedef struct
{
	int		aAutoHuntUNK;
	int		aAutoHuntData[8][2];
	int		aStandStillOrMovingHunt;
	int		aAutoSkillAttack[2][2];
	int		aNumberOfMonsters;
	int		aItemPickUp;
	int		aInsufficientBag;
	int		aActUponDeath;
	int		aTakePetFood;
	int		aTakeMountFood;

}
HUNT_AUTO_INFO;

typedef struct
{
	int mZone038WinTribe;
	int mZone038WinDate;
	int mTribeSymbolBattle;
	int mTribe1Symbol;
	int mTribe2Symbol;
	int mTribe3Symbol;
	int mTribe4Symbol;
	int mMonsterSymbol;
	int mMonsterSymbolDate;
	int mTribePoint[4];
	int mTribeCloseInfo[2];
	int mPossibleAllianceInfo[4][2];
	int mAllianceState[2][2];
	int mTribeVoteState[4];
	int mCloseVoteState[4];
	int mTribe4QuestDate;
	int mTribe4QuestState;
	char mTribe4QuestName[13];
	int mZone049TypeState[13];
	int mZone049TypeStateTime[13];
	int mZone051TypeState[6];
	int mZone051TypeStateTime[6];
	int mZone053TypeState[10];
	int mZone053TypeStateTime[10];
	int mZone175TypeState[4][8];
	int mTribeGuardState[4][4];
	int mZone194State;
	int mValleyOfDeacesedState[3];
	int mValleyOfDeacesedStartState[3];
	float mTribeGeneralExperienceUpRatioInfo[4];
	float mTribeItemDropUpRatioInfo[4];
	float mTribeItemDropUpRatioForMyoungInfo[4];
	int mTribeKillOtherTribeAddValueInfo[4];
	int mTribeMasterCallAbility[4];
	int mZone267TypeState[3];
	int mLifeOrDeathState[20];
	int mZone270TypeState[5];
	int mFortressOfLostSoulState;
	char mHoldingGuild[13];
	char mChallangeGuild[13];
	char mGuildRankName[3][13];
	int mGuildRankPoints[3];
	int mValleyOfTearsState;
	int mBigFourGuildState[4];
	char mBigForGuildName[4][4][13];
	char mBigFourGuildForChallenge[4][13];
	int mZone200TypeState;
	int mFullmoonGroundsState[4];
	int mGoldenMoonTempleState;
	int mProvingGroundsPoint[4];
	int mProvingGroundsState[4];
	int mZone319TypeState[5];
	int mRainWaterHeavenState1;
	int mRainWaterHeavenState2;
} 
WORLD_INFO;

typedef struct
{
	char mTribeVoteName[4][MAX_TRIBE_VOTE_AVATAR_NUM][MAX_AVATAR_NAME_LENGTH];
	int mTribeVoteLevel[4][MAX_TRIBE_VOTE_AVATAR_NUM];
	int mTribeVoteKillOtherTribe[4][MAX_TRIBE_VOTE_AVATAR_NUM];
	int mTribeVotePoint[4][MAX_TRIBE_VOTE_AVATAR_NUM];
	char mTribeMaster[4][MAX_AVATAR_NAME_LENGTH];
	char mTribeSubMaster[4][MAX_TRIBE_SUBMASTER_NUM][MAX_AVATAR_NAME_LENGTH];
	char mValleyOfDeceasedRegistrationLevel[4][5][13];
	char mValleyOfDeceasedRegistrationMaster[4][5][13];
	char mValleyOfDeceasedRegistrationGod[4][5][13];
} 
TRIBE_INFO;

typedef struct
{
	int mTowerInfo[12];
}
TOWER_INFO;

typedef struct
{
	char gName[MAX_GUILD_NAME_LENGTH];
	int gGrade;
	char gMaster01[MAX_AVATAR_NAME_LENGTH];
	char gSubMaster01[MAX_AVATAR_NAME_LENGTH];
	char gSubMaster02[MAX_AVATAR_NAME_LENGTH];
	char gMemberName[MAX_GUILD_AVATAR_NUM][MAX_AVATAR_NAME_LENGTH];
	int gMemberRole[MAX_GUILD_AVATAR_NUM];
	char gMemberCall[MAX_GUILD_AVATAR_NUM][MAX_CALL_NAME_LENGTH];
	char gNotice[4][MAX_GUILD_NOTICE_LENGTH];
	int gScore1;
	int gPoints;
	int gBuffEffectTime;
	int gBuffSort;
	int gMasterEntrustDate;
}
GUILD_INFO;

typedef struct
{
	char mIP[MAX_ZONE_NUMBER_NUM][16];
	int mPort[MAX_ZONE_NUMBER_NUM];
}
ZONE_CONNECTION_INFO;

typedef struct
{
	int mState;
	char mID[MAX_USER_ID_LENGTH];
	int mItemInfo[5];
}
SELL_ITEM_INFO;


typedef struct
{
	DWORD mUniqueNumber;
	char mName[MAX_PSHOP_NAME_LENGTH];
	int mItemInfo[MAX_PSHOP_PAGE_NUM][MAX_PSHOP_SLOT_NUM][9];	//[0]:..,[1]:..,[2]:..,[3]:..,[4]:..,[5]:mPage,[6]:mIndex,[7]:mXPost,[8]:mYPost
	int mItemSocket[5][5][MAX_SOCKETSYSTEM_ARRAY]; //[tPage][tItemMaxNumbers][MaxSocketsystemArray]
}
PSHOP_INFO;

// Proxy Shop items
typedef struct
{
	char mAvatarName[MAX_AVATAR_NAME_LENGTH];
	int mItemInfo[MAX_PSHOP_PAGE_NUM][MAX_PSHOP_SLOT_NUM][5];//[0] - Item [1] - tQuantity [2] - tImprove [3] - tRecognitionNumber [4] - tPrice
	int mItemSocket[5][5][MAX_SOCKETSYSTEM_ARRAY];
	int mMoney;
	int mMoney2;
}
PROXYSHOP_INFO;

//BLOODSTAINED SHOP STRUCT
typedef struct
{
	int mItemInfo[5][10][3];
}
BLOODSTAINEDSHOP_INFO;

//WEBMALL_INFO
typedef struct
{
	int mWebMall[50][4];
}
NEWWEBMALL_INFO;

//HERO_RANKING_SEND
typedef struct
{
	char mAvatarName[4][10][MAX_AVATAR_NAME_LENGTH];
	int mAvatarPoint[4][10];
}
HERO_RANKING_INFO;

#pragma pack (push, 1)
typedef struct
{
	int aType;
	int aSort;
	float aFrame;
	float aLocation[3];
	float aTargetLocation[3];
	float aFront;
	float aTargetFront;
	int aTargetObjectSort;
	int aTargetObjectIndex;
	DWORD aTargetObjectUniqueNumber;
	int aSkillNumber;
	int aSkillGradeNum1;
	int aSkillGradeNum2;
	int aSkillValue;
}
ACTION_INFO;

typedef struct
{
	int aVisibleState;
	int aSpecialState;
	int aKillOtherTribe;
	int aGuildMarkNum;
	char aGuildName[13];
	char aBuff0[3];
	int aGuildRole;
	char aCallName[5];
	char aBuff1[3];
	int aGuildMarkEffect;
	char aName[13];
	char aBuff2[3];
	int aTribe;
	int aPreviousTribe;
	int aGender;
	int aHeadType;
	int aFaceType;
	int aLevel1;
	int aLevel2;
	int aEquipForView[13][2];
	int aAnimalNumber;
	int aTitle; // 1-12 / 101-112 / 201-212 / 301-312 / 401-412
	int aHalo;
	int aRebirth;
	int aZone270TypeBattleTeam;
	ACTION_INFO aAction;
	int aMaxLifeValue;
	int aLifeValue;
	int aMaxManaValue;
	int aManaValue;
	int	aKRUnknown;
	int	aHornVeinShield;
	int aEffectValueForView[MAX_AVATAR_EFFECT_SORT_NUM];
	char aPartyName[13];
	char aBuff3[3];
	int aDuelState[3];
	int aPShopState;
	char aPShopName[MAX_PSHOP_NAME_LENGTH];
	int aFashionNumber;
	int aGuildBuff;
	int aBuffSort;
	int aAutoHuntState;
	int mFishingState;
	int mFishingStep;
	float mFishingLocation[3];
	int aRankPoint;
	int aArrow;
	int aAnimalAbsorbState;
	int mPartState;
	int mPartAttack;
	int mPartAttackSort;
	float mPartBulletLocation[3];
	float mPartFrame;
	int mSpecialSkillState;
	int aSecretSkillState;
	int aSecretSkillCooldown;
	int aCostumeHide;
}
OBJECT_FOR_AVATAR;
// OBJECT_FOR_AVATAR struct size must be equal to SIZE_OF_OBJECT_FOR_AVATAR on struct, 
// otherwise, client will crash on avatar action. Put int aFree[x]; to add size
//-------------------------------------------------------------------------------------------------

typedef struct
{
	BYTE AuthType;
	BYTE FindFlag;
	BYTE MoveFlag;
	BYTE MoveZoneFlag;
	BYTE CallFlag;
	BYTE HideFlag;
	BYTE ShowFlag;
	BYTE KickFlag;
	BYTE BlockFlag;
	BYTE MonCallFlag;
	BYTE EquipFlag;
	BYTE UnequipFlag;
	BYTE YchatFlag;
	BYTE NchatFlag;
	BYTE NoticeFlag;
	BYTE ItemFlag;
	BYTE MoneyFlag;
	BYTE ExpFlag;
	BYTE DieFlag;
	BYTE GodFlag;
	BYTE ChatFlag;
	BYTE TradeFlag;
	BYTE ShopFlag;
	BYTE PShopFlag;
	BYTE GItemFlag;
	BYTE DItemFlag;
	BYTE AttackFlag;
	BYTE UZonemoveFlag;
	BYTE tLoginRewardState;
	BYTE tLoginRewardDay;
}
AUTH_INFO;

#pragma pack (pop)

typedef struct
{
	int mIndex;
	ACTION_INFO mAction;
	int mLifeValue;
}
OBJECT_FOR_MONSTER;

typedef struct
{
	int iIndex;
	int iQuantity;
	int iValue;
	int iItemRecognitionNumber;
	float iLocation[3];
	char iMaster[13];
	char iPartyName[13];
	int iPartyState;
	DWORD iCreateTime;
	DWORD iPresentTime;
	int iCreateState;
	int iSocket[MAX_SOCKETSYSTEM_ARRAY];
}
OBJECT_FOR_ITEM;

typedef struct
{
	int mCase;
	int mServerIndex1;
	DWORD mUniqueNumber1;
	int mServerIndex2;
	DWORD mUniqueNumber2;
	float mSenderLocation[3];
	int mAttackActionValue1;
	int mAttackActionValue2;
	int mAttackActionValue3;
	int mAttackActionValue4;
	int mAttackResultValue;
	int mAttackCriticalExist;
	int mAttackElementDamage;
	int mAttackViewDamageValue;
	int mAttackRealDamageValue;
	int mPitifulStrikeValue;
	int mNewAttackValue;
	int mNewAttackValue1;
	int mSpiritDamage;
}
ATTACK_FOR_PROTOCOL;

// Inter-Server Communication Packets

// CENTER SEND TO OTHER
// CENTER -> ZONE
#define P_ZONE_FOR_CENTER_RECV 11
#define S_ZONE_FOR_CENTER_RECV 1

#define P_TOTAL_ZONE_CONNECTION_INFO 12
#define S_TOTAL_ZONE_CONNECTION_INFO 1 + sizeof(ZONE_CONNECTION_INFO)

#define P_WORLD_INFO 13
#define S_WORLD_INFO 1 + sizeof(WORLD_INFO) + sizeof(TRIBE_INFO)

#define P_ZONE_CONNECTION_INFO 14
#define S_ZONE_CONNECTION_INFO 25

#define P_BROADCAST_INFO 15
#define S_BROADCAST_INFO 5 + MAX_BROADCAST_INFO_SIZE

#define P_NOTICE 17
#define S_NOTICE 5 + MAX_CHAT_CONTENT_LENGTH

#define P_SET_EVENT 18
#define S_SET_EVENT 9

#define P_TOTAL_RANK_INFO_RECV 28
#define S_TOTAL_RANK_INFO_RECV 0

#define P_UPDATE_CASH_ITEM_INFO_FOR_ZONE 31
#define S_UPDATE_CASH_ITEM_INFO_FOR_ZONE 5

// CENTER -> LOGIN
#define P_LOGIN_FOR_CENTER_RECV 11
#define S_LOGIN_FOR_CENTER_RECV 1

#define P_GET_ZONE_SERVER_INFO_1_RESULT 12
#define S_GET_ZONE_SERVER_INFO_1_RESULT 25


// CENTER RECV FROM OTHER
// LOGIN -> CENTER
#define P_LOGIN_FOR_CENTER_SEND 11
#define S_LOGIN_FOR_CENTER_SEND 1

#define P_LOGIN_OK_FOR_CENTER_SEND 12
#define S_LOGIN_OK_FOR_CENTER_SEND 1

#define P_GET_ZONE_SERVER_INFO_1 13
#define S_GET_ZONE_SERVER_INFO_1 5

// ZONE -> CENTER
#define P_ZONE_FOR_CENTER_SEND 31
#define S_ZONE_FOR_CENTER_SEND 9

#define P_ZONE_OK_FOR_CENTER_SEND 32
#define S_ZONE_OK_FOR_CENTER_SEND 1

#define P_DEMAND_BROADCAST_INFO 33
#define S_DEMAND_BROADCAST_INFO 5 + MAX_BROADCAST_INFO_SIZE

#define P_SERCH_AVATAR_SEND 34
#define S_SERCH_AVATAR_SEND 17

#define P_CHECK_EVENT_SEND 35
#define S_CHECK_EVENT_SEND 17

#define P_GET_TOTAL_RANK_INFO_SEND 36
#define S_GET_TOTAL_RANK_INFO_SEND 1

#define P_ZONE_CONNECTION_INFO_SEND 38
#define S_ZONE_CONNECTION_INFO_SEND 5

#define P_UPDATE_CASH_ITEM_INFO_FOR_CENTER 39
#define S_UPDATE_CASH_ITEM_INFO_FOR_CENTER 5







// EXTRA SEND TO OTHER
// EXTRA -> ZONE
#define P_ZONE_FOR_EXTRA_RECV 11
#define S_ZONE_FOR_EXTRA_RECV 5 + 8960

#define P_GUILD_WORK_FOR_EXTRA_RECV 12
#define S_GUILD_WORK_FOR_EXTRA_RECV 5 + sizeof(GUILD_INFO)

#define P_GET_CASH_SIZE_FOR_EXTRA_RECV 13
#define S_GET_CASH_SIZE_FOR_EXTRA_RECV 5

#define P_BUY_CASH_ITEM_FOR_EXTRA_RECV 14
#define S_BUY_CASH_ITEM_FOR_EXTRA_RECV 13

#define P_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV 15
#define S_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_RECV 5

#define P_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV 16
#define S_GET_CASH_ITEM_INFO_FOR_EXTRA_RECV 9 + 8960

#define P_USE_PACKAGE_ITEM_FOR_EXTRA_RECV 17
#define S_USE_PACKAGE_ITEM_FOR_EXTRA_RECV 5

// EXTRA RECV FROM OTHER
// ZONE -> EXTRA
#define P_ZONE_FOR_EXTRA_SEND 31
#define S_ZONE_FOR_EXTRA_SEND 5

#define P_ZONE_OK_FOR_EXTRA_SEND 32
#define S_ZONE_OK_FOR_EXTRA_SEND 1

#define P_GUILD_WORK_FOR_EXTRA_SEND 33
#define S_GUILD_WORK_FOR_EXTRA_SEND 5 + MAX_GUILD_WORK_SIZE

#define P_GET_CASH_SIZE_FOR_EXTRA_SEND 34
#define S_GET_CASH_SIZE_FOR_EXTRA_SEND 1 + MAX_USER_ID_LENGTH

#define P_BUY_CASH_ITEM_FOR_EXTRA_SEND 35
#define S_BUY_CASH_ITEM_FOR_EXTRA_SEND 21 + MAX_USER_ID_LENGTH + MAX_AVATAR_NAME_LENGTH + 4 + 4

#define P_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_SEND 36
#define S_UPDATE_CASH_ITEM_INFO_FOR_EXTRA_SEND 1

#define P_GET_CASH_ITEM_INFO_FOR_EXTRA_SEND 37
#define S_GET_CASH_ITEM_INFO_FOR_EXTRA_SEND 5

#define P_USE_PACKAGE_ITEM_FOR_EXTRA_SEND 38
#define S_USE_PACKAGE_ITEM_FOR_EXTRA_SEND 9 + MAX_USER_ID_LENGTH + MAX_AVATAR_NAME_LENGTH















// RELAY SEND TO OTHER
// RELAY -> ZONE
#define P_ZONE_FOR_RELAY_RECV 11
#define S_ZONE_FOR_RELAY_RECV 1

#define P_BROADCAST_DATA 12
#define S_BROADCAST_DATA 5 + MAX_BROADCAST_DATA_SIZE


// RELAY RECV FROM OTHER
// ZONE -> RELAY
#define P_ZONE_FOR_RELAY_SEND 31
#define S_ZONE_FOR_RELAY_SEND 5

#define P_ZONE_OK_FOR_RELAY_SEND 32
#define S_ZONE_OK_FOR_RELAY_SEND 1

#define P_DEMAND_BROADCAST_DATA 33
#define S_DEMAND_BROADCAST_DATA 5 + MAX_BROADCAST_DATA_SIZE












// PLAYUSER SEND TO OTHER
// PLAYUSER -> LOGIN
#define P_LOGIN_FOR_PLAYUSER_RECV 11
#define S_LOGIN_FOR_PLAYUSER_RECV 1

#define P_REGISTER_USER_FOR_LOGIN_RECV 12
#define S_REGISTER_USER_FOR_LOGIN_RECV 9

#define P_UNREGISTER_USER_FOR_LOGIN_RECV 13
#define S_UNREGISTER_USER_FOR_LOGIN_RECV 1

#define P_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV 14
#define S_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV 5

#define P_BLOCK_USER_FOR_LOGIN_RECV 15
#define S_BLOCK_USER_FOR_LOGIN_RECV 5

// PLAYUSER -> ZONE
#define P_ZONE_FOR_PLAYUSER_RECV 11
#define S_ZONE_FOR_PLAYUSER_RECV 1

#define P_REGISTER_USER_FOR_ZONE_0_RECV 12
#define S_REGISTER_USER_FOR_ZONE_0_RECV 9

#define P_REGISTER_USER_FOR_ZONE_1_RECV 13
#define S_REGISTER_USER_FOR_ZONE_1_RECV 38 + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8) + sizeof(AUTH_INFO)

#define P_REGISTER_USER_FOR_ZONE_2_RECV 14
#define S_REGISTER_USER_FOR_ZONE_2_RECV 5

#define P_REGISTER_USER_FOR_ZONE_3_RECV 15
#define S_REGISTER_USER_FOR_ZONE_3_RECV 5

#define P_UNREGISTER_USER_FOR_ZONE_RECV 16
#define S_UNREGISTER_USER_FOR_ZONE_RECV 1

#define P_FIND_AVATAR_FOR_ZONE_RECV 17
#define S_FIND_AVATAR_FOR_ZONE_RECV 9

#define P_TRIBE_BANK_INFO_SAVE_RECV 18
#define S_TRIBE_BANK_INFO_SAVE_RECV 1

#define P_TRIBE_BANK_INFO_VIEW_RECV 19
#define S_TRIBE_BANK_INFO_VIEW_RECV 5 + MAX_TRIBE_BANK_SLOT_NUM * 4

#define P_TRIBE_BANK_INFO_LOAD_RECV 20
#define S_TRIBE_BANK_INFO_LOAD_RECV 9

#define P_BLOCK_USER_FOR_ZONE_RECV 22
#define S_BLOCK_USER_FOR_ZONE_RECV 5

#define P_CHECK_KILL_OTHER_TRIBE_RECV 24
#define S_CHECK_KILL_OTHER_TRIBE_RECV 5

#define P_REGISTER_PROXY_SHOP_INFO_RECV 30
#define S_REGISTER_PROXY_SHOP_INFO_RECV 5

#define P_DEMAND_PROXY_SHOP_INFO_RECV 31
#define S_DEMAND_PROXY_SHOP_INFO_RECV 1 + 4 + sizeof(PROXYSHOP_INFO)

#define P_ADD_USER_CASH_RECV 32
#define S_ADD_USER_CASH_RECV 5

#define P_DEMAND_HERO_RANK_INFO_RECV 33
#define S_DEMAND_HERO_RANK_INFO_RECV 1 + 4 + sizeof(HERO_RANKING_INFO) + 160

#define P_CHANGE_HERO_RANK_INFO_RECV 34
#define S_CHANGE_HERO_RANK_INFO_RECV 1 + 4

// PLAYUSER RECV FROM OTHER
// LOGIN -> PLAYUSER
#define P_LOGIN_FOR_PLAYUSER_SEND 11
#define S_LOGIN_FOR_PLAYUSER_SEND 1

#define P_LOGIN_OK_FOR_PLAYUSER_SEND 12
#define S_LOGIN_OK_FOR_PLAYUSER_SEND 1

#define P_REGISTER_USER_FOR_LOGIN_1_SEND 13
#define S_REGISTER_USER_FOR_LOGIN_1_SEND 1 + 16 + MAX_USER_ID_LENGTH + 4 + sizeof(AUTH_INFO) + HW_PROFILE_GUIDLEN

#define P_REGISTER_USER_FOR_LOGIN_2_SEND 14
#define S_REGISTER_USER_FOR_LOGIN_2_SEND 5 + MAX_USER_ID_LENGTH

#define P_REGISTER_USER_FOR_LOGIN_3_SEND 15
#define S_REGISTER_USER_FOR_LOGIN_3_SEND 5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO)

#define P_UNREGISTER_USER_FOR_LOGIN_SEND 16
#define S_UNREGISTER_USER_FOR_LOGIN_SEND 5 + MAX_USER_ID_LENGTH

#define P_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND 17
#define S_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND 1

#define P_BLOCK_USER_FOR_LOGIN_1_SEND 18
#define S_BLOCK_USER_FOR_LOGIN_1_SEND 1 + MAX_USER_ID_LENGTH

// ZONE -> PLAYUSER
#define P_ZONE_FOR_PLAYUSER_SEND 31
#define S_ZONE_FOR_PLAYUSER_SEND 5

#define P_ZONE_OK_FOR_PLAYUSER_SEND 32
#define S_ZONE_OK_FOR_PLAYUSER_SEND 1

#define P_REGISTER_USER_FOR_ZONE_0_SEND 33
#define S_REGISTER_USER_FOR_ZONE_0_SEND 1 + MAX_USER_ID_LENGTH

#define P_REGISTER_USER_FOR_ZONE_1_SEND 34
#define S_REGISTER_USER_FOR_ZONE_1_SEND 29 + MAX_USER_ID_LENGTH + MAX_AVATAR_NAME_LENGTH

#define P_REGISTER_USER_FOR_ZONE_2_SEND 35
#define S_REGISTER_USER_FOR_ZONE_2_SEND 5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8) + sizeof(AUTH_INFO)

#define P_REGISTER_USER_FOR_ZONE_3_SEND 36
#define S_REGISTER_USER_FOR_ZONE_3_SEND 5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8) + sizeof(AUTH_INFO)

#define P_UNREGISTER_USER_FOR_ZONE_SEND 37
#define S_UNREGISTER_USER_FOR_ZONE_SEND 5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO) + sizeof(AUTH_INFO)

#define P_FIND_AVATAR_FOR_ZONE_SEND 38
#define S_FIND_AVATAR_FOR_ZONE_SEND 1 + MAX_AVATAR_NAME_LENGTH

#define P_TRIBE_BANK_INFO_SAVE_SEND 39
#define S_TRIBE_BANK_INFO_SAVE_SEND 17

#define P_TRIBE_BANK_INFO_VIEW_SEND 40
#define S_TRIBE_BANK_INFO_VIEW_SEND 5

#define P_TRIBE_BANK_INFO_LOAD_SEND 41
#define S_TRIBE_BANK_INFO_LOAD_SEND 13

#define P_BLOCK_USER_FOR_ZONE_1_SEND 43
#define S_BLOCK_USER_FOR_ZONE_1_SEND 5 + MAX_USER_ID_LENGTH

#define P_CHECK_KILL_OTHER_TRIBE_SEND 46
#define S_CHECK_KILL_OTHER_TRIBE_SEND 1 + MAX_AVATAR_NAME_LENGTH + MAX_AVATAR_NAME_LENGTH

#define P_REGISTER_PROXY_SHOP_INFO_SEND 65
#define S_REGISTER_PROXY_SHOP_INFO_SEND 1 + MAX_AVATAR_NAME_LENGTH + MAX_USER_ID_LENGTH + 4 + sizeof(PROXYSHOP_INFO)

#define P_DEMAND_PROXY_SHOP_INFO_SEND 66
#define S_DEMAND_PROXY_SHOP_INFO_SEND 1 + MAX_AVATAR_NAME_LENGTH + MAX_USER_ID_LENGTH

#define P_ADD_USER_CASH_SEND 67
#define S_ADD_USER_CASH_SEND 1 + MAX_USER_ID_LENGTH + 4

#define P_DEMAND_HERO_RANK_INFO_SEND 68
#define S_DEMAND_HERO_RANK_INFO_SEND 1 + 4

#define P_CHANGE_HERO_RANK_INFO_SEND 69
#define S_CHANGE_HERO_RANK_INFO_SEND 1 + 4 + MAX_AVATAR_NAME_LENGTH + 4 + 4









// LOGIN SEND TO OTHER
// LOGIN -> CLIENT
#define P_LOGIN_RECV 11
#define S_LOGIN_RECV 236

#define P_USER_AVATAR_INFO 12
#define S_USER_AVATAR_INFO 1 + sizeof(AVATAR_INFO)

#define P_CREATE_MOUSE_PASSWORD_RECV 13
#define S_CREATE_MOUSE_PASSWORD_RECV 5 + MAX_MOUSE_PASSWORD_LENGTH

#define P_CHANGE_MOUSE_PASSWORD_RECV 14
#define S_CHANGE_MOUSE_PASSWORD_RECV 5 + MAX_MOUSE_PASSWORD_LENGTH

#define P_LOGIN_MOUSE_PASSWORD_RECV 15
#define S_LOGIN_MOUSE_PASSWORD_RECV 5

#define P_LOGIN_SECRET_CARD_RECV 16
#define S_LOGIN_SECRET_CARD_RECV 5

#define P_CREATE_AVATAR_RECV 17
#define S_CREATE_AVATAR_RECV 5 + sizeof(AVATAR_INFO)

#define P_DELETE_AVATAR_RECV 18
#define S_DELETE_AVATAR_RECV 5

#define P_CHANGE_AVATAR_NAME_RECV 19
#define S_CHANGE_AVATAR_NAME_RECV 5

#define P_DEMAND_GIFT_RECV 20
#define S_DEMAND_GIFT_RECV 45

#define P_WANT_GIFT_RECV 21
#define S_WANT_GIFT_RECV 5

#define P_DEMAND_ZONE_SERVER_INFO_1_RESULT 22
#define S_DEMAND_ZONE_SERVER_INFO_1_RESULT 29

#define P_ACCOUNT_CREATE_RECV	30
#define S_ACCOUNT_CREATE_RECV	5

// LOGIN RECV FROM OTHER
// CLIENT -> LOGIN
#define P_LOGIN_SEND 11
#define S_LOGIN_SEND 13 + MAX_USER_ID_LENGTH + MAX_USER_PASSWORD_LENGTH + HW_PROFILE_GUIDLEN

#define P_CLIENT_OK_FOR_LOGIN_SEND 12
#define S_CLIENT_OK_FOR_LOGIN_SEND 9

#define P_CREATE_MOUSE_PASSWORD_SEND 13
#define S_CREATE_MOUSE_PASSWORD_SEND 9 + MAX_MOUSE_PASSWORD_LENGTH

#define P_CHANGE_MOUSE_PASSWORD_SEND 14
#define S_CHANGE_MOUSE_PASSWORD_SEND 9 + MAX_MOUSE_PASSWORD_LENGTH + MAX_MOUSE_PASSWORD_LENGTH

#define P_LOGIN_MOUSE_PASSWORD_SEND 15
#define S_LOGIN_MOUSE_PASSWORD_SEND 9 + MAX_MOUSE_PASSWORD_LENGTH

#define P_LOGIN_SECRET_CARD_SEND 16
#define S_LOGIN_SECRET_CARD_SEND 15

#define P_CREATE_AVATAR_SEND 17
#define S_CREATE_AVATAR_SEND 13 + sizeof(AVATAR_INFO)

#define P_DELETE_AVATAR_SEND 18
#define S_DELETE_AVATAR_SEND 21

#define P_CHANGE_AVATAR_NAME_SEND 19
#define S_CHANGE_AVATAR_NAME_SEND 21 + MAX_AVATAR_NAME_LENGTH

#define P_WANT_GIFT_SEND 21
#define S_WANT_GIFT_SEND 17

#define P_DEMAND_ZONE_SERVER_INFO_1 22
#define S_DEMAND_ZONE_SERVER_INFO_1 13

#define P_FAIL_MOVE_ZONE_1_SEND 23
#define S_FAIL_MOVE_ZONE_1_SEND 9

#define P_DEMAND_GIFT_SEND 25
#define S_DEMAND_GIFT_SEND 9

#define P_DEMAND_LOGIN_WEBMALL_SEND 26
#define S_DEMAND_LOGIN_WEBMALL_SEND 9

#define P_BUY_LOGIN_WEBMALL_SEND 27
#define S_BUY_LOGIN_WEBMALL_SEND 14

#define P_CREATE_ACCOUNT_SEND	30
#define S_CREATE_ACCOUNT_SEND	9 + MAX_USER_ID_LENGTH + MAX_USER_PASSWORD_LENGTH







// ZONE SEND TO OTHER
// ZONE -> CLIENT
#define P_TEMP_REGISTER_RECV 11
#define S_TEMP_REGISTER_RECV 5

#define P_REGISTER_AVATAR_RECV 12
#define S_REGISTER_AVATAR_RECV 1 + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8)

#define P_BROADCAST_WORLD_INFO 13
#define S_BROADCAST_WORLD_INFO 1 + sizeof(WORLD_INFO) + sizeof(TRIBE_INFO)

#define P_AUTO_CHECK_ASK_SEND 14
#define S_AUTO_CHECK_ASK_SEND 5

#define P_AVATAR_ACTION_RECV 15
#define S_AVATAR_ACTION_RECV 13 + sizeof(OBJECT_FOR_AVATAR)

#define P_AVATAR_EFFECT_VALUE_INFO 16
#define S_AVATAR_EFFECT_VALUE_INFO 9 + MAX_AVATAR_EFFECT_SORT_NUM * 8 + MAX_AVATAR_EFFECT_SORT_NUM * 4

#define P_AVATAR_CHANGE_INFO_1 17
#define S_AVATAR_CHANGE_INFO_1 25

#define P_MONSTER_ACTION_RECV 18
#define S_MONSTER_ACTION_RECV 13 + sizeof(OBJECT_FOR_MONSTER)

#define P_ITEM_ACTION_RECV 19
#define S_ITEM_ACTION_RECV 13 + sizeof(OBJECT_FOR_ITEM)

#define P_GENERAL_NOTICE_RECV 20
#define S_GENERAL_NOTICE_RECV 1 + MAX_CHAT_CONTENT_LENGTH

#define P_PROCESS_ATTACK_RECV 21
#define S_PROCESS_ATTACK_RECV 1 + sizeof(ATTACK_FOR_PROTOCOL)

#define P_AVATAR_CHANGE_INFO_2 22
#define S_AVATAR_CHANGE_INFO_2 9

#define P_PROCESS_DATA_RECV 23
#define S_PROCESS_DATA_RECV 9 + MAX_BROADCAST_DATA_SIZE

#define P_DEMAND_ZONE_SERVER_INFO_2_RESULT 24
#define S_DEMAND_ZONE_SERVER_INFO_2_RESULT 25

#define P_USE_HOTKEY_ITEM_RECV 25
#define S_USE_HOTKEY_ITEM_RECV 13

#define P_USE_INVENTORY_ITEM_RECV 26
#define S_USE_INVENTORY_ITEM_RECV 21

#define P_IMPROVE_ITEM_RECV 27
#define S_IMPROVE_ITEM_RECV 13

#define P_ADD_ITEM_RECV 28
#define S_ADD_ITEM_RECV 9

#define P_EXCHANGE_ITEM_RECV 29
#define S_EXCHANGE_ITEM_RECV 33

#define P_HIGH_ITEM_RECV 30
#define S_HIGH_ITEM_RECV 33

#define P_LOW_ITEM_RECV 31
#define S_LOW_ITEM_RECV 33

#define P_MAKE_ITEM_RECV 32
#define S_MAKE_ITEM_RECV 29

#define P_MAKE_SKILL_RECV 33
#define S_MAKE_SKILL_RECV 29

#define P_START_PSHOP_RECV 34
#define S_START_PSHOP_RECV 5 + sizeof(PSHOP_INFO)

#define P_END_PSHOP_RECV 35
#define S_END_PSHOP_RECV 5

#define P_DEMAND_PSHOP_RECV 36
#define S_DEMAND_PSHOP_RECV 5 + sizeof(PSHOP_INFO)

#define P_PSHOP_ITEM_INFO_RECV 37
#define S_PSHOP_ITEM_INFO_RECV 78

#define P_BUY_PSHOP_RECV 38
#define S_BUY_PSHOP_RECV 61

#define P_PROCESS_QUEST_RECV 39
#define S_PROCESS_QUEST_RECV 21

#define P_CHANGE_TO_TRIBE4_RECV 40
#define S_CHANGE_TO_TRIBE4_RECV 5

#define P_GENERAL_CHAT_RECV 41
#define S_GENERAL_CHAT_RECV 1 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_SECRET_CHAT_RECV 42
#define S_SECRET_CHAT_RECV 13 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_GENERAL_SHOUT_RECV 43
#define S_GENERAL_SHOUT_RECV 75

#define P_GET_CASH_SIZE_RECV 44
#define S_GET_CASH_SIZE_RECV 9

#define P_BUY_CASH_ITEM_RECV 45
#define S_BUY_CASH_ITEM_RECV 41

#define P_DUEL_ASK_RECV 46
#define S_DUEL_ASK_RECV 5 + MAX_AVATAR_NAME_LENGTH

#define P_DUEL_CANCEL_RECV 47
#define S_DUEL_CANCEL_RECV 1

#define P_DUEL_ANSWER_RECV 48
#define S_DUEL_ANSWER_RECV 5

#define P_DUEL_START_RECV 49
#define S_DUEL_START_RECV 21

#define P_DUEL_TIME_INFO 50
#define S_DUEL_TIME_INFO 5

#define P_DUEL_END_RECV 51
#define S_DUEL_END_RECV 5

#define P_TRADE_ASK_RECV 52
#define S_TRADE_ASK_RECV 5 + MAX_AVATAR_NAME_LENGTH

#define P_TRADE_CANCEL_RECV 53
#define S_TRADE_CANCEL_RECV 1

#define P_TRADE_ANSWER_RECV 54
#define S_TRADE_ANSWER_RECV 5

#define P_TRADE_START_RECV 55
#define S_TRADE_START_RECV 1 + 4 + (MAX_TRADE_SLOT_NUM * 16) + ((8 * 4) * MAX_SOCKETSYSTEM_ARRAY) + 4

#define P_TRADE_STATE_RECV 56
#define S_TRADE_STATE_RECV 1 + 4 + (MAX_TRADE_SLOT_NUM * 16) + ((8 * 4) * MAX_SOCKETSYSTEM_ARRAY) + 4

#define P_TRADE_MENU_RECV 57
#define S_TRADE_MENU_RECV 5

#define P_TRADE_END_RECV 58
#define S_TRADE_END_RECV 5

#define P_FRIEND_ASK_RECV 59
#define S_FRIEND_ASK_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_FRIEND_CANCEL_RECV 60
#define S_FRIEND_CANCEL_RECV 1

#define P_FRIEND_ANSWER_RECV 61
#define S_FRIEND_ANSWER_RECV 5

#define P_FRIEND_MAKE_RECV 62
#define S_FRIEND_MAKE_RECV 5 + MAX_AVATAR_NAME_LENGTH

#define P_FRIEND_FIND_RECV 63
#define S_FRIEND_FIND_RECV 9

#define P_FRIEND_DELETE_RECV 64
#define S_FRIEND_DELETE_RECV 5

#define P_TEACHER_ASK_RECV 65
#define S_TEACHER_ASK_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_TEACHER_CANCEL_RECV 66
#define S_TEACHER_CANCEL_RECV 1

#define P_TEACHER_ANSWER_RECV 67
#define S_TEACHER_ANSWER_RECV 5

#define P_TEACHER_START_RECV 68
#define S_TEACHER_START_RECV 5 + MAX_AVATAR_NAME_LENGTH

#define P_TEACHER_END_RECV 69
#define S_TEACHER_END_RECV 1

#define P_TEACHER_STATE_RECV 70
#define S_TEACHER_STATE_RECV 5

#define P_PARTY_ASK_RECV 71
#define S_PARTY_ASK_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_PARTY_CANCEL_RECV 72
#define S_PARTY_CANCEL_RECV 1

#define P_PARTY_ANSWER_RECV 73
#define S_PARTY_ANSWER_RECV 5

#define P_PARTY_MAKE_RECV 74
#define S_PARTY_MAKE_RECV 1

#define P_PARTY_JOIN_RECV 75
#define S_PARTY_JOIN_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_PARTY_CHAT_RECV 76
#define S_PARTY_CHAT_RECV 1 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_PARTY_LEAVE_RECV 77
#define S_PARTY_LEAVE_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_PARTY_EXILE_RECV 78
#define S_PARTY_EXILE_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_PARTY_BREAK_RECV 79
#define S_PARTY_BREAK_RECV 14

#define P_GUILD_ASK_RECV 80
#define S_GUILD_ASK_RECV 1 + MAX_AVATAR_NAME_LENGTH

#define P_GUILD_CANCEL_RECV 81
#define S_GUILD_CANCEL_RECV 1

#define P_GUILD_ANSWER_RECV 82
#define S_GUILD_ANSWER_RECV 5

#define P_GUILD_WORK_RECV 83
#define S_GUILD_WORK_RECV 9 + sizeof(GUILD_INFO)

#define P_GUILD_NOTICE_RECV 84
#define S_GUILD_NOTICE_RECV 1 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_GUILD_CHAT_RECV 85
#define S_GUILD_CHAT_RECV 1 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_GUILD_FIND_RECV 86
#define S_GUILD_FIND_RECV 5

#define P_GUILD_LOGIN_INFO 87
#define S_GUILD_LOGIN_INFO 1 + MAX_AVATAR_NAME_LENGTH

#define P_TRIBE_WORK_RECV 88
#define S_TRIBE_WORK_RECV 9 + MAX_TRIBE_WORK_SIZE

#define P_TRIBE_NOTICE_RECV 89
#define S_TRIBE_NOTICE_RECV 5 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_TRIBE_CHAT_RECV 90
#define S_TRIBE_CHAT_RECV 1 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_TRIBE_BANK_RECV 91
#define S_TRIBE_BANK_RECV 13 + MAX_TRIBE_BANK_SLOT_NUM * 4

#define P_TRIBE_VOTE_RECV 92
#define S_TRIBE_VOTE_RECV 13

#define P_TRIBE_ALLIANCE_INFO 93
#define S_TRIBE_ALLIANCE_INFO 9

#define P_BROADCAST_INFO_RECV 94
#define S_BROADCAST_INFO_RECV 5 + MAX_BROADCAST_INFO_SIZE

#define P_049_TYPE_BATTLE_INFO 95
#define S_049_TYPE_BATTLE_INFO 21

#define P_051_TYPE_BATTLE_INFO 96
#define S_051_TYPE_BATTLE_INFO 17

#define P_GM_COMMAND_INFO 97
#define S_GM_COMMAND_INFO 5 + MAX_TRIBE_WORK_SIZE

#define P_194_BATTLE_INFO 100
#define S_194_BATTLE_INFO 17

#define P_194_BATTLE_COUNTDOWN 101
#define S_194_BATTLE_COUNTDOWN 5

#define P_ANIMAL_STATE_RECV 102
#define S_ANIMAL_STATE_RECV 9

#define P_267_TYPE_BATTLE_INFO 103
#define S_267_TYPE_BATTLE_INFO 21

#define P_053_TYPE_BATTLE_INFO 104
#define S_053_TYPE_BATTLE_INFO 5

#define P_GEAR_BREAK_RECV 106
#define S_GEAR_BREAK_RECV 33

#define P_COSTUME_STATE_RECV 108
#define S_COSTUME_STATE_RECV 29

#define P_GET_CASH_ITEM_INFO_RECV 109
#define S_GET_CASH_ITEM_INFO_RECV 8969

#define P_WARLORD_V2_RECV 112
#define S_WARLORD_V2_RECV 33

#define P_DICE_GAME_RESULT_RECV	115
#define S_DICE_GAME_RESULT_RECV	sizeof(C_DICE_GAME_RESULT_RECV)

#define P_SOCKET_ITEM_RECV 117
#define S_SOCKET_ITEM_RECV 29

#define P_VOD_BATTLE_INFO 118
#define S_VOD_BATTLE_INFO 17

#define P_BEGINNER_REWARD_RECV 119
#define S_BEGINNER_REWARD_RECV 61

#define P_PC_CAFE_PETTOBAG_RECV 122
#define S_PC_CAFE_PETTOBAG_RECV 25

#define P_AUTOHUNT_RECV 123
#define S_AUTOHUNT_RECV 13

#define P_REFINE_ITEM_RECV 124
#define S_REFINE_ITEM_RECV 13

#define P_ZONE_88_INFO_RECV	125
#define S_ZONE_88_INFO_RECV	9

#define P_ZONE_88_INFO2_RECV	126
#define S_ZONE_88_INFO2_RECV	22

#define P_FISHING_START_SEND	127
#define S_FISHING_START_SEND	21

#define P_FISHING_STATE_RECV	128
#define S_FISHING_STATE_RECV	21

#define P_FISHING_SUCCESS_RECV	129
#define S_FISHING_SUCCESS_RECV	21

#define P_FACTION_TRAP_RECV	130
#define S_FACTION_TRAP_RECV	61

#define P_PROXY_SHOP	134
#define S_PROXY_SHOP	65

#define P_DEMAND_PROXY_INFO	135
#define S_DEMAND_PROXY_INFO	1033

#define P_BUY_PROXY_SHOP_ITEM	136
#define S_BUY_PROXY_SHOP_ITEM	1085

#define P_CLAIM_MONEY_PROXY_SHOP	137
#define S_CLAIM_MONEY_PROXY_SHOP	13

#define P_REFRESH_BAG_ITEM 138
#define S_REFRESH_BAG_ITEM 21

#define P_FACTION_NOTICE_RECV 139
#define S_FACTION_NOTICE_RECV 5 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_BUY_CAPSULE_SHOP_RECV	141
#define S_BUY_CAPSULE_SHOP_RECV	65

#define P_RETURN_TO_TOWN_RECV	143
#define S_RETURN_TO_TOWN_RECV	1

#define P_GET_CURRENT_HERO_RANKING_RECV	148
#define S_GET_CURRENT_HERO_RANKING_RECV	685

#define P_CLAIM_HERO_RANK_REWARD_RECV	149
#define S_CLAIM_HERO_RANK_REWARD_RECV	57

#define P_GET_OLD_HERO_RANKING_RECV	150
#define S_GET_OLD_HERO_RANKING_RECV	685

#define P_TOWER_UPGRADE_RECV 151
#define S_TOWER_UPGRADE_RECV 13

#define P_TOWER_INFO_RECV 152
#define S_TOWER_INFO_RECV 97

#define P_REMAIN_TIME_RECV 157
#define S_REMAIN_TIME_RECV 5

#define P_DAILY_RECV 163
#define S_DAILY_RECV 45

#define P_CLOAK_UPGRADE_RECV 164
#define S_CLOAK_UPGRADE_RECV 29

#define P_BOOZE_DRINK_RECV 165
#define S_BOOZE_DRINK_RECV 9

#define P_ADD_AMULET_ABILITY	169
#define S_ADD_AMULET_ABILITY	21

#define P_UPGRADE_TO_LEGENDARY_RECV	171
#define S_UPGRADE_TO_LEGENDARY_RECV	41

#define P_ULTIMATE_ENCHANT_RECV 172
#define S_ULTIMATE_ENCHANT_RECV 17

#define P_UNSEAL_LEGENDARY_RECV	173
#define S_UNSEAL_LEGENDARY_RECV	33

#define P_CLAIM_LOGIN_REWARD_RECV	174
#define S_CLAIM_LOGIN_REWARD_RECV	29

#define P_COSTUME_HIDE_RECV 177
#define S_COSTUME_HIDE_RECV 13

#define P_DEMAND_BLOODSTAINED_SHOP_INFO_RECV 178
#define S_DEMAND_BLOODSTAINED_SHOP_INFO_RECV 605

#define P_BUY_BLOODSTAINED_SHOP_RECV 179
#define S_BUY_BLOODSTAINED_SHOP_RECV 41

#define P_ENGRAVE_WEAPON_RECV 180
#define S_ENGRAVE_WEAPON_RECV 21

#define P_PARTY_INFO_RECV	181
#define S_PARTY_INFO_RECV	66

#define P_SEND_ITEM_NEW 185
#define S_SEND_ITEM_NEW 33

// ZONE RECV FROM OTHER
// CLIENT -> ZONE
#define P_TEMP_REGISTER_SEND 11
#define S_TEMP_REGISTER_SEND 13 + MAX_USER_ID_LENGTH

#define P_REGISTER_AVATAR_SEND 12
#define S_REGISTER_AVATAR_SEND 9 + MAX_USER_ID_LENGTH + MAX_AVATAR_NAME_LENGTH + sizeof(ACTION_INFO)

#define P_CLIENT_OK_FOR_ZONE_SEND 13
#define S_CLIENT_OK_FOR_ZONE_SEND 17

#define P_AUTO_CHECK_ASK_RECV 14
#define S_AUTO_CHECK_ASK_RECV 13

#define P_AVATAR_ACTION_SEND 15
#define S_AVATAR_ACTION_SEND 9 + sizeof(ACTION_INFO)

#define P_UPDATE_AVATAR_ACTION 16
#define S_UPDATE_AVATAR_ACTION 9 + sizeof(ACTION_INFO)

#define P_GENERAL_NOTICE_SEND 17
#define S_GENERAL_NOTICE_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_PROCESS_ATTACK_SEND 18
#define S_PROCESS_ATTACK_SEND 9 + sizeof(ATTACK_FOR_PROTOCOL)

#define P_PROCESS_DATA_SEND 19
#define S_PROCESS_DATA_SEND 13 + MAX_BROADCAST_DATA_SIZE

#define P_DEMAND_ZONE_SERVER_INFO_2 20
#define S_DEMAND_ZONE_SERVER_INFO_2 17

#define P_FAIL_MOVE_ZONE_2_SEND 21
#define S_FAIL_MOVE_ZONE_2_SEND 9

#define P_USE_HOTKEY_ITEM_SEND 22
#define S_USE_HOTKEY_ITEM_SEND 17

#define P_USE_INVENTORY_ITEM_SEND 23
#define S_USE_INVENTORY_ITEM_SEND 21

#define P_IMPROVE_ITEM_SEND 24
#define S_IMPROVE_ITEM_SEND 29//25

#define P_ADD_ITEM_SEND 25
#define S_ADD_ITEM_SEND 25

#define P_EXCHANGE_ITEM_SEND 26
#define S_EXCHANGE_ITEM_SEND 29 // 17

#define P_HIGH_ITEM_SEND 27
#define S_HIGH_ITEM_SEND 25

#define P_LOW_ITEM_SEND 28
#define S_LOW_ITEM_SEND 25

#define P_MAKE_ITEM_SEND 29
#define S_MAKE_ITEM_SEND 45

#define P_MAKE_SKILL_SEND 30
#define S_MAKE_SKILL_SEND 45

#define P_START_PSHOP_SEND 31
#define S_START_PSHOP_SEND 13 + sizeof(PSHOP_INFO)

#define P_END_PSHOP_SEND 32
#define S_END_PSHOP_SEND 13

#define P_DEMAND_PSHOP_SEND 33
#define S_DEMAND_PSHOP_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_PSHOP_ITEM_INFO_SEND 34
#define S_PSHOP_ITEM_INFO_SEND 17

#define P_BUY_PSHOP_SEND 35
#define S_BUY_PSHOP_SEND 41 + MAX_AVATAR_NAME_LENGTH

#define P_PROCESS_QUEST_SEND 36
#define S_PROCESS_QUEST_SEND 29

#define P_CHANGE_TO_TRIBE4_SEND 37
#define S_CHANGE_TO_TRIBE4_SEND 9

#define P_GENERAL_CHAT_SEND 38
#define S_GENERAL_CHAT_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_SECRET_CHAT_SEND 39
#define S_SECRET_CHAT_SEND 9 + MAX_AVATAR_NAME_LENGTH + MAX_CHAT_CONTENT_LENGTH

#define P_GENERAL_SHOUT_SEND 40
#define S_GENERAL_SHOUT_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_GET_CASH_SIZE_SEND 41
#define S_GET_CASH_SIZE_SEND 13

#define P_BUY_CASH_ITEM_SEND 42
#define S_BUY_CASH_ITEM_SEND 49

#define P_DUEL_ASK_SEND 43
#define S_DUEL_ASK_SEND 13 + MAX_AVATAR_NAME_LENGTH

#define P_DUEL_CANCEL_SEND 44
#define S_DUEL_CANCEL_SEND 9

#define P_DUEL_ANSWER_SEND 45
#define S_DUEL_ANSWER_SEND 13

#define P_DUEL_START_SEND 46
#define S_DUEL_START_SEND 9

#define P_TRADE_ASK_SEND 47
#define S_TRADE_ASK_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_TRADE_CANCEL_SEND 48
#define S_TRADE_CANCEL_SEND 9

#define P_TRADE_ANSWER_SEND 49
#define S_TRADE_ANSWER_SEND 13

#define P_TRADE_START_SEND 50
#define S_TRADE_START_SEND 9

#define P_TRADE_MENU_SEND 51
#define S_TRADE_MENU_SEND 9

#define P_TRADE_END_SEND 52
#define S_TRADE_END_SEND 9

#define P_FRIEND_ASK_SEND 53
#define S_FRIEND_ASK_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_FRIEND_CANCEL_SEND 54
#define S_FRIEND_CANCEL_SEND 9

#define P_FRIEND_ANSWER_SEND 55
#define S_FRIEND_ANSWER_SEND 13

#define P_FRIEND_MAKE_SEND 56
#define S_FRIEND_MAKE_SEND 13

#define P_FRIEND_FIND_SEND 57
#define S_FRIEND_FIND_SEND 13

#define P_FRIEND_DELETE_SEND 58
#define S_FRIEND_DELETE_SEND 13

#define P_TEACHER_ASK_SEND 59
#define S_TEACHER_ASK_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_TEACHER_CANCEL_SEND 60
#define S_TEACHER_CANCEL_SEND 9

#define P_TEACHER_ANSWER_SEND 61
#define S_TEACHER_ANSWER_SEND 13

#define P_TEACHER_START_SEND 62
#define S_TEACHER_START_SEND 9

#define P_TEACHER_END_SEND 63
#define S_TEACHER_END_SEND 9

#define P_TEACHER_STATE_SEND 64
#define S_TEACHER_STATE_SEND 9

#define P_PARTY_ASK_SEND 65
#define S_PARTY_ASK_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_PARTY_CANCEL_SEND 66
#define S_PARTY_CANCEL_SEND 9

#define P_PARTY_ANSWER_SEND 67
#define S_PARTY_ANSWER_SEND 13

#define P_PARTY_CHAT_SEND 68
#define S_PARTY_CHAT_SEND 70

#define P_PARTY_LEAVE_SEND 69
#define S_PARTY_LEAVE_SEND 9

#define P_PARTY_EXILE_SEND 70
#define S_PARTY_EXILE_SEND 22

#define P_PARTY_BREAK_SEND 71
#define S_PARTY_BREAK_SEND 9

#define P_GUILD_ASK_SEND 72
#define S_GUILD_ASK_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_GUILD_CANCEL_SEND 73
#define S_GUILD_CANCEL_SEND 9

#define P_GUILD_ANSWER_SEND 74
#define S_GUILD_ANSWER_SEND 13

#define P_GUILD_WORK_SEND 75
#define S_GUILD_WORK_SEND 13 + MAX_GUILD_WORK_SIZE

#define P_GUILD_NOTICE_SEND 76
#define S_GUILD_NOTICE_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_GUILD_CHAT_SEND 77
#define S_GUILD_CHAT_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_GUILD_FIND_SEND 78
#define S_GUILD_FIND_SEND 9 + MAX_AVATAR_NAME_LENGTH

#define P_TRIBE_WORK_SEND 79
#define S_TRIBE_WORK_SEND 13 + MAX_TRIBE_WORK_SIZE

#define P_TRIBE_NOTICE_SEND 80
#define S_TRIBE_NOTICE_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_TRIBE_CHAT_SEND 81
#define S_TRIBE_CHAT_SEND 9 + MAX_CHAT_CONTENT_LENGTH

#define P_TRIBE_BANK_SEND 82
#define S_TRIBE_BANK_SEND 17

#define P_TRIBE_VOTE_SEND 83
#define S_TRIBE_VOTE_SEND 17

#define P_CHANGE_AUTO_INFO 86
#define S_CHANGE_AUTO_INFO 17

#define P_ANIMAL_STATE_SEND 87
#define S_ANIMAL_STATE_SEND 17

#define P_CHECK_HACK_INFO 87
#define S_CHECK_HACK_INFO 13 + MAX_HACK_NAME_LENGTH

#define P_PET_COMBINE_SEND 88
#define S_PET_COMBINE_SEND 45

#define P_GEAR_BREAK_SEND 89
#define S_GEAR_BREAK_SEND 17

#define P_COSTUME_STATE_SEND 90
#define S_COSTUME_STATE_SEND 17

#define P_GET_CASH_ITEM_INFO_SEND 91
#define S_GET_CASH_ITEM_INFO_SEND 9

#define P_NPC_FUNCTION_SEND 92
#define S_NPC_FUNCTION_SEND 13

#define P_WARLORD_V2_SEND 93
#define S_WARLORD_V2_SEND 25

#define P_AUTOBUFF_REGISTER_SEND 94
#define S_AUTOBUFF_REGISTER_SEND 73

#define P_AUTOBUFF_SEND 95
#define S_AUTOBUFF_SEND 25

#define P_DICE_GAME_SEND 96
#define S_DICE_GAME_SEND 23

#define P_TIME_EFFECT_SEND 97
#define S_TIME_EFFECT_SEND 13

#define P_SOCKET_ITEM_SEND 98
#define S_SOCKET_ITEM_SEND 29

#define P_AUTO_CONFIG_SEND 99
#define S_AUTO_CONFIG_SEND 125

#define P_REFINE_SEND 102
#define S_REFINE_SEND 25

#define P_FISHING_STATE_SEND 103
#define S_FISHING_STATE_SEND 21

#define P_FISHING_RESULT_SEND 104
#define S_FISHING_RESULT_SEND 17

#define P_FISHING_REWARD_SEND 105
#define S_FISHING_REWARD_SEND 9

#define P_FACTION_TRAP_ACTIVATE 106
#define S_FACTION_TRAP_ACTIVATE 25

#define P_PROXY_MENU_SEND 108
#define S_PROXY_MENU_SEND 30

#define P_BUY_PROXY_SHOP 109
#define S_BUY_PROXY_SHOP 90

#define P_CLAIM_MONEY_PROXY_SHOP_SEND 110
#define S_CLAIM_MONEY_PROXY_SHOP_SEND 17

#define P_CHAR_RANK_BUFF_SEND 111
#define S_CHAR_RANK_BUFF_SEND 13

#define P_FACTION_NOTICE_SEND 112
#define S_FACTION_NOTICE_SEND 70

#define P_ABSORB_STATE_SEND 113
#define S_ABSORB_STATE_SEND 13

#define P_BUY_CAPSULE_SEND 114
#define S_BUY_CAPSULE_SEND 21

#define P_RAGE_BURST_SEND 117
#define S_RAGE_BURST_SEND 9

#define P_HERO_RANKING_SEND 118
#define S_HERO_RANKING_SEND 9

#define P_CLAIM_HERO_RANK_REWARD_SEND 119
#define S_CLAIM_HERO_RANK_REWARD_SEND 9

#define P_TOWER_UPGRADE_SEND 120
#define S_TOWER_UPGRADE_SEND 29

#define P_DAILY_MISSION_SEND 126
#define S_DAILY_MISSION_SEND 29

#define P_CLOAK_UPGRADE_SEND 127
#define S_CLOAK_UPGRADE_SEND 25

#define P_BOOZE_DRINK_SEND 129
#define S_BOOZE_DRINK_SEND 17

#define P_COMBINE_G12_PET_SEND 131
#define S_COMBINE_G12_PET_SEND 45

#define P_ADD_AMULET_ABILITY_SEND 132
#define S_ADD_AMULET_ABILITY_SEND 25

#define P_WARLORDV2_TO_LEGENDARY_SEND 133
#define S_WARLORDV2_TO_LEGENDARY_SEND 45

#define P_ULTIMATE_ENCHANT_SEND 134
#define S_ULTIMATE_ENCHANT_SEND 25

#define P_UNSEAL_LEGENDARY_SEND 135
#define S_UNSEAL_LEGENDARY_SEND 45

#define P_LOGIN_EVENT_SEND 136
#define S_LOGIN_EVENT_SEND 9

#define P_COSTUME_HIDE_SEND 139
#define S_COSTUME_HIDE_SEND 13

#define P_DEMAND_BLOODSTAINED_SHOP_INFO_SEND 140
#define S_DEMAND_BLOODSTAINED_SHOP_INFO_SEND 9

#define P_BUY_BLOODSTAINED_SHOP_SEND 141
#define S_BUY_BLOODSTAINED_SHOP_SEND 49

#define P_ENGRAVE_ITEM_SEND 142
#define S_ENGRAVE_ITEM_SEND 25

#define P_PARTY_MAKE_SEND 160
#define S_PARTY_MAKE_SEND 9

#define P_PARTY_JOIN_SEND 161
#define S_PARTY_JOIN_SEND 9

#define P_PARTY_MAKE_SEND	162
#define S_PARTY_MAKE_SEND	9

#define P_PARTY_JOIN_SEND	163
#define S_PARTY_JOIN_SEND	9







#define mLog		__LogMgr()->Log
#define PRESS		GetAsyncKeyState(VK_F1) == -32767
#define PRESS1		GetAsyncKeyState(VK_DELETE) == -32767
#define testdrop(id)	mUTIL.ProcessForDropItem(1, id, 0, 0, 0, &mAVATAR_OBJECT[tUserIndex].mDATA.aAction.aLocation[0], "", "", 0, 0, 0);


// Define Item Macros
#define PC	1103
#define CPPC 1166
#define WPC  1237
#define SOL	1118
#define PUS 1437
#define BBAR	1072
#define SBAR	1073
#define GBAR	1074
#define CPS	1449
#define CPM	1448
#define CPL	1447
#define BAG2	1102
#define STORE2	1130
#define ABS7	1201
#define ABSPL	1222
#define HPLIX	1017
#define CHLIX	1018
#define STRLIX	1092
#define AGILIX	1093
#define EDMG	578
#define EDEF	579
#define SBF	1145
#define REJUV1	612
#define REJUV3	611
#define REJUV5	652
#define UC	1401
#define WLC	1403
#define DKC	1407
#define SUP	1041
#define RJ	1025
#define PJ	1024
#define WF	695
#define BF	696
#define GF	698
#define HERB	666
#define GLT	1037
#define FPOUCH	1045
#define CUS 984
#define GPS 1167
#define SPS	1370
#define LABYKEY	1048
#define TAIYKEY	1049
#define PETSTONE	1235

// Define Mount IDs
#define TIGER5	1301
#define BOAR5	1302
#define STAG5	1303
#define TIGER10	1304
#define BOAR10	1305
#define STAG10	1306
#define TIGER15	1307
#define BOAR15	1308
#define STAG15	1309
#define BEAR5	1313
#define BEAR10	1314
#define BEAR15	1315
#define RUDY	1316
#define FERRET5	1317
#define FERRET10	1318
#define FERRET15	1319
#define BULL5	1320
#define BULL10	1321
#define BULL15	1322
#define WOLF5	1323
#define WOLF10	1324
#define WOLF15	1325
#define HAE5	1326
#define HAE10	1327
#define HAE15	1328
#define LEOBL	1329
#define LEOBLU	1330
#define LEOWH	1331

// Vector Item Definitions
#define VECTORL1PET	1002, 1003, 1004, 1005
#define VECTORM1PET	1006, 1007, 1008, 1009, 1010, 1011
#define VECTORM15PLUSPET	1012, 1013, 1014, 1015, 1016
#define VECTORGPET	1310, 1311, 1312

#define VECTORFIVEMOUNT	TIGER5, BOAR5, STAG5, BEAR5, FERRET5, BULL5, WOLF5, HAE5
#define VECTORTENMOUNT	TIGER10, BOAR10, STAG10, BEAR10, FERRET10, BULL10, WOLF10, HAE10
#define VECTOR15MOUNT	TIGER15, BOAR15, STAG15, BEAR15, FERRET15, BULL15, WOLF15, HAE15	

#define VECTORMATS	1019, 1020, 1021, 1022, 1023

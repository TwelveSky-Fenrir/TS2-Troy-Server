#include "Shengming.h"

WORKER_FUNCTION W_FUNCTION[256];

//---------------//
//LOGIN->PLAYUSER//
//---------------//
//W_LOGIN_FOR_PLAYUSER_SEND
void W_LOGIN_FOR_PLAYUSER_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 0)
	{
		mUSER[tUserIndex].Quit(3001);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int index01;

	for (index01 = 0; index01 < MAX_USER_NUM; index01++)
	{
		if (mUSER[index01].mCheckServerType == 1)
		{
			mUSER[index01].Quit(3002);
		}
	}
	mUSER[tUserIndex].mCheckServerType = 1;
	mTRANSFER.B_LOGIN_FOR_PLAYUSER_RECV();
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_LOGIN_OK_FOR_PLAYUSER_SEND
void W_LOGIN_OK_FOR_PLAYUSER_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3003);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();
}
// W_REGISTER_USER_FOR_LOGIN_1_SEND
void W_REGISTER_USER_FOR_LOGIN_1_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3004);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tIP[16];
	char tID[MAX_USER_ID_LENGTH];
	int tUserSort;
	AUTH_INFO tAuthInfo;
	char tHWID[HW_PROFILE_GUIDLEN];

	CopyMemory(&tIP[0], &tPacket[1], 16);
	tIP[15] = '\0';
	CopyMemory(&tID[0], &tPacket[17], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tUserSort, &tPacket[(17 + MAX_USER_ID_LENGTH)], 4);
	CopyMemory(&tAuthInfo, &tPacket[(17 + 4 + MAX_USER_ID_LENGTH)], sizeof(AUTH_INFO));
	CopyMemory(&tHWID, &tPacket[(17 + 4 + MAX_USER_ID_LENGTH + sizeof(AUTH_INFO))], HW_PROFILE_GUIDLEN);

	int tResult;
	int tPlayUserIndex;

	tResult = mGAME.RegisterUserForLogin_01(&tIP[0], &tID[0], tUserSort, &tPlayUserIndex, &tAuthInfo, tHWID);
	mTRANSFER.B_REGISTER_USER_FOR_LOGIN_RECV(tResult, tPlayUserIndex);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_REGISTER_USER_FOR_LOGIN_2_SEND
void W_REGISTER_USER_FOR_LOGIN_2_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3005);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';

	int tResult;

	tResult = mGAME.RegisterUserForLogin_02(tPlayUserIndex, &tID[0]);
	mTRANSFER.B_REGISTER_USER_FOR_LOGIN_RECV(tResult, tPlayUserIndex);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_REGISTER_USER_FOR_LOGIN_3_SEND
void W_REGISTER_USER_FOR_LOGIN_3_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3006);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	AVATAR_INFO tAvatarInfo;
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarInfo, &tPacket[(5 + MAX_USER_ID_LENGTH)], sizeof(AVATAR_INFO));
	mGAME.SafeAvatarInfoData(&tAvatarInfo);

	int tResult;

	tResult = mGAME.RegisterUserForLogin_03(tPlayUserIndex, &tID[0], &tAvatarInfo);
	mTRANSFER.B_REGISTER_USER_FOR_LOGIN_RECV(tResult, tPlayUserIndex);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_UNREGISTER_USER_FOR_LOGIN_SEND
void W_UNREGISTER_USER_FOR_LOGIN_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3007);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';

	mGAME.UnRegisterUserForLogin(tPlayUserIndex, &tID[0]);
	mTRANSFER.B_UNREGISTER_USER_FOR_LOGIN_RECV();
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND
void W_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3008);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPresentUserNum;

	tPresentUserNum = mGAME.ReturnPresentUserNum(0);
	mTRANSFER.B_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV(tPresentUserNum);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_BLOCK_USER_FOR_LOGIN_1_SEND
void W_BLOCK_USER_FOR_LOGIN_1_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1)
	{
		mUSER[tUserIndex].Quit(3009);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tID[MAX_USER_ID_LENGTH];
	CopyMemory(&tID[0], &tPacket[1], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';

	int tResult;

	tResult = 0;
	if (!mDB.BanAccount(&tID[0]))
	{
		tResult = 1;
	}
	mTRANSFER.B_BLOCK_USER_FOR_LOGIN_RECV(tResult);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
//--------------//
// ZONE->PLAYUSER//
//--------------//
// W_ZONE_FOR_PLAYUSER_SEND
void W_ZONE_FOR_PLAYUSER_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 0)
	{
		mUSER[tUserIndex].Quit(4001);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tZoneNumber;
	CopyMemory(&tZoneNumber, &tPacket[1], 4);

	if ((tZoneNumber < MIN_VALID_ZONE_NUMBER) || (tZoneNumber > MAX_VALID_ZONE_NUMBER))
	{
		mUSER[tUserIndex].Quit(4002);
		return;
	}

	int index01;

	for (index01 = 0; index01 < MAX_USER_NUM; index01++)
	{
		if ((mUSER[index01].mCheckServerType == 2) && (mUSER[index01].mZoneServerNumber == tZoneNumber))
		{
			mUSER[index01].Quit(4003);
		}
	}
	mUSER[tUserIndex].mCheckServerType = 2;
	mUSER[tUserIndex].mZoneServerNumber = tZoneNumber;
	mTRANSFER.B_ZONE_FOR_PLAYUSER_RECV();
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_ZONE_OK_FOR_PLAYUSER_SEND
void W_ZONE_OK_FOR_PLAYUSER_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4004);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();
}
// W_REGISTER_USER_FOR_ZONE_0_SEND
void W_REGISTER_USER_FOR_ZONE_0_SEND(int tUserIndex)
{
	//__LogMgr()->Log(__FUNCTION__);
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4005);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tID[MAX_USER_ID_LENGTH];
	CopyMemory(&tID[0], &tPacket[1], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';

	int tResult;
	int tPlayUserIndex;

	tResult = mGAME.RegisterUserForZone_00(mUSER[tUserIndex].mZoneServerNumber, &tID[0], &tPlayUserIndex);
	mTRANSFER.B_REGISTER_USER_FOR_ZONE_0_RECV(tResult, tPlayUserIndex);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_REGISTER_USER_FOR_ZONE_1_SEND
void W_REGISTER_USER_FOR_ZONE_1_SEND(int tUserIndex)
{
	//__LogMgr()->Log(__FUNCTION__);
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4006);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
	int tLogoutInfo[6];
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarName[0], &tPacket[(5 + MAX_USER_ID_LENGTH)], MAX_AVATAR_NAME_LENGTH);
	tAvatarName[(MAX_AVATAR_NAME_LENGTH - 1)] = '\0';
	CopyMemory(&tLogoutInfo[0], &tPacket[(5 + MAX_USER_ID_LENGTH + MAX_AVATAR_NAME_LENGTH)], 24);

	int tResult;
	int tUserSort;
	int tGoodFellow;
	int tLoginPlace;
	int tLoginPremium;
	int tLoginPremiumPCRoom;
	int tTraceState;
	char tBonus100Money;
	int tPremiumServerExpirationDate;
	AVATAR_INFO tAvatarInfo;
	int tEffectValue[MAX_AVATAR_EFFECT_SORT_NUM][2];
	int tCheckFirstZone;
	AUTH_INFO tAuthInfo;

	tResult = mGAME.RegisterUserForZone_01(mUSER[tUserIndex].mZoneServerNumber, tPlayUserIndex, &tID[0], &tAvatarName[0], &tLogoutInfo[0], &tUserSort, &tAvatarInfo, tEffectValue, &tCheckFirstZone, &tAuthInfo);
	mTRANSFER.B_REGISTER_USER_FOR_ZONE_1_RECV(tResult, tUserSort, &tAvatarInfo, tEffectValue, tCheckFirstZone, &tAuthInfo);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_REGISTER_USER_FOR_ZONE_2_SEND
void W_REGISTER_USER_FOR_ZONE_2_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4007);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	AVATAR_INFO tAvatarInfo;
	int tEffectValue[MAX_AVATAR_EFFECT_SORT_NUM][2];
	AUTH_INFO tAuthInfo;
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarInfo, &tPacket[(5 + MAX_USER_ID_LENGTH)], sizeof(AVATAR_INFO));
	mGAME.SafeAvatarInfoData(&tAvatarInfo);
	CopyMemory(tEffectValue, &tPacket[(5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO))], (MAX_AVATAR_EFFECT_SORT_NUM * 8));
	CopyMemory(&tAuthInfo, &tPacket[(5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8))], sizeof(AUTH_INFO));

	int tResult;
	tResult = mGAME.RegisterUserForZone_02(mUSER[tUserIndex].mZoneServerNumber, tPlayUserIndex, &tID[0], &tAvatarInfo, tEffectValue, &tAuthInfo);
	mTRANSFER.B_REGISTER_USER_FOR_ZONE_2_RECV(tResult);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_REGISTER_USER_FOR_ZONE_3_SEND
void W_REGISTER_USER_FOR_ZONE_3_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4008);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	AVATAR_INFO tAvatarInfo;
	int tEffectValue[MAX_AVATAR_EFFECT_SORT_NUM][2];
	AUTH_INFO tAuthInfo;
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarInfo, &tPacket[(5 + MAX_USER_ID_LENGTH)], sizeof(AVATAR_INFO));
	mGAME.SafeAvatarInfoData(&tAvatarInfo);
	CopyMemory(tEffectValue, &tPacket[(5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO))], (MAX_AVATAR_EFFECT_SORT_NUM * 8));
	CopyMemory(&tAuthInfo, &tPacket[(5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO) + (MAX_AVATAR_EFFECT_SORT_NUM * 8))], sizeof(AUTH_INFO));
	int tResult;

	tResult = mGAME.RegisterUserForZone_03(mUSER[tUserIndex].mZoneServerNumber, tPlayUserIndex, &tID[0], &tAvatarInfo, tEffectValue, &tAuthInfo);
	mTRANSFER.B_REGISTER_USER_FOR_ZONE_3_RECV(tResult);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_UNREGISTER_USER_FOR_ZONE_SEND
void W_UNREGISTER_USER_FOR_ZONE_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4009);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	AVATAR_INFO tAvatarInfo;
	AUTH_INFO tAuthInfo;
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarInfo, &tPacket[(5 + MAX_USER_ID_LENGTH)], sizeof(AVATAR_INFO));
	CopyMemory(&tAuthInfo, &tPacket[(5 + MAX_USER_ID_LENGTH + sizeof(AVATAR_INFO))], sizeof(AUTH_INFO));
	mGAME.SafeAvatarInfoData(&tAvatarInfo);
	mGAME.UnRegisterUserForZone(mUSER[tUserIndex].mZoneServerNumber, tPlayUserIndex, &tID[0], &tAvatarInfo, &tAuthInfo);
	mTRANSFER.B_UNREGISTER_USER_FOR_ZONE_RECV();
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_FIND_AVATAR_FOR_ZONE_SEND
void W_FIND_AVATAR_FOR_ZONE_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4010);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
	CopyMemory(&tAvatarName[0], &tPacket[1], MAX_AVATAR_NAME_LENGTH);
	tAvatarName[(MAX_AVATAR_NAME_LENGTH - 1)] = '\0';

	int tZoneNumber;
	int tTribe;

	tZoneNumber = mGAME.ReturnExistZoneNumberForAvatarName(&tAvatarName[0], &tTribe);
	mTRANSFER.B_FIND_AVATAR_FOR_ZONE_RECV(tZoneNumber, tTribe);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_TRIBE_BANK_INFO_SAVE_SEND
void W_TRIBE_BANK_INFO_SAVE_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4011);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tMoney[4];
	CopyMemory(&tMoney[0], &tPacket[1], 16);

	int index01;
	int index02;

	for (index01 = 0; index01 < 4; index01++)
	{
		if (tMoney[index01] < 1)
		{
			continue;
		}
		for (index02 = 0; index02 < MAX_TRIBE_BANK_SLOT_NUM; index02++)
		{
			if (!mGAME.CheckOverMaximum(mGAME.mTribeBankInfo[index01][index02], tMoney[index01]))
			{
				break;
			}
		}
		if (index02 < MAX_TRIBE_BANK_SLOT_NUM)
		{
			mGAME.mTribeBankInfo[index01][index02] += tMoney[index01];
		}
		else
		{
			for (index02 = 0; index02 < MAX_TRIBE_BANK_SLOT_NUM; index02++)
			{
				if (mGAME.mTribeBankInfo[index01][index02] < MAX_NUMBER_SIZE)
				{
					break;
				}
			}
			if (index02 < MAX_TRIBE_BANK_SLOT_NUM)
			{
				mGAME.mTribeBankInfo[index01][index02] = MAX_NUMBER_SIZE;
			}
		}
	}
	mGAME.SaveForTribeBankInfo();
	mTRANSFER.B_TRIBE_BANK_INFO_SAVE_RECV();
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_TRIBE_BANK_INFO_VIEW_SEND
void W_TRIBE_BANK_INFO_VIEW_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4012);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tTribe;
	CopyMemory(&tTribe, &tPacket[1], 4);

	int index01;
	int tTribeBankInfo[MAX_TRIBE_BANK_SLOT_NUM];

	if ((tTribe < 0) || (tTribe > 3))
	{
		mTRANSFER.B_TRIBE_BANK_INFO_VIEW_RECV(1, &tTribeBankInfo[0]);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	for (index01 = 0; index01 < MAX_TRIBE_BANK_SLOT_NUM; index01++)
	{
		tTribeBankInfo[index01] = mGAME.mTribeBankInfo[tTribe][index01];
	}
	mTRANSFER.B_TRIBE_BANK_INFO_VIEW_RECV(0, &tTribeBankInfo[0]);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_TRIBE_BANK_INFO_LOAD_SEND
void W_TRIBE_BANK_INFO_LOAD_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4013);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tTribe;
	int tTribeBankInfoIndex;
	int tInventoryMoney;
	CopyMemory(&tTribe, &tPacket[1], 4);
	CopyMemory(&tTribeBankInfoIndex, &tPacket[5], 4);
	CopyMemory(&tInventoryMoney, &tPacket[9], 4);

	if ((tTribe < 0) || (tTribe > 3) || (tTribeBankInfoIndex < 0) || (tTribeBankInfoIndex > (MAX_TRIBE_BANK_SLOT_NUM - 1)) || (tInventoryMoney < 0))
	{
		mTRANSFER.B_TRIBE_BANK_INFO_LOAD_RECV(1, 0);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mGAME.mTribeBankInfo[tTribe][tTribeBankInfoIndex] < 1)
	{
		mTRANSFER.B_TRIBE_BANK_INFO_LOAD_RECV(2, 0);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	if (mGAME.CheckOverMaximum(tInventoryMoney, mGAME.mTribeBankInfo[tTribe][tTribeBankInfoIndex]))
	{
		mTRANSFER.B_TRIBE_BANK_INFO_LOAD_RECV(3, 0);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	tInventoryMoney += mGAME.mTribeBankInfo[tTribe][tTribeBankInfoIndex];
	mGAME.mTribeBankInfo[tTribe][tTribeBankInfoIndex] = 0;
	mGAME.SaveForTribeBankInfo();
	mTRANSFER.B_TRIBE_BANK_INFO_LOAD_RECV(0, tInventoryMoney);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
void W_ADD_USER_CASH_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4021);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tID[MAX_USER_ID_LENGTH];
	int tAmount;
	CopyMemory(&tID, &tPacket[1], MAX_USER_ID_LENGTH);
	CopyMemory(&tAmount, &tPacket[1 + MAX_USER_ID_LENGTH], 4);

	if (!mDB.DB_PROCESS_20(tID, tAmount))
	{
		mTRANSFER.B_ADD_USER_CASH_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
	}
	mTRANSFER.B_ADD_USER_CASH_RECV(0);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_BLOCK_USER_FOR_ZONE_1_SEND
void W_BLOCK_USER_FOR_ZONE_1_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4015);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tPlayUserIndex;
	char tID[MAX_USER_ID_LENGTH];
	CopyMemory(&tPlayUserIndex, &tPacket[1], 4);
	CopyMemory(&tID[0], &tPacket[5], MAX_USER_ID_LENGTH);
	tID[(MAX_USER_ID_LENGTH - 1)] = '\0';

	int tResult;

	tResult = 0;
	if (!mDB.BanAccount(&tID[0]))
	{
		tResult = 1;
	}
	mTRANSFER.B_BLOCK_USER_FOR_ZONE_RECV(tResult);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
// W_CHECK_KILL_OTHER_TRIBE_SEND
void W_CHECK_KILL_OTHER_TRIBE_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4018);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tAvatarName1[MAX_AVATAR_NAME_LENGTH];
	char tAvatarName2[MAX_AVATAR_NAME_LENGTH];
	CopyMemory(&tAvatarName1[0], &tPacket[1], MAX_AVATAR_NAME_LENGTH);
	tAvatarName1[(MAX_AVATAR_NAME_LENGTH - 1)] = '\0';
	CopyMemory(&tAvatarName2[0], &tPacket[(1 + MAX_AVATAR_NAME_LENGTH)], MAX_AVATAR_NAME_LENGTH);
	tAvatarName2[(MAX_AVATAR_NAME_LENGTH - 1)] = '\0';

	int tResult;

	tResult = mGAME.ProcessKillOtherTribe(&tAvatarName1[0], &tAvatarName2[0]);
	mTRANSFER.B_CHECK_KILL_OTHER_TRIBE_RECV(tResult);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
void W_REGISTER_PROXY_SHOP_INFO_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4021);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tBuffer[10000];
	char aProxyShopInfo[10000];
	char aProxyShopSocketInfo[10000];
	int index01;
	int index02;
	int tSort;
	PROXYSHOP_INFO tProxyInfo;
	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
	char tID[MAX_USER_ID_LENGTH];

	ZeroMemory(tBuffer, sizeof(tBuffer));
	ZeroMemory(aProxyShopInfo, sizeof(aProxyShopInfo));
	ZeroMemory(aProxyShopSocketInfo, sizeof(aProxyShopSocketInfo));
	ZeroMemory(&tProxyInfo, sizeof(tProxyInfo));

	CopyMemory( &tAvatarName, &tPacket[1], MAX_AVATAR_NAME_LENGTH );
	tAvatarName[MAX_AVATAR_NAME_LENGTH - 1] = '\0';
	CopyMemory( &tID, &tPacket[1 + MAX_AVATAR_NAME_LENGTH], MAX_USER_ID_LENGTH );
	tID[MAX_USER_ID_LENGTH - 1] = '\0';
	CopyMemory( &tSort, &tPacket[1 + MAX_AVATAR_NAME_LENGTH + MAX_USER_ID_LENGTH], 4 );
	CopyMemory( &tProxyInfo, &tPacket[1 + MAX_AVATAR_NAME_LENGTH + MAX_USER_ID_LENGTH + 4], sizeof(PROXYSHOP_INFO) );

	for (index01 = 0; index01 < 5; index01++)
	{
		for (index02 = 0; index02 < 5; index02++)
		{
			sprintf(tBuffer, "%06d%09d%09d%09d%09d", tProxyInfo.mItemInfo[index01][index02][0], tProxyInfo.mItemInfo[index01][index02][1], tProxyInfo.mItemInfo[index01][index02][2], tProxyInfo.mItemInfo[index01][index02][3], tProxyInfo.mItemInfo[index01][index02][4]);
			strcat(aProxyShopInfo, tBuffer);
		}
	}
	for (index01 = 0; index01 < 5; index01++)
	{
		for (index02 = 0; index02 < 5; index02++)
		{
			sprintf(tBuffer, "%010d%010d%010d%010d%010d", tProxyInfo.mItemSocket[index01][index02][0], tProxyInfo.mItemSocket[index01][index02][1], tProxyInfo.mItemSocket[index01][index02][2], tProxyInfo.mItemSocket[index01][index02][3], tProxyInfo.mItemSocket[index01][index02][4]);
			strcat(aProxyShopSocketInfo, tBuffer);
		}
	}
	if (tSort == 1)
	{
		if (!mDB.DB_PROCESS_17(tID, tAvatarName, aProxyShopInfo, tProxyInfo.mMoney, tProxyInfo.mMoney2, aProxyShopSocketInfo))
		{
			mTRANSFER.B_REGISTER_PROXY_SHOP_INFO_RECV(1);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		}
	}
	else if (tSort == 2)
	{
		if (!mDB.DB_PROCESS_19(tID, tAvatarName, aProxyShopInfo, tProxyInfo.mMoney, tProxyInfo.mMoney2, aProxyShopSocketInfo))
		{
			mTRANSFER.B_REGISTER_PROXY_SHOP_INFO_RECV(1);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		}
	}
	mTRANSFER.B_REGISTER_PROXY_SHOP_INFO_RECV(0);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
void W_DEMAND_PROXY_SHOP_INFO_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 1 && mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4021);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	PROXYSHOP_INFO tProxyInfo;
	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
	char tID[MAX_USER_ID_LENGTH];

	ZeroMemory(&tProxyInfo, sizeof(tProxyInfo));

	CopyMemory(&tAvatarName, &tPacket[1], MAX_AVATAR_NAME_LENGTH);
	tAvatarName[MAX_AVATAR_NAME_LENGTH - 1] = '\0';
	CopyMemory(&tID, &tPacket[14], MAX_USER_ID_LENGTH);
	tID[MAX_USER_ID_LENGTH - 1] = '\0';

	if (!mDB.DB_PROCESS_18(tID, tAvatarName, &tProxyInfo))
	{
		mTRANSFER.B_DEMAND_PROXY_SHOP_INFO_RECV(1, &tProxyInfo);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
	}
	mTRANSFER.B_DEMAND_PROXY_SHOP_INFO_RECV(0, &tProxyInfo);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
}
void W_DEMAND_HERO_RANK_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4021);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	int tSort;
	CopyMemory(&tSort, &tPacket[1], 4);
	HERO_RANKING_INFO mHeroRank;
	int tClaimState[4][10];

	ZeroMemory(&mHeroRank, sizeof(mHeroRank));
	ZeroMemory(&tClaimState, sizeof(tClaimState));
	if (tSort == 1) // Current
	{
		if (!mDB.DB_PROCESS_22(tSort, &mHeroRank, "", 0, 0, tClaimState))
		{
			mTRANSFER.B_DEMAND_HERO_RANK_INFO_RECV(1, &mHeroRank, tClaimState);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
			return;
		}
		mTRANSFER.B_DEMAND_HERO_RANK_INFO_RECV(0, &mHeroRank, tClaimState);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	else if (tSort == 2) // Old
	{
		if (!mDB.DB_PROCESS_22(tSort, &mHeroRank, "", 0, 0, tClaimState))
		{
			mTRANSFER.B_DEMAND_HERO_RANK_INFO_RECV(1, &mHeroRank, tClaimState);
			mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
			return;
		}
		mTRANSFER.B_DEMAND_HERO_RANK_INFO_RECV(0, &mHeroRank, tClaimState);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
}
void W_CHANGE_HERO_RANK_INFO_SEND(int tUserIndex)
{
	char* tPacket = &mUSER[tUserIndex].mBUFFER_FOR_RECV[0];
	if (mUSER[tUserIndex].mCheckServerType != 2)
	{
		mUSER[tUserIndex].Quit(4021);
		return;
	}
	mUSER[tUserIndex].mUsedTime = GetTickCount();

	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
	int tHeroPoint;
	int tTribe;
	int tClaimState[4][10];
	int tSort;

	CopyMemory(&tSort, &tPacket[1], 4);
	CopyMemory(&tAvatarName[0], &tPacket[5], MAX_AVATAR_NAME_LENGTH);
	tAvatarName[MAX_AVATAR_NAME_LENGTH - 1] = '\0';
	CopyMemory(&tHeroPoint, &tPacket[5 + MAX_AVATAR_NAME_LENGTH], 4);
	CopyMemory(&tTribe, &tPacket[5 + MAX_AVATAR_NAME_LENGTH + 4], 4);

	if (!mDB.DB_PROCESS_22(tSort, 0, tAvatarName, tHeroPoint, tTribe, tClaimState)) // Sort 4 = To Add Point, 5 = Claim
	{
		mTRANSFER.B_CHANGE_HERO_RANK_INFO_RECV(1);
		mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
		return;
	}
	mTRANSFER.B_CHANGE_HERO_RANK_INFO_RECV(0);
	mUSER[tUserIndex].Send(TRUE, (char*)&mTRANSFER.mOriginal[0], mTRANSFER.mOriginalSize);
	return;
}
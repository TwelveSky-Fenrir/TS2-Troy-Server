#include "Shengming.h"

MyTransfer mTRANSFER;

MyTransfer::MyTransfer(void)
{
}
// INIT
BOOL MyTransfer::Init(void)
{
	return TRUE;
}
// FREE
void MyTransfer::Free(void)
{
}
// B_CONNECT_OK
void MyTransfer::B_CONNECT_OK(void)
{
	mOriginal[0] = 0;
	mOriginalSize = 1;
}
// B_LOGIN_FOR_PLAYUSER_RECV
void MyTransfer::B_LOGIN_FOR_PLAYUSER_RECV(void)
{
	mOriginal[0] = P_LOGIN_FOR_PLAYUSER_RECV;
	mOriginalSize = S_LOGIN_FOR_PLAYUSER_RECV;
}
// B_REGISTER_USER_FOR_LOGIN_RECV
void MyTransfer::B_REGISTER_USER_FOR_LOGIN_RECV(int tResult, int tPlayUserIndex)
{
	mOriginal[0] = P_REGISTER_USER_FOR_LOGIN_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], &tPlayUserIndex, 4);
	mOriginalSize = S_REGISTER_USER_FOR_LOGIN_RECV;
}
// B_UNREGISTER_USER_FOR_LOGIN_RECV
void MyTransfer::B_UNREGISTER_USER_FOR_LOGIN_RECV(void)
{
	mOriginal[0] = P_UNREGISTER_USER_FOR_LOGIN_RECV;
	mOriginalSize = S_UNREGISTER_USER_FOR_LOGIN_RECV;
}
// B_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV
void MyTransfer::B_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV(int tPresentUserNum)
{
	mOriginal[0] = P_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV;
	CopyMemory(&mOriginal[1], &tPresentUserNum, 4);
	mOriginalSize = S_GET_PRESENT_USER_NUM_FOR_LOGIN_RECV;
}
// B_BLOCK_USER_FOR_LOGIN_RECV
void MyTransfer::B_BLOCK_USER_FOR_LOGIN_RECV(int tResult)
{
	mOriginal[0] = P_BLOCK_USER_FOR_LOGIN_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_BLOCK_USER_FOR_LOGIN_RECV;
}
// B_ZONE_FOR_PLAYUSER_RECV
void MyTransfer::B_ZONE_FOR_PLAYUSER_RECV(void)
{
	mOriginal[0] = P_ZONE_FOR_PLAYUSER_RECV;
	mOriginalSize = S_ZONE_FOR_PLAYUSER_RECV;
}
// B_REGISTER_USER_FOR_ZONE_0_RECV
void MyTransfer::B_REGISTER_USER_FOR_ZONE_0_RECV(int tResult, int tPlayUserIndex)
{
	mOriginal[0] = P_REGISTER_USER_FOR_ZONE_0_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], &tPlayUserIndex, 4);
	mOriginalSize = S_REGISTER_USER_FOR_ZONE_0_RECV;
}
// B_REGISTER_USER_FOR_ZONE_1_RECV
void MyTransfer::B_REGISTER_USER_FOR_ZONE_1_RECV(int tResult, int tUserSort, AVATAR_INFO* tAvatarInfo, int tEffectValue[MAX_AVATAR_EFFECT_SORT_NUM][2], int tCheckFirstZone, AUTH_INFO* tAuthInfo)
{
	mOriginal[0] = P_REGISTER_USER_FOR_ZONE_1_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], &tUserSort, 4);
	CopyMemory(&mOriginal[34], tAvatarInfo, sizeof(AVATAR_INFO));
	CopyMemory(&mOriginal[(34 + sizeof(AVATAR_INFO))], tEffectValue, (MAX_AVATAR_EFFECT_SORT_NUM * 8));
	CopyMemory(&mOriginal[(34 + sizeof(AVATAR_INFO) + MAX_AVATAR_EFFECT_SORT_NUM * 8)], &tCheckFirstZone, 4);
	CopyMemory(&mOriginal[(38 + sizeof(AVATAR_INFO) + MAX_AVATAR_EFFECT_SORT_NUM * 8)], tAuthInfo, sizeof(AUTH_INFO));
	mOriginalSize = S_REGISTER_USER_FOR_ZONE_1_RECV;
}
// B_REGISTER_USER_FOR_ZONE_2_RECV
void MyTransfer::B_REGISTER_USER_FOR_ZONE_2_RECV(int tResult)
{
	mOriginal[0] = P_REGISTER_USER_FOR_ZONE_2_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_REGISTER_USER_FOR_ZONE_2_RECV;
}
// B_REGISTER_USER_FOR_ZONE_3_RECV
void MyTransfer::B_REGISTER_USER_FOR_ZONE_3_RECV(int tResult)
{
	mOriginal[0] = P_REGISTER_USER_FOR_ZONE_3_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_REGISTER_USER_FOR_ZONE_3_RECV;
}
// B_UNREGISTER_USER_FOR_ZONE_RECV
void MyTransfer::B_UNREGISTER_USER_FOR_ZONE_RECV(void)
{
	mOriginal[0] = P_UNREGISTER_USER_FOR_ZONE_RECV;
	mOriginalSize = S_UNREGISTER_USER_FOR_ZONE_RECV;
}
// B_FIND_AVATAR_FOR_ZONE_RECV
void MyTransfer::B_FIND_AVATAR_FOR_ZONE_RECV(int tZoneNumber, int tTribe)
{
	mOriginal[0] = P_FIND_AVATAR_FOR_ZONE_RECV;
	CopyMemory(&mOriginal[1], &tZoneNumber, 4);
	CopyMemory(&mOriginal[5], &tTribe, 4);
	mOriginalSize = S_FIND_AVATAR_FOR_ZONE_RECV;
}
// B_TRIBE_BANK_INFO_SAVE_RECV
void MyTransfer::B_TRIBE_BANK_INFO_SAVE_RECV(void)
{
	mOriginal[0] = P_TRIBE_BANK_INFO_SAVE_RECV;
	mOriginalSize = S_TRIBE_BANK_INFO_SAVE_RECV;
}
// B_TRIBE_BANK_INFO_VIEW_RECV
void MyTransfer::B_TRIBE_BANK_INFO_VIEW_RECV(int tResult, int tTribeBankInfo[MAX_TRIBE_BANK_SLOT_NUM])
{
	mOriginal[0] = P_TRIBE_BANK_INFO_VIEW_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], &tTribeBankInfo[0], (MAX_TRIBE_BANK_SLOT_NUM * 4));
	mOriginalSize = S_TRIBE_BANK_INFO_VIEW_RECV;
}
// B_TRIBE_BANK_INFO_LOAD_RECV
void MyTransfer::B_TRIBE_BANK_INFO_LOAD_RECV(int tResult, int tMoney)
{
	mOriginal[0] = P_TRIBE_BANK_INFO_LOAD_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], &tMoney, 4);
	mOriginalSize = S_TRIBE_BANK_INFO_LOAD_RECV;
}
// B_BLOCK_USER_FOR_ZONE_RECV
void MyTransfer::B_BLOCK_USER_FOR_ZONE_RECV(int tResult)
{
	mOriginal[0] = P_BLOCK_USER_FOR_ZONE_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_BLOCK_USER_FOR_ZONE_RECV;
}
// B_CHECK_KILL_OTHER_TRIBE_RECV
void MyTransfer::B_CHECK_KILL_OTHER_TRIBE_RECV(int tResult)
{
	mOriginal[0] = P_CHECK_KILL_OTHER_TRIBE_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_CHECK_KILL_OTHER_TRIBE_RECV;
}
void MyTransfer::B_REGISTER_PROXY_SHOP_INFO_RECV(int tResult)
{
	mOriginal[0] = P_REGISTER_PROXY_SHOP_INFO_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_REGISTER_PROXY_SHOP_INFO_RECV;
}
void MyTransfer::B_DEMAND_PROXY_SHOP_INFO_RECV(int tResult, PROXYSHOP_INFO* tProxyInfo)
{
	mOriginal[0] = P_DEMAND_PROXY_SHOP_INFO_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], tProxyInfo, sizeof(PROXYSHOP_INFO));
	mOriginalSize = S_DEMAND_PROXY_SHOP_INFO_RECV;
}
void MyTransfer::B_ADD_USER_CASH_RECV(int tResult)
{
	mOriginal[0] = P_ADD_USER_CASH_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_ADD_USER_CASH_RECV;
}
void MyTransfer::B_DEMAND_HERO_RANK_INFO_RECV(int tResult, HERO_RANKING_INFO* mHeroRank, int tClaimState[4][10])
{
	mOriginal[0] = P_DEMAND_HERO_RANK_INFO_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	CopyMemory(&mOriginal[5], mHeroRank, sizeof(HERO_RANKING_INFO));
	CopyMemory(&mOriginal[5 + sizeof(HERO_RANKING_INFO)], tClaimState, 160);
	mOriginalSize = S_DEMAND_HERO_RANK_INFO_RECV;
}
void MyTransfer::B_CHANGE_HERO_RANK_INFO_RECV(int tResult)
{
	mOriginal[0] = P_CHANGE_HERO_RANK_INFO_RECV;
	CopyMemory(&mOriginal[1], &tResult, 4);
	mOriginalSize = S_CHANGE_HERO_RANK_INFO_RECV;
}
//-------------------------------------------------------------------------------------------------

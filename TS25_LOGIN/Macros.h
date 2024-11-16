#pragma once

#define SET_ARMOR(item, enchant, itemrecog) \
tAvatarInfo.aEquip[2][0] = item;\
tAvatarInfo.aEquip[2][2] = enchant;\
tAvatarInfo.aEquip[2][3] = itemrecog;\

#define SET_GLOVES(item, enchant, itemrecog) \
tAvatarInfo.aEquip[3][0] = item;\
tAvatarInfo.aEquip[3][2] = enchant;\
tAvatarInfo.aEquip[3][3] = itemrecog;\

#define SET_BOOTS(item, enchant, itemrecog) \
tAvatarInfo.aEquip[5][0] = item;\
tAvatarInfo.aEquip[5][2] = enchant;\
tAvatarInfo.aEquip[5][3] = itemrecog;\

#define SET_RING(item, enchant, itemrecog) \
tAvatarInfo.aEquip[4][0] = item;\
tAvatarInfo.aEquip[4][2] = enchant;\
tAvatarInfo.aEquip[4][3] = itemrecog;\

#define SET_AMULET(item, enchant, itemrecog) \
tAvatarInfo.aEquip[0][0] = item;\
tAvatarInfo.aEquip[0][2] = enchant;\
tAvatarInfo.aEquip[0][3] = itemrecog;\

#define SET_WEAPON(item, enchant, itemrecog) \
tAvatarInfo.aEquip[7][0] = item;\
tAvatarInfo.aEquip[7][2] = enchant;\
tAvatarInfo.aEquip[7][3] = itemrecog;\

#define SET_CAPE(item, enchant, itemrecog) \
tAvatarInfo.aEquip[1][0] = item;\
tAvatarInfo.aEquip[1][2] = enchant;\
tAvatarInfo.aEquip[1][3] = itemrecog;\

#define SET_PET(item, petfood, petexp) \
tAvatarInfo.aEquip[8][0] = item;\
tAvatarInfo.aEquip[8][1] = petfood;\
tAvatarInfo.aEquip[8][2] = petexp;\

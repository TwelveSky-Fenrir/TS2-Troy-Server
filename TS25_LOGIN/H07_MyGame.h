#pragma once

#define MAX_SIZE_OF_RCMD                                            4

class MyGame
{

public:
	DWORD mTickCount;
	
	int mMaxPlayerNum;
	int mAddPlayerNum;
	int mGagePlayerNum;
	int mPresentPlayerNum;

	int mTotalBlockIPInfo;
	unsigned char mRcmdIld[MAX_SIZE_OF_RCMD];
	unsigned char mRcmdPtt[MAX_SIZE_OF_RCMD];
	unsigned char mRcmdWrd[MAX_SIZE_OF_RCMD];


	MyGame( void );

	BOOL Init( void );
	void Free( void );

	BOOL CheckNameString( char *tString );

	int ReturnNowDate( void );
	void SafeAvatarInfoData( AVATAR_INFO *tAvatarInfo );

	int ReturnTribeRole( TRIBE_INFO *tTribeInfo, char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tTribe );

	BOOL GetOneValueFromFile( FILE* fp, int tBufferSize, char *tBuffer );
	bool GetOneValueFromFileWebMall(const char* pBuffer, int iParsorIndex, int* tResult);
	BOOL LoadLoginWebMall();
	BOOL CheckValidGUID(char* hwProfileGUID);
	BOOL CheckDeleteItem( int iIndex );
	int ReturnNowTime( void );
	int ReturnAddDate( int tPostDateValue, int tAddDayValue );
	int ReturnSubDate( int tPostDateValue, int tSubDayValue );
	BOOL CheckSinItem( int iIndex );
	NEWWEBMALL_INFO mGameWebMall;

};
extern MyGame mGAME;


class ZONEMAININFO
{
private :
	int mZoneLevelInfo[MAX_ZONE_NUMBER_NUM][2];
	int mZoneTribeInfo[MAX_ZONE_NUMBER_NUM][2];

public :

	ZONEMAININFO( void );

	BOOL Init( void );
	void Free( void );

	int ReturnMinZoneLevelInfo( int tZoneNumber );
	int ReturnMaxZoneLevelInfo( int tZoneNumber );
	int ReturnZoneTribeInfo1( int tZoneNumber );
	int ReturnZoneTribeInfo2( int tZoneNumber );

};
extern ZONEMAININFO mZONEMAININFO;
//-------------------------------------------------------------------------------------------------
//HEADER
//-------------------------------------------------------------------------------------------------
#include "../Include/H01_Gamelog.h"
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//CLASS_OF_MY_SERVER
//-------------------------------------------------------------------------------------------------
//INSTANCE
MyServer mSERVER;
//CREATE
MyServer::MyServer(void)
{
}
//INIT
BOOL MyServer::Init(int* tResult)
{
	int index01;

	srand((unsigned int)time(NULL));
	if (!mDB.Init())
	{
		*tResult = 1;
		return FALSE;
	}
	ZeroMemory(&mWsaData, sizeof(WSADATA));
	if (WSAStartup(MAKEWORD(2, 2), &mWsaData) != 0)
	{
		*tResult = 2;
		return FALSE;
	}
	mSocket = socket(PF_INET, SOCK_DGRAM, 0);
	if (mSocket == INVALID_SOCKET)
	{
		*tResult = 3;
		return FALSE;
	}
	ZeroMemory(&mAddress, sizeof(mAddress));
	mAddress.sin_family = AF_INET;
	mAddress.sin_addr.s_addr = htonl(INADDR_ANY);
	mAddress.sin_port = htons(mSERVER_INFO.mServerPort);
	if (bind(mSocket, (LPSOCKADDR)&mAddress, sizeof(mAddress)) == SOCKET_ERROR)
	{
		*tResult = 4;
		return FALSE;
	}
	if (WSAAsyncSelect(mSocket, hMainWindow, WM_NETWORK_MESSAGE_1, FD_READ) == SOCKET_ERROR)
	{
		*tResult = 5;
		return FALSE;
	}
	GameLogger()->Log("[MyServer::Init] --> Gamelog Server Running!");
	return TRUE;
}
//FREE
void MyServer::Free(void)
{
	closesocket(mSocket);
	WSACleanup();
	//mDB.Free();
}

void MyServer::ConsoleTitle()
{
	char buffer[1024];

	sprintf(buffer, "Gamelog Server running on Port: %d", mSERVER_INFO.mServerPort);
	SetConsoleTitleA(buffer);
}

//PROCESS_FOR_NETWORK
void MyServer::PROCESS_FOR_NETWORK(HWND hWnd, WPARAM wPrm, LPARAM lPrm)
{
	SOCKADDR_IN	tAddress;
	SOCKET tSocket;
	int tAddressLength;
	short tTotalQuerySize;
	int tRecvSizeFromUser;
	int tTotalPacketSize;
	char tRecvData[10000];
	tSocket = (SOCKET)wPrm;


	ZeroMemory(tRecvData, 10000);
	switch (WSAGETSELECTEVENT(lPrm))
	{
	case FD_READ:
		tAddressLength = sizeof(tAddress);
		tRecvSizeFromUser = recvfrom(tSocket, &tRecvData[0], 5000, 0, (LPSOCKADDR)&tAddress, &tAddressLength);

		if (tRecvSizeFromUser < 4)
		{
			return;
		}
		CopyMemory(&tTotalPacketSize, &tRecvData[0], 4);
		if (tTotalPacketSize != -1)
		{
			if (tRecvSizeFromUser != tTotalPacketSize)
			{
				return;
			}
			tRecvData[9999] = '\0';
			GameLogger()->GameLog2("!%s\n", &tRecvData[4]);


			if (strstr(&tRecvData[4], "<GM")) {
				GameLogger()->GameLog(3, "!%s\n", &tRecvData[4]);
			}
			else if (strstr(&tRecvData[4], "<CL")) {
				GameLogger()->GameLog(2, "!%s\n", &tRecvData[4]);
			}
			else {
				GameLogger()->GameLog(1, "!%s\n", &tRecvData[4]);
			}
		}
		else
		{
			if (tRecvSizeFromUser < 8)
			{
				return;
			}
			CopyMemory(&tTotalQuerySize, &tRecvData[4], 4);
			if (tRecvSizeFromUser != (tTotalQuerySize + 8))
			{
				return;
			}
			tRecvData[9999] = '\0';

			GameLogger()->GameLog(3, "!sql %s\n", &tRecvData[8]);
			mDB.DB_PROCESS_01(&tRecvData[8]);
		}
		return;
	}
}

//-------------------------------------------------------------------------------------------------
//CLASS_OF_MY_SERVER
//-------------------------------------------------------------------------------------------------
//INSTANCE
MyDB mDB;
//CREATE
MyDB::MyDB(void)
{
}
//RECONNECT_TO_DATABASE01
BOOL MyDB::RECONNECT_TO_DATABASE01(void)
{
	if (mDB01.IsConnected()) {
		return TRUE;
	}

	if (!mDB01.Reconnect()) {
		GameLogger()->QuitLog("![%s] : reconnect failed\n", __FUNCTION__);
		return FALSE;
	}

#ifdef __TK__
	if (mDB01.exec_query("SET character SET latin5;", CMySQL::CLEAR) != 0) {
		GameLogger()->GameLog2("[%s] DB character false(%s)! \n", __FUNCTION__, mDB01.get_error_msg().c_str());
		return FALSE;
	}
#endif
	GameLogger()->QuitLog("![%s] : reconnected\n", __FUNCTION__);

	return TRUE;
}
//INIT
BOOL MyDB::Init(void)
{
	if (mSERVER_INFO.mCheckTestServer == 1) {
		return TRUE;
	}

	if (!mDB01.connect(mSERVER_INFO.mDB_1_IP, mSERVER_INFO.mDB_1_PORT
		, mSERVER_INFO.mDB_1_Name, mSERVER_INFO.mDB_1_ID, mSERVER_INFO.mDB_1_PASSWORD)) {
		GameLogger()->QuitLog("[%s] DB connect false(%s)! \n", __FUNCTION__, mDB01.get_error_msg().c_str());
		return FALSE;
	}
#ifdef __TK__
	if (mDB01.exec_query("SET character SET latin5;", CMySQL::CLEAR) != 0) {
		GameLogger()->GameLog2("[%s] DB character false(%s)! \n", __FUNCTION__, mDB01.get_error_msg().c_str());
		return FALSE;
	}
#endif

	return TRUE;
}
//FREE
void MyDB::Free(void)
{
	if (mSERVER_INFO.mCheckTestServer == 1) {
		return;
	}
}
//DB_PROCESS_01
BOOL MyDB::DB_PROCESS_01(char* tLogData)
{
	char* sc_ptr = NULL;
	char szTableName[64];
	char szNewQuery[1024];
	::memset(szTableName, 0, 64);
	::memset(szNewQuery, 0, 1024);
	GameLogger()->QuitLog("DB YAZ \n");
	if (mSERVER_INFO.mCheckTestServer == 1) {
		return TRUE;
	}

	sc_ptr = ::strstr(tLogData, "t_log_");
	::snprintf(szTableName, 23, "%s", sc_ptr);

	if (!CHECK_TABLE(szTableName)) {
		GameLogger()->QuitLog("![%s] Table check fail(%s, %s)\n"
			, __FUNCTION__, szTableName, tLogData);

		return FALSE;
	}

	if (!RECONNECT_TO_DATABASE01()) {
		GameLogger()->QuitLog("![%s] DB reconnect fail(%s, %s)\n"
			, __FUNCTION__, szTableName, tLogData);
		return FALSE;
	}

	sc_ptr = NULL;
	sc_ptr = ::strchr(tLogData, '(') + 1;

	if (::strstr(szTableName, "itemlog")) {
		snprintf(szNewQuery, 1024,
			"INSERT INTO %s (islandNumber, indate_kor, UserNo "
			"	, GameID, Item_Code, LogTime, PostMoney01 "
			"	, PostMoney02, BuyMoney01, BuyMoney02, ZoneNumber "
			"	, WorldNumber, Class, GameLevel) "
			"	VALUES (%d, ADDTIME(UTC_TIMESTAMP(), '09:00:00'), %s",
			szTableName, mSERVER_INFO.mWorldNumber, sc_ptr);
	}
	else {
		//snprintf(szNewQuery, 1024
		//	, "INSERT INTO %s VALUES (%d, ADDTIME(UTC_TIMESTAMP(), '09:00:00'), %s"
		//	, szTableName, mSERVER_INFO.mWorldNumber, sc_ptr);
	}

	if (mDB01.exec_query(szNewQuery, CMySQL::CLEAR) != 0) {
		GameLogger()->GameLog(3, "![%s] DB excute fail(%s, %s)\n"
			, __FUNCTION__, szTableName, szNewQuery);
		return FALSE;
	}
	return TRUE;
}

BOOL MyDB::CHECK_TABLE(const char* table_name)
{
	MYSQL_ROW row;
	int row_num = 0;
	MYSQL_RES* res = NULL;
	char szQuery[MAX_SIZE_OF_QUERY];
	::memset(szQuery, 0, MAX_SIZE_OF_QUERY);

	if (mSERVER_INFO.mCheckTestServer == 1) {
		return true;
	}

	::snprintf(szQuery, MAX_SIZE_OF_QUERY,
		"SELECT COUNT(TABLE_NAME) as cnt "
		"FROM information_schema.TABLES "
		"WHERE TABLE_NAME = '%s' AND TABLE_SCHEMA = '%s'", table_name, mSERVER_INFO.mDB_1_Name);

	if (!RECONNECT_TO_DATABASE01()) {
		return false;
	}

	if (mDB01.exec_query(szQuery) != 0) {
		GameLogger()->GameLog(3, "![%s] Query excute fail(%s)\n", __FUNCTION__, szQuery);
		return false;
	}

	res = mDB01.get_res();
	if (res == NULL) {
		return false;
	}
	while (row = mysql_fetch_row(res)) {
		row_num = ::atoi(row[0]);
	}
	mDB01.clear_res();

	if (row_num == 0) {
		::memset(szQuery, 0, MAX_SIZE_OF_QUERY);
		if (::strstr(table_name, "t_log_gamelog")) {
#ifdef __TK__
			::snprintf(szQuery, MAX_SIZE_OF_QUERY,
				"Create Table %s( "
				"	islandNumber int(11) NOT NULL, "
				"	countryCode varchar(2)  NOT NULL, "
				"	indate_kor datetime NOT NULL, "
				"	UserNo varchar(%d) collate latin1_bin NOT NULL,"
				"	GameID varchar(%d) CHARACTER SET latin5 COLLATE latin5_turkish_ci NOT NULL, "
				"	ZoneNumber int NOT NULL, "
				"	WorldNumber int NOT NULL, "
				"	UserIp varchar(15) NOT NULL, "
				"	LogType int Not NULL DEFAULT '0', "
				"	LoginTime datetime NOt NULL, "
				"	GameTime int NOT NULL DEFAULt '0', "
				"	LV int NOt NULL DEFAULT '0', "
				"	EXP int NOt NULL DEFAULT '0', "
				"	WIN int NOt NULL DEFAULT '0', "
				"	LOSE int NOt NULL DEFAULT '0', "
				"	SCORE int NOt NULL DEFAULT '0', "
				"	POINT int NOt NULL DEFAULT '0', "
				"	PCBANG int NOt NULL DEFAULT '0', "
				"	KEY LoginTime (LoginTime) "
				") Engine=MyISAM DEFAULT Charset=latin1 COLLATE=latin1_bin; "
				, table_name, MAX_USER_ID_LENGTH, MAX_AVATAR_NAME_LENGTH);
#else
			::snprintf(szQuery, MAX_SIZE_OF_QUERY,
				"Create Table %s( "
				"	UserNo varchar(%d) collate latin1_bin NOT NULL, "
				"	GameID varchar(%d) collate latin1_bin NOT NULL, "
				"	ZoneNumber int NOT NULL, "
				"	WorldNumber int NOT NULL, "
				"	UserIp varchar(15) NOT NULL, "
				"	LogType int Not NULL DEFAULT '0', "
				"	LoginTime datetime NOt NULL, "
				"	GameTime int NOT NULL DEFAULt '0', "
				"	LV int NOt NULL DEFAULT '0', "
				"	EXP int NOt NULL DEFAULT '0', "
				"	WIN int NOt NULL DEFAULT '0', "
				"	LOSE int NOt NULL DEFAULT '0', "
				"	SCORE int NOt NULL DEFAULT '0', "
				"	POINT int NOt NULL DEFAULT '0', "
				"	KEY LoginTime (LoginTime) "
				") Engine=MyISAM DEFAULT Charset=latin1 COLLATE=latin1_bin; "
				, table_name, MAX_USER_ID_LENGTH, MAX_AVATAR_NAME_LENGTH);
#endif
		}
		else if (::strstr(table_name, "t_log_itemlog")) {
#ifdef __TK__
			::snprintf(szQuery, MAX_SIZE_OF_QUERY,
				"CREATE Table %s( "
				"	islandNumber int(11) NOT NULL, "
				"	countryCode varchar(2)  NOT NULL, "
				"	indate_kor datetime NOT NULL, "
				"	Idx int NOt NULL auto_increment, "
				"	UserNo varchar(%d) collate latin1_bin NOT NULL,"
				"	GameID varchar(%d) CHARACTER SET latin5 COLLATE latin5_turkish_ci NOT NULL, "
				"	Item_Code int NOt NULL DEFAULT '0', "
				"	LogTime datetime NOt NULL, "
				"	PostMoney01 int NOt NULL DEFAULT '0', "
				"	PostMoney02 int NOt NULL DEFAULT '0', "
				"	BuyMoney01 int NOt NULL DEFAULT '0', "
				"	BuyMoney02 int NOt NULL DEFAULT '0', "
				"	ZoneNumber int NOt NULL DEFAULT '0', "
				"	WorldNumber int NOt NULL DEFAULT '0', "
				"	Class int NOt NULL DEFAULT '0', "
				"	GameLevel int NOt NULL DEFAULT '0', "
				"	PRIMARY KEY (Idx), "
				"	UNIQUE KEY Idx (Idx), "
				"	KEY LogTime (LogTime) "
				") Engine=MyISAM DEFAULT Charset=latin1 COLLATE=latin1_bin; "
				, table_name, MAX_USER_ID_LENGTH, MAX_AVATAR_NAME_LENGTH);
#else
			::snprintf(szQuery, MAX_SIZE_OF_QUERY,
				"CREATE Table %s( "
				"	islandNumber int(11) NOT NULL, "
				"	indate_kor datetime NOT NULL, "
				"	Idx int NOt NULL auto_increment, "
				"	UserNo varchar(%d) collate latin1_bin NOT NULL, "
				"	GameID varchar(%d) CHARACTER SET latin5 COLLATE latin5_turkish_ci NOT NULL,"
				"	Item_Code int NOt NULL DEFAULT '0', "
				"	LogTime datetime NOt NULL, "
				"	PostMoney01 int NOt NULL DEFAULT '0', "
				"	PostMoney02 int NOt NULL DEFAULT '0', "
				"	BuyMoney01 int NOt NULL DEFAULT '0', "
				"	BuyMoney02 int NOt NULL DEFAULT '0', "
				"	ZoneNumber int NOt NULL DEFAULT '0', "
				"	WorldNumber int NOt NULL DEFAULT '0', "
				"	Class int NOt NULL DEFAULT '0', "
				"	GameLevel int NOt NULL DEFAULT '0', "
				"	PRIMARY KEY (Idx), "
				"	UNIQUE KEY Idx (Idx), "
				"	KEY LogTime (LogTime) "
				") Engine=MyISAM DEFAULT Charset=latin1 COLLATE=latin1_bin; "
				, table_name, MAX_USER_ID_LENGTH, MAX_AVATAR_NAME_LENGTH);
#endif
		}
		else {
			return false;
		}

		GameLogger()->Log("szQuery : %d\n", szQuery);

		if (!RECONNECT_TO_DATABASE01()) {
			return false;
		}

		if (mDB01.exec_query(szQuery, CMySQL::CLEAR) != 0) {
			GameLogger()->GameLog(3,"![%s] Query excute fail(%s)\n", __FUNCTION__, szQuery);
			return false;
		}
	}

	return true;
}
//-------------------------------------------------------------------------------------------------

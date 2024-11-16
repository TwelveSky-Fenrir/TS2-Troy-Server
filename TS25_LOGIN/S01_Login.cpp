#include "Shengming.h"

SERVER_INFO mSERVER_INFO;

BOOL WINAPI QuitOnExit(DWORD fdwCtrlType)
{
	switch (fdwCtrlType)
	{
	case CTRL_CLOSE_EVENT:
		SendMessageA(mSERVER_INFO.mWindow, WM_DESTROY, 0, 0);
		return TRUE;
	}
}

int main(int argc, char* argv[])
{
	int tResult;

	SetUnhandledExceptionFilter(unhandledExceptionHandler);
	system("color B");
	if (!ReadServerInfo())
	{
		__LogMgr()->Log("Error ReadServerinfo");
	}

	char szClassName[] = "MainWClass";
	WNDCLASSEX wndclass;
	wndclass = { sizeof(WNDCLASSEX), 0, WindowProc, 0, 0, NULL, 0, 0, 0, 0, szClassName, 0 };
	RegisterClassEx(&wndclass);
	mSERVER_INFO.mWindow = CreateWindowEx(0, szClassName, szClassName, WS_DISABLED, 0, 0, 0, 0, HWND_DESKTOP, NULL, NULL, NULL);
	SetConsoleCtrlHandler(QuitOnExit, TRUE);
	mSERVER.ConsoleTitle();
	if(mSERVER_INFO.mWindow == NULL)
	{
		::MessageBox(NULL,"Error Creating Window","error",MB_OK);
		return -1;
	}
	if(!mSERVER.Init(&tResult))
	{
		__LogMgr()->Log("[Error::mSERVER.Init()]-(%d)", tResult);
		return 0;
	}
	__LogMgr()->Log("[MyServer::Init] --> Login Running!");

	SetTimer(NULL, ID_TIMER, 100, (TIMERPROC)TimerProc);

	while (::GetMessage(&mSERVER_INFO.msg, NULL, 0, 0))
	{
		TranslateMessage(&mSERVER_INFO.msg);
		DispatchMessage(&mSERVER_INFO.msg);
	}

	return mSERVER_INFO.msg.wParam;
}



LRESULT CALLBACK WindowProc(HWND hWnd,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_NETWORK_MESSAGE_1 :
		mSERVER.PROCESS_FOR_NETWORK( hWnd, wParam, lParam );
		return 0;
	case WM_TIMER :
		//mSERVER.PROCESS_FOR_TIMER();
		return 0;
	case WM_DESTROY :
		mSERVER.Free();
		PostQuitMessage( 0 );
		return 0;
	}
	return DefWindowProc( hWnd,	uMsg, wParam,lParam);

}

BOOL ReadServerInfo(void)
{
	char TempString[100];

	// Server Name
	GetPrivateProfileStringA("LOGININFO", "mServerName", "", mSERVER_INFO.mServerName, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		__LogMgr()->Log("Login ServerName Error");
		return FALSE;
	}

	// Server Port
	GetPrivateProfileStringA("LOGININFO", "mServerPort", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mServerPort = atoi(TempString);
	if (mSERVER_INFO.mServerPort < 1 || mSERVER_INFO.mServerPort > 65535)
	{
		__LogMgr()->Log("Login Port Error");
		return FALSE;
	}

	// Server Version
	GetPrivateProfileStringA("LOGININFO", "mServerVersion", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mServerVersion = atoi(TempString);
	if (mSERVER_INFO.mServerVersion < 1 || mSERVER_INFO.mServerVersion > 99999)
	{
		__LogMgr()->Log("Login Version Error");
		return FALSE;
	}

	// Island Number
	GetPrivateProfileStringA("LOGININFO", "mIslandNum", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mIslandNum = atoi(TempString);
	if (mSERVER_INFO.mIslandNum < 1 || mSERVER_INFO.mIslandNum > 99999)
	{
		__LogMgr()->Log("Login Island Number Error");
		return FALSE;
	}

	// Partition Num
	GetPrivateProfileStringA("LOGININFO", "mPartitionNum", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mPartitionNum = atoi(TempString);
	if (mSERVER_INFO.mPartitionNum < 1 || mSERVER_INFO.mPartitionNum > 99999)
	{
		__LogMgr()->Log("Login Partition Num Error");
		return FALSE;
	}

	// mIyoyoAPNum
	GetPrivateProfileStringA("LOGININFO", "mIyoyoAPNum", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mIyoyoAPNum = atoi(TempString);
	if (mSERVER_INFO.mIyoyoAPNum < 1 || mSERVER_INFO.mIyoyoAPNum > 99999)
	{
		__LogMgr()->Log("Login mIyoyoAPNum Error");
		return FALSE;
	}

	// mWorldNumber
	GetPrivateProfileStringA("LOGININFO", "mWorldNumber", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mWorldNumber = atoi(TempString);
	if (mSERVER_INFO.mWorldNumber < 1 || mSERVER_INFO.mWorldNumber > 99999)
	{
		__LogMgr()->Log("Login mWorldNumber Error");
		return FALSE;
	}

	// mDB_1_IP
	GetPrivateProfileStringA("LOGININFO", "mDB_1_IP", "", mSERVER_INFO.mDB_1_IP, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_IP, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_IP Error");
		return FALSE;
	}

	// mDB_1_PORT
	GetPrivateProfileStringA("LOGININFO", "mDB_1_PORT", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mDB_1_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_1_PORT < 1 || mSERVER_INFO.mDB_1_PORT > 99999)
	{
		__LogMgr()->Log("Login mDB_1_PORT Error");
		return FALSE;
	}

	// mDB_1_ID
	GetPrivateProfileStringA("LOGININFO", "mDB_1_ID", "", mSERVER_INFO.mDB_1_ID, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_ID, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_ID Error");
		return FALSE;
	}

	// mDB_1_PASSWORD
	GetPrivateProfileStringA("LOGININFO", "mDB_1_PASSWORD", "", mSERVER_INFO.mDB_1_PASSWORD, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_PASSWORD Error");
		return FALSE;
	}

	// mDB_1_Table01
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table01", "", mSERVER_INFO.mDB_1_Table01, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table01, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table01 Error");
		return FALSE;
	}

	// mDB_1_Table02
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table02", "", mSERVER_INFO.mDB_1_Table02, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table02, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table02 Error");
		return FALSE;
	}

	// mDB_1_Table03
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table03", "", mSERVER_INFO.mDB_1_Table03, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table03, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table03 Error");
		return FALSE;
	}

	// mDB_1_Table04
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table04", "", mSERVER_INFO.mDB_1_Table04, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table04, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table04 Error");
		return FALSE;
	}

	// mDB_1_Table05
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table05", "", mSERVER_INFO.mDB_1_Table05, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table05, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table05 Error");
		return FALSE;
	}

	// mDB_1_Table06
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table06", "", mSERVER_INFO.mDB_1_Table06, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table06, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table06 Error");
		return FALSE;
	}

	// mDB_1_Table07
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table07", "", mSERVER_INFO.mDB_1_Table07, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table07, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table07 Error");
		return FALSE;
	}

	// mDB_1_Table08
	GetPrivateProfileStringA("LOGININFO", "mDB_1_Table08", "", mSERVER_INFO.mDB_1_Table08, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table08, "") == 0)
	{
		__LogMgr()->Log("Login mDB_1_Table08 Error");
		return FALSE;
	}

	// mDB_2_IP
	GetPrivateProfileStringA("LOGININFO", "mDB_2_IP", "", mSERVER_INFO.mDB_2_IP, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_IP, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_IP Error");
		return FALSE;
	}

	// mDB_2_PORT
	GetPrivateProfileStringA("LOGININFO", "mDB_2_PORT", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mDB_2_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_2_PORT < 1 || mSERVER_INFO.mDB_2_PORT > 99999)
	{
		__LogMgr()->Log("Login mDB_2_PORT Error");
		return FALSE;
	}

	// mDB_2_ID
	GetPrivateProfileStringA("LOGININFO", "mDB_2_ID", "", mSERVER_INFO.mDB_2_ID, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_ID, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_ID Error");
		return FALSE;
	}

	// mDB_2_PASSWORD
	GetPrivateProfileStringA("LOGININFO", "mDB_2_PASSWORD", "", mSERVER_INFO.mDB_2_PASSWORD, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_PASSWORD Error");
		return FALSE;
	}

	// mDB_2_Table01
	GetPrivateProfileStringA("LOGININFO", "mDB_2_Table01", "", mSERVER_INFO.mDB_2_Table01, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table01, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_Table01 Error");
		return FALSE;
	}

	// mDB_2_Table02
	GetPrivateProfileStringA("LOGININFO", "mDB_2_Table02", "", mSERVER_INFO.mDB_2_Table02, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table02, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_Table02 Error");
		return FALSE;
	}

	// mDB_2_Table03
	GetPrivateProfileStringA("LOGININFO", "mDB_2_Table03", "", mSERVER_INFO.mDB_2_Table03, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table03, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_Table03 Error");
		return FALSE;
	}

	// mDB_2_Table04
	GetPrivateProfileStringA("LOGININFO", "mDB_2_Table04", "", mSERVER_INFO.mDB_2_Table04, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table04, "") == 0)
	{
		__LogMgr()->Log("Login mDB_2_Table04 Error");
		return FALSE;
	}
	
	// mUpperServer_1_IP
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_1_IP", "", mSERVER_INFO.mUpperServer_1_IP, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mUpperServer_1_IP, "") == 0)
	{
		__LogMgr()->Log("Login mUpperServer_1_IP Error");
		return FALSE;
	}

	// mUpperServer_1_Port
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_1_Port", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mUpperServer_1_Port = atoi(TempString);
	if (mSERVER_INFO.mUpperServer_1_Port < 1 || mSERVER_INFO.mUpperServer_1_Port > 99999)
	{
		__LogMgr()->Log("Login mUpperServer_1_Port Error");
		return FALSE;
	}

	// mUpperServer_2_IP
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_2_IP", "", mSERVER_INFO.mUpperServer_2_IP, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mUpperServer_2_IP, "") == 0)
	{
		__LogMgr()->Log("Login mUpperServer_2_IP Error");
		return FALSE;
	}

	// mUpperServer_2_Port
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_2_Port", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mUpperServer_2_Port = atoi(TempString);
	if (mSERVER_INFO.mUpperServer_2_Port < 1 || mSERVER_INFO.mUpperServer_2_Port > 99999)
	{
		__LogMgr()->Log("Login mUpperServer_2_Port Error");
		return FALSE;
	}

	// mUpperServer_3_IP
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_3_IP", "", mSERVER_INFO.mUpperServer_3_IP, 100, "CONFIG\\LoginInfo.ini");
	if (strcmp(mSERVER_INFO.mUpperServer_3_IP, "") == 0)
	{
		__LogMgr()->Log("Login mUpperServer_3_IP Error");
		return FALSE;
	}

	// mUpperServer_3_Port
	GetPrivateProfileStringA("LOGININFO", "mUpperServer_3_Port", "", TempString, 100, "CONFIG\\LoginInfo.ini");
	mSERVER_INFO.mUpperServer_3_Port = atoi(TempString);
	if (mSERVER_INFO.mUpperServer_3_Port < 1 || mSERVER_INFO.mUpperServer_3_Port > 99999)
	{
		__LogMgr()->Log("Login mUpperServer_3_Port Error");
		return FALSE;
	}
}

//BOOL load_config(void) 
//{
//	HANDLE hFile = NULL;
//	char tempString01[100];
//	hFile = CreateFile( "CONFIG\\LOGIN_SERVER_INFO.TXT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
//	if( hFile == INVALID_HANDLE_VALUE )
//	{
//		return FALSE;
//	}
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.svr_name_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_worker_process = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_startup_worker_thread = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_min_spare_worker_thread = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_max_spare_worker_thread = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_max_allowed_worker_thread = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_tmp_spare_worker_thread_to = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.to_read = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.listen_port = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.sock_sndbuf = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.sock_rcvbuf = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_db_maintenance_time = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_proc_maintenance_time = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.tno_proc_maintenance_rc = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db_name_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db_acct_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db_acct_passwd_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db_host_addr_str_obj = tempString01;
//	strcpy( mSERVER_INFO.mDB_1_IP[0], tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_IP[1], tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db_host_port = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db2_name_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db2_acct_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db2_acct_passwd_str_obj = tempString01;
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db2_host_addr_str_obj = tempString01;
//	strcpy( mSERVER_INFO.mDB_2_IP[0], tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_IP[1], tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	g_env.db2_host_port = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mIslandNum = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mPartitionNum = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mWorldNumber = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mServerVersion = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mIyoyoAPNum = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table01, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table02, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table03, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table04, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table05, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table06, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table07, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table08, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_Table01, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_Table02, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_Table03, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_Table04, tempString01 );
//
//	strcpy( mSERVER_INFO.mDB_1_ID, g_env.db_acct_str_obj.c_str() );
//
//	strcpy( mSERVER_INFO.mDB_1_PASSWORD, g_env.db_acct_passwd_str_obj.c_str() );
//
//
//	strcpy( mSERVER_INFO.mDB_2_ID, g_env.db2_acct_str_obj.c_str() );
//	strcpy( mSERVER_INFO.mDB_2_PASSWORD, g_env.db2_acct_passwd_str_obj.c_str() );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mUpperServer_1_IP,tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mUpperServer_1_Port = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mUpperServer_2_IP,tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mUpperServer_2_Port = ::atoi(tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy(mSERVER_INFO.mUpperServer_3_IP, tempString01);
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mUpperServer_3_Port = ::atoi(tempString01);
//	CloseHandle( hFile );
//	return TRUE;
//
//}

BOOL GetOneValueFromFile( HANDLE hFile, char *tBuffer, int tBufferSize )
{
	int index01;
	DWORD nReadByte;
	BOOL tCheckSaveState;
	char tData;

	index01 = 0;
	tCheckSaveState = FALSE;
	while( TRUE )
	{
		if( !ReadFile( hFile, &tData, 1, &nReadByte, NULL ) )
		{
			return FALSE;
		}
		if( nReadByte != 1 )
		{
			return FALSE;
		}
		if( !tCheckSaveState )
		{
			if( tData == '[' )
			{
				tCheckSaveState = TRUE;
			}
		}
		else
		{
			if( tData == ']' )
			{
				tBuffer[index01] = '\0';
				break;
			}
			else
			{
				if( index01 < ( tBufferSize - 1 ) )
				{
					tBuffer[index01] = tData;
					index01++;
				}
				else
				{
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}


VOID CALLBACK TimerProc(HWND hwnd, UINT message, UINT iTimerID, DWORD dwTimer)
{
	int index01;
	DWORD tPresentTime;

	tPresentTime = GetTickCount();
	for (index01 = 0; index01 < MAX_USER_NUM; index01++)
	{
		if (!mUSER[index01].mCheckConnectState)
		{
			continue;
		}
		if ((tPresentTime - mUSER[index01].mUsedTime) > 2000)
		{
			if (strcmp(mUSER[index01].uID, "") == 0) // Prevent Locking client due to ddos active connections
			{
				mUSER[index01].Quit(__FILE__, __FUNCTION__, __LINE__);
				continue;
			}
		}
		if ((tPresentTime - mUSER[index01].mUsedTime) > 60000)
		{
			mUSER[index01].Quit(__FILE__, __FUNCTION__, __LINE__);
			continue;
		}
		if (!mUSER[index01].mCheckValidState)
		{
			continue;
		}
		if ((tPresentTime - mUSER[index01].mRegisterTime) > 180000)
		{
			if (mUSER[index01].mMoveZoneResult == 0)
			{
				mPLAYUSER_COM.U_REGISTER_USER_FOR_LOGIN_2_SEND(mUSER[index01].mPlayUserIndex, &mUSER[index01].uID[0]);
				if (mPLAYUSER_COM.mRecv_Result != 0)
				{
					mUSER[index01].Quit(__FILE__, __FUNCTION__, __LINE__);
					continue;
				}
				mUSER[index01].mRegisterTime = tPresentTime;
			}
		}
	}

	mPLAYUSER_COM.U_LOGIN_OK_FOR_PLAYUSER_SEND();
	mDB.DB_PROCESS_01();
	if (mGAME.mMaxPlayerNum > 0)
	{
		mPLAYUSER_COM.U_GET_PRESENT_USER_NUM_FOR_LOGIN_SEND();
		mGAME.mPresentPlayerNum = mPLAYUSER_COM.mRecv_PresentUserNum;
	}
}
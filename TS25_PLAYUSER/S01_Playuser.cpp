#include "Shengming.h"

SERVER_INFO mSERVER_INFO;

int _tmain(int argc, _TCHAR* argv[])
{
	int tResult;

	SetUnhandledExceptionFilter(unhandledExceptionHandler);
	system("color B");
	char szClassName[] = "MainWClass";
	WNDCLASSEX wndclass;
	wndclass = { sizeof(WNDCLASSEX), 0, WindowProc, 0, 0, NULL, 0, 0, 0, 0, szClassName, 0 };
	RegisterClassEx(&wndclass);
	mSERVER_INFO.mWindow = CreateWindowEx(0, szClassName, szClassName, WS_DISABLED, 0, 0, 0, 0, HWND_DESKTOP, NULL, NULL, NULL);
	if(mSERVER_INFO.mWindow == NULL)
	{
		__LogMgr()->Log("Error Creating Window");
		return -1;
	}
	if (!ReadServerInfo())
	{
		__LogMgr()->Log("ERROR READSERVERINFO");
	}
 	if( !mSERVER.Init( &tResult) )
	{
		__LogMgr()->Log("Error mServerINIT[%d]", tResult);
	}
	__LogMgr()->Log("[MyServer::Init] --> Playuser Running!");
	HACCEL hAccelTable = LoadAccelerators(NULL, "");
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
		mSERVER.PROCESS_FOR_TIMER();
		return 0;
	case WM_DESTROY :
		PostQuitMessage( 0 );
		return 0;
	}
	return DefWindowProc( hWnd,	uMsg, wParam,lParam);

}

BOOL ReadServerInfo(void)
{
	char TempString[100];

	// Server Name
	GetPrivateProfileStringA("PLAYUSERINFO", "mServerName", "", mSERVER_INFO.mServerName, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		__LogMgr()->Log("Playuser ServerName Error");
		return FALSE;
	}

	// Server Port
	GetPrivateProfileStringA("PLAYUSERINFO", "mServerPort", "", TempString, 100, "CONFIG\\PlayuserInfo.ini");
	mSERVER_INFO.mServerPort = atoi(TempString);
	if (mSERVER_INFO.mServerPort < 1 || mSERVER_INFO.mServerPort > 65535)
	{
		__LogMgr()->Log("Playuser ServerPort Error");
		return FALSE;
	}

	// World Number
	GetPrivateProfileStringA("PLAYUSERINFO", "mWorldNumber", "", TempString, 100, "CONFIG\\PlayuserInfo.ini");
	mSERVER_INFO.mWorldNumber = atoi(TempString);
	if (mSERVER_INFO.mWorldNumber < 1 || mSERVER_INFO.mWorldNumber > 999)
	{
		__LogMgr()->Log("Playuser mWorldNumber Error");
		return FALSE;
	}

	// mDB_1_IP
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_IP", "", mSERVER_INFO.mDB_1_IP, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_IP, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_IP Error");
		return FALSE;
	}

	// mDB_1_Port
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_PORT", "", TempString, 100, "CONFIG\\PlayuserInfo.ini");
	mSERVER_INFO.mDB_1_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_1_PORT < 1 || mSERVER_INFO.mDB_1_PORT > 65535)
	{
		__LogMgr()->Log("Playuser mDB_1_PORT Error");
		return FALSE;
	}

	// mDB_1_ID
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_ID", "", mSERVER_INFO.mDB_1_ID, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_ID, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_ID Error");
		return FALSE;
	}

	// mDB_1_PASSWORD
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_PASSWORD", "", mSERVER_INFO.mDB_1_PASSWORD, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_PASSWORD Error");
		return FALSE;
	}

	// mDB_1_Table01
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table01", "", mSERVER_INFO.mDB_1_Table01, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table01, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table01 Error");
		return FALSE;
	}

	// mDB_1_Table02
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table02", "", mSERVER_INFO.mDB_1_Table02, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table02, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table02 Error");
		return FALSE;
	}

	// mDB_1_Table03
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table03", "", mSERVER_INFO.mDB_1_Table03, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table03, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table03 Error");
		return FALSE;
	}

	// mDB_1_Table04
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table04", "", mSERVER_INFO.mDB_1_Table04, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table04, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table04 Error");
		return FALSE;
	}

	// mDB_1_Table05
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table05", "", mSERVER_INFO.mDB_1_Table05, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table05, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table05 Error");
		return FALSE;
	}

	// mDB_1_Table06
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table06", "", mSERVER_INFO.mDB_1_Table06, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table06, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table06 Error");
		return FALSE;
	}

	// mDB_1_Table07
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table07", "", mSERVER_INFO.mDB_1_Table07, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table07, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table07 Error");
		return FALSE;
	}

	// mDB_1_Table08
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table08", "", mSERVER_INFO.mDB_1_Table08, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table08, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table08 Error");
		return FALSE;
	}

	// mDB_1_Table09
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table09", "", mSERVER_INFO.mDB_1_Table09, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table09, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table09 Error");
		return FALSE;
	}

	// mDB_1_Table10
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_1_Table10", "", mSERVER_INFO.mDB_1_Table10, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table10, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_1_Table10 Error");
		return FALSE;
	}

	// mDB_2_IP
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_IP", "", mSERVER_INFO.mDB_2_IP, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_IP, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_IP Error");
		return FALSE;
	}

	// mDB_2_PORT
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_PORT", "", TempString, 100, "CONFIG\\PlayuserInfo.ini");
	mSERVER_INFO.mDB_2_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_2_PORT < 1 || mSERVER_INFO.mDB_2_PORT > 65535)
	{
		__LogMgr()->Log("Playuser mDB_2_PORT Error");
		return FALSE;
	}

	// mDB_2_ID
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_ID", "", mSERVER_INFO.mDB_2_ID, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_ID, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_ID Error");
		return FALSE;
	}

	// mDB_2_PASSWORD
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_PASSWORD", "", mSERVER_INFO.mDB_2_PASSWORD, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_PASSWORD Error");
		return FALSE;
	}

	// mDB_2_Table01
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_Table01", "", mSERVER_INFO.mDB_2_Table01, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table01, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_Table01 Error");
		return FALSE;
	}

	// mDB_2_Table02
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_Table02", "", mSERVER_INFO.mDB_2_Table02, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table02, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_Table02 Error");
		return FALSE;
	}

	// mDB_2_Table03
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_Table03", "", mSERVER_INFO.mDB_2_Table03, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table03, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_Table03 Error");
		return FALSE;
	}

	// mDB_2_Table04
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_2_Table04", "", mSERVER_INFO.mDB_2_Table04, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table04, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_Table04 Error");
		return FALSE;
	}

	// mDB_3_IP
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_3_IP", "", mSERVER_INFO.mDB_3_IP, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_3_IP, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_2_PASSWORD Error");
		return FALSE;
	}

	// mDB_3_PORT
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_3_PORT", "", TempString, 100, "CONFIG\\PlayuserInfo.ini");
	mSERVER_INFO.mDB_3_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_3_PORT < 1 || mSERVER_INFO.mDB_3_PORT > 65535)
	{
		__LogMgr()->Log("Playuser mDB_3_PORT Error");
		return FALSE;
	}

	// mDB_3_ID
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_3_ID", "", mSERVER_INFO.mDB_3_ID, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_3_ID, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_3_ID Error");
		return FALSE;
	}

	// mDB_3_PASSWORD
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_3_IP", "", mSERVER_INFO.mDB_3_PASSWORD, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_3_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_3_PASSWORD Error");
		return FALSE;
	}

	// mDB_3_Table01
	GetPrivateProfileStringA("PLAYUSERINFO", "mDB_3_Table01", "", mSERVER_INFO.mDB_3_Table01, 100, "CONFIG\\PlayuserInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_3_Table01, "") == 0)
	{
		__LogMgr()->Log("Playuser mDB_3_Table01 Error");
		return FALSE;
	}
}

//BOOL ReadServerInfo( void )
//{
//	HANDLE hFile;
//	char tempString01[100];
//
//	hFile = CreateFile( "CONFIG\\CHAR_SERVER_INFO.TXT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
//	if( hFile == INVALID_HANDLE_VALUE )
//	{
//		return FALSE;
//	}
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mServerName, tempString01 );
//	if( strcmp( mSERVER_INFO.mServerName, "" ) == 0 )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mServerPort = atoi( tempString01 );
//	if( ( mSERVER_INFO.mServerPort < 10000 ) || ( mSERVER_INFO.mServerPort > 99999 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mWorldNumber = atoi( tempString01 );
//	if( ( mSERVER_INFO.mWorldNumber < 1 ) || ( mSERVER_INFO.mWorldNumber > 999 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_IP, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mDB_1_PORT = atoi( tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_ID, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_PASSWORD, tempString01 );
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
//	strcpy( mSERVER_INFO.mDB_1_Table09, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_1_Table10, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_IP, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mDB_2_PORT = atoi( tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_ID, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_2_PASSWORD, tempString01 );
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
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_3_IP, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mDB_3_PORT = atoi( tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_3_ID, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_3_PASSWORD, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB_3_Table01, tempString01 );
//	CloseHandle( hFile );
//	return TRUE;
//}
//GET_ONE_VALUE_FROM_FILE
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
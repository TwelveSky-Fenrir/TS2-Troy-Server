#include "Shengming.h"

SERVER_INFO mSERVER_INFO;

int main(int argc, char* argv[])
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
		::MessageBox(NULL,"Error Creating Window","error",MB_OK);
		return -1;
	}
	if( !ReadServerInfo() )
	{
		__LogMgr()->Log( "[Error::ReadServerInfo(%s)]", "SERVER");
	}
	mSERVER.ConsoleTitle();
	if(!mSERVER.Init(&tResult))
 	{
		__LogMgr()->Log("[Error::mSERVER.Init()]-(%d)", tResult);
 	}
	__LogMgr()->Log("[MyServer::Init] --> Extra Server Running!");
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

	// mServerName
	GetPrivateProfileStringA("EXTRAINFO", "mServerName", "", mSERVER_INFO.mServerName, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		__LogMgr()->Log("Extra ServerName Error");
		return FALSE;
	}

	// mServerPort
	GetPrivateProfileStringA("EXTRAINFO", "mServerPort", "", TempString, 100, "CONFIG\\ExtraInfo.ini");
	mSERVER_INFO.mServerPort = atoi(TempString);
	if (mSERVER_INFO.mServerPort < 1 || mSERVER_INFO.mServerPort > 99999)
	{
		__LogMgr()->Log("Extra mServerPort Error");
		return FALSE;
	}

	// mWorldNumber
	GetPrivateProfileStringA("EXTRAINFO", "mWorldNumber", "", TempString, 100, "CONFIG\\ExtraInfo.ini");
	mSERVER_INFO.mWorldNumber = atoi(TempString);
	if (mSERVER_INFO.mWorldNumber < 1 || mSERVER_INFO.mWorldNumber > 99999)
	{
		__LogMgr()->Log("Extra mWorldNumber Error");
		return FALSE;
	}

	// mUpperServer_1_IP
	GetPrivateProfileStringA("EXTRAINFO", "mUpperServer_1_IP", "", mSERVER_INFO.mUpperServer_1_IP, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mUpperServer_1_IP, "") == 0)
	{
		__LogMgr()->Log("Extra mUpperServer_1_IP Error");
		return FALSE;
	}

	// mUpperServer_1_Port
	GetPrivateProfileStringA("EXTRAINFO", "mUpperServer_1_Port", "", TempString, 100, "CONFIG\\ExtraInfo.ini");
	mSERVER_INFO.mUpperServer_1_Port = atoi(TempString);
	if (mSERVER_INFO.mUpperServer_1_Port < 1 || mSERVER_INFO.mUpperServer_1_Port > 99999)
	{
		__LogMgr()->Log("Extra mUpperServer_1_Port Error");
		return FALSE;
	}

	// mDB_1_IP
	GetPrivateProfileStringA("EXTRAINFO", "mDB_1_IP", "", mSERVER_INFO.mDB_1_IP, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_IP, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_1_IP Error");
		return FALSE;
	}

	// mDB_1_PORT
	GetPrivateProfileStringA("EXTRAINFO", "mDB_1_PORT", "", TempString, 100, "CONFIG\\ExtraInfo.ini");
	mSERVER_INFO.mDB_1_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_1_PORT < 1 || mSERVER_INFO.mDB_1_PORT > 99999)
	{
		__LogMgr()->Log("Extra mDB_1_PORT Error");
		return FALSE;
	}

	// mDB_1_ID
	GetPrivateProfileStringA("EXTRAINFO", "mDB_1_ID", "", mSERVER_INFO.mDB_1_ID, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_ID, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_1_ID Error");
		return FALSE;
	}

	// mDB_1_PASSWORD
	GetPrivateProfileStringA("EXTRAINFO", "mDB_1_PASSWORD", "", mSERVER_INFO.mDB_1_PASSWORD, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_1_PASSWORD Error");
		return FALSE;
	}

	// mDB_1_Table01
	GetPrivateProfileStringA("EXTRAINFO", "mDB_1_Table01", "", mSERVER_INFO.mDB_1_Table01, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table01, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_1_Table01 Error");
		return FALSE;
	}

	// mDB_2_Table01
	GetPrivateProfileStringA("EXTRAINFO", "mDB_2_Table01", "", mSERVER_INFO.mDB_2_Table01, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table01, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_2_Table01 Error");
		return FALSE;
	}

	// mDB_2_Table02
	GetPrivateProfileStringA("EXTRAINFO", "mDB_2_Table02", "", mSERVER_INFO.mDB_2_Table02, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_2_Table02, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_2_Table02 Error");
		return FALSE;
	}

	// mDB_3_Table01
	GetPrivateProfileStringA("EXTRAINFO", "mDB_3_Table01", "", mSERVER_INFO.mDB_3_Table01, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_3_Table01, "") == 0)
	{
		__LogMgr()->Log("Extra mDB_3_Table01 Error");
		return FALSE;
	}

	// mDB2_1_IP
	GetPrivateProfileStringA("EXTRAINFO", "mDB2_1_IP", "", mSERVER_INFO.mDB2_1_IP, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB2_1_IP, "") == 0)
	{
		__LogMgr()->Log("Extra mDB2_1_IP Error");
		return FALSE;
	}

	// mDB2_1_PORT
	GetPrivateProfileStringA("EXTRAINFO", "mDB2_1_PORT", "", TempString, 100, "CONFIG\\ExtraInfo.ini");
	mSERVER_INFO.mDB2_1_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB2_1_PORT < 1 || mSERVER_INFO.mDB2_1_PORT > 99999)
	{
		__LogMgr()->Log("Extra mDB2_1_PORT Error");
		return FALSE;
	}

	// mDB2_1_ID
	GetPrivateProfileStringA("EXTRAINFO", "mDB2_1_ID", "", mSERVER_INFO.mDB2_1_ID, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB2_1_ID, "") == 0)
	{
		__LogMgr()->Log("Extra mDB2_1_ID Error");
		return FALSE;
	}

	// mDB2_1_PASSWORD
	GetPrivateProfileStringA("EXTRAINFO", "mDB2_1_PASSWORD", "", mSERVER_INFO.mDB2_1_PASSWORD, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB2_1_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Extra mDB2_1_PASSWORD Error");
		return FALSE;
	}

	// mDB2_1_Table01
	GetPrivateProfileStringA("EXTRAINFO", "mDB2_1_Table01", "", mSERVER_INFO.mDB2_1_Table01, 100, "CONFIG\\ExtraInfo.ini");
	if (strcmp(mSERVER_INFO.mDB2_1_Table01, "") == 0)
	{
		__LogMgr()->Log("Extra mDB2_1_Table01 Error");
		return FALSE;
	}
	return TRUE;
}


//BOOL ReadServerInfo( void )
//{
//	HANDLE hFile;
//	char tempString01[100];
//	hFile = CreateFile( "CONFIG\\EXTRA_SERVER_INFO.TXT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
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
//	strcpy( mSERVER_INFO.mUpperServer_1_IP, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mUpperServer_1_Port = atoi( tempString01 );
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
//	strcpy( mSERVER_INFO.mDB_3_Table01, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB2_1_IP, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	mSERVER_INFO.mDB2_1_PORT = atoi( tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB2_1_ID, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB2_1_PASSWORD, tempString01 );
//	if( !GetOneValueFromFile( hFile, &tempString01[0], 100 ) )
//	{
//		CloseHandle( hFile );
//		return FALSE;
//	}
//	strcpy( mSERVER_INFO.mDB2_1_Table01, tempString01 );
//	if( !CloseHandle( hFile ) )
//	{
//		return FALSE;
//	}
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
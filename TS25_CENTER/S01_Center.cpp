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
		MessageBoxA(NULL,"Error Creating Window","error",MB_OK);
		return -1;
	}
	if( !ReadServerInfo() )
	{
		__LogMgr()->Log( "[Error::ReadServerInfo(%s)]", "SERVER");
	}
	if(!mSERVER.Init(&tResult))
	{
		__LogMgr()->Log("[Error::mSERVER.Init()]-(%d)", tResult);
	}
	mSERVER.ConsoleTitle();
	__LogMgr()->Log("[MyServer::Init] --> Center Running!");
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
	GetPrivateProfileStringA("CENTERINFO", "mServerName", "", mSERVER_INFO.mServerName, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		__LogMgr()->Log("Center ServerName Error");
		return FALSE;
	}

	// mServerPort
	GetPrivateProfileStringA("CENTERINFO", "mServerPort", "", TempString, 100, "CONFIG\\CenterInfo.ini");
	mSERVER_INFO.mServerPort = atoi(TempString);
	if (mSERVER_INFO.mServerPort < 1 || mSERVER_INFO.mServerPort > 99999)
	{
		__LogMgr()->Log("Center mServerPort Error");
		return FALSE;
	}

	// mWorldNumber
	GetPrivateProfileStringA("CENTERINFO", "mWorldNumber", "", TempString, 100, "CONFIG\\CenterInfo.ini");
	mSERVER_INFO.mWorldNumber = atoi(TempString);
	if (mSERVER_INFO.mWorldNumber < 1 || mSERVER_INFO.mWorldNumber > 99999)
	{
		__LogMgr()->Log("Center mWorldNumber Error");
		return FALSE;
	}

	// mUpperServer_1_IP
	GetPrivateProfileStringA("CENTERINFO", "mUpperServer_1_IP", "", mSERVER_INFO.mUpperServer_1_IP, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mUpperServer_1_IP, "") == 0)
	{
		__LogMgr()->Log("Center mUpperServer_1_IP Error");
		return FALSE;
	}

	// mUpperServer_1_Port
	GetPrivateProfileStringA("CENTERINFO", "mUpperServer_1_Port", "", TempString, 100, "CONFIG\\CenterInfo.ini");
	mSERVER_INFO.mUpperServer_1_Port = atoi(TempString);
	if (mSERVER_INFO.mUpperServer_1_Port < 1 || mSERVER_INFO.mUpperServer_1_Port > 99999)
	{
		__LogMgr()->Log("Center mUpperServer_1_Port Error");
		return FALSE;
	}

	// mDB_1_IP
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_IP", "", mSERVER_INFO.mDB_1_IP, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_IP, "") == 0)
	{
		__LogMgr()->Log("Center mDB_1_IP Error");
		return FALSE;
	}

	// mDB_1_PORT
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_PORT", "", TempString, 100, "CONFIG\\CenterInfo.ini");
	mSERVER_INFO.mDB_1_PORT = atoi(TempString);
	if (mSERVER_INFO.mDB_1_PORT < 1 || mSERVER_INFO.mDB_1_PORT > 99999)
	{
		__LogMgr()->Log("Center mDB_1_PORT Error");
		return FALSE;
	}

	// mDB_1_ID
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_ID", "", mSERVER_INFO.mDB_1_ID, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_ID, "") == 0)
	{
		__LogMgr()->Log("Center mDB_1_ID Error");
		return FALSE;
	}

	// mDB_1_PASSWORD
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_PASSWORD", "", mSERVER_INFO.mDB_1_PASSWORD, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_PASSWORD, "") == 0)
	{
		__LogMgr()->Log("Center mDB_1_PASSWORD Error");
		return FALSE;
	}

	// mDB_1_Table01
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_Table01", "", mSERVER_INFO.mDB_1_Table01, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table01, "") == 0)
	{
		__LogMgr()->Log("Center mDB_1_Table01 Error");
		return FALSE;
	}

	// mDB_1_Table02
	GetPrivateProfileStringA("CENTERINFO", "mDB_1_Table02", "", mSERVER_INFO.mDB_1_Table02, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.mDB_1_Table02, "") == 0)
	{
		__LogMgr()->Log("Center mDB_1_Table02 Error");
		return FALSE;
	}

	// ServerIP
	GetPrivateProfileStringA("CENTERINFO", "ServerIP", "", mSERVER_INFO.ServerIP, 100, "CONFIG\\CenterInfo.ini");
	if (strcmp(mSERVER_INFO.ServerIP, "") == 0)
	{
		__LogMgr()->Log("Center ServerIP Error");
		return FALSE;
	}
}

//BOOL ReadServerInfo( void )
//{
//	HANDLE hFile;
//	char tempString01[100];
//
//	hFile = CreateFile( "CONFIG\\CENTER_SERVER_INFO.TXT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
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
//	strcpy( mSERVER_INFO.ServerIP, tempString01 );
//	if( !CloseHandle( hFile ) )
//	{
//		return FALSE;
//	}
//	return TRUE;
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
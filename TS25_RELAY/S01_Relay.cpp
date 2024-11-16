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
		::MessageBox(NULL,"ERROR CREATING WINDOW","error",MB_OK);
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
	__LogMgr()->Log("[MyServer::Init] --> Relay Running!");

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
	GetPrivateProfileStringA("RELAYINFO", "ServerName", "", mSERVER_INFO.mServerName, 100, "CONFIG\\RelayInfo.ini");
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		__LogMgr()->Log("Relay ServerName Error");
		return FALSE;
	}

	// Server Port
	GetPrivateProfileStringA("RELAYINFO", "ServerPort", "", TempString, 100, "CONFIG\\RelayInfo.ini");
	mSERVER_INFO.mServerPort = atoi(TempString);
	if ((mSERVER_INFO.mServerPort < 1) || (mSERVER_INFO.mServerPort > 65535))
	{
		__LogMgr()->Log("Relay ServerPort Error");
		return FALSE;
	}

	// World Number
	GetPrivateProfileStringA("RELAYINFO", "WorldNumber", "", TempString, 100, "CONFIG\\RelayInfo.ini");
	mSERVER_INFO.mWorldNumber = atoi(TempString);
	if ((mSERVER_INFO.mWorldNumber < 1) || (mSERVER_INFO.mWorldNumber > 999))
	{
		__LogMgr()->Log("Relay WorldNumber Error");
		return FALSE;
	}
}

//BOOL ReadServerInfo( void )
//{
//	HANDLE hFile;
//	char tempString01[100];
//
//	hFile = CreateFile( "CONFIG\\RELAY_SERVER_INFO.TXT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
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
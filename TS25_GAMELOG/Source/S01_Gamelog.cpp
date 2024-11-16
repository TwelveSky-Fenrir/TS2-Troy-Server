#include "../Include/H01_Gamelog.h"

LRESULT CALLBACK WinMainProcedure( HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm );
BOOL ReadServerInfo(void);
BOOL GetOneValueFromFile(HANDLE hFile, char* tBuffer, int tBufferSize);
BOOL ApplicationInit(void);
void ApplicationFree(void);
HWND hMainWindow;
SERVER_INFO mSERVER_INFO;
MSG msg;

int _tmain(int argc, _TCHAR* argv[])
{
	system("color B");
	if (!ReadServerInfo())
	{
		MessageBox(NULL, "[Error::ReadServerInfo()]", "SERVER", (MB_OK | MB_SYSTEMMODAL));
		return FALSE;
	}
	time_t rawtime;
	struct tm* timeinfo;
	time(&rawtime);
	timeinfo = localtime(&rawtime);

	char szClassName[] = "MainWClass";
	WNDCLASSEX wndclass;
	wndclass = { sizeof(WNDCLASSEX), 0, WinMainProcedure, 0, 0, NULL, 0, 0, 0, 0, szClassName, 0 };
	RegisterClassEx(&wndclass);
	hMainWindow = CreateWindowEx(0, szClassName, szClassName, WS_DISABLED, 0, 0, 0, 0, HWND_DESKTOP, NULL, NULL, NULL);

	if (hMainWindow == NULL)
	{
		MessageBox(NULL, "[Error::CreateWindow()]", mSERVER_INFO.mServerName, (MB_OK | MB_SYSTEMMODAL));
		return FALSE;
	}
	mSERVER.ConsoleTitle();
	if (!ApplicationInit())
	{
		ApplicationFree();
		MessageBox(NULL, "[Error::ApplicationInit()]", mSERVER_INFO.mServerName, (MB_OK | MB_SYSTEMMODAL));
		return FALSE;
	}
	HACCEL hAccelTable = LoadAccelerators(NULL, "");
	while (::GetMessage(&msg, NULL, 0, 0))
	{
		if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	ApplicationFree();
	return msg.wParam;
}
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
//CALLBACK_FUNCTION
//-------------------------------------------------------------------------------------------------
//WIN_MAIN_PROCEDURE
LRESULT CALLBACK WinMainProcedure(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm)
{
	switch (nMss)
	{
	case WM_NETWORK_MESSAGE_1:
		mSERVER.PROCESS_FOR_NETWORK(hWnd, wPrm, lPrm);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hWnd, nMss, wPrm, lPrm);
}
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//APPLICATION_FUNCTION
//-------------------------------------------------------------------------------------------------
//READ_SERVER_INFO
BOOL ReadServerInfo(void)
{
	HANDLE hFile;
	char tempString01[100];

	hFile = CreateFile("CONFIG\\GamelogInfo.ini", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	strcpy(mSERVER_INFO.mServerName, tempString01);
	if (strcmp(mSERVER_INFO.mServerName, "") == 0)
	{
		CloseHandle(hFile);
		return FALSE;
	}
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	mSERVER_INFO.mServerPort = atoi(tempString01);
	if ((mSERVER_INFO.mServerPort < 10000) || (mSERVER_INFO.mServerPort > 99999))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	mSERVER_INFO.mWorldNumber = atoi(tempString01);
	if ((mSERVER_INFO.mWorldNumber < 1) || (mSERVER_INFO.mWorldNumber > 999))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	strcpy(mSERVER_INFO.mDB_1_IP, tempString01);
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	mSERVER_INFO.mDB_1_PORT = atoi(tempString01);
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	strcpy(mSERVER_INFO.mDB_1_ID, tempString01);
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	strcpy(mSERVER_INFO.mDB_1_PASSWORD, tempString01);
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	strcpy(mSERVER_INFO.mDB_1_Name, tempString01);
	if (!GetOneValueFromFile(hFile, &tempString01[0], 100))
	{
		CloseHandle(hFile);
		return FALSE;
	}
	mSERVER_INFO.mCheckTestServer = atoi(tempString01);
	if (!CloseHandle(hFile))
	{
		return FALSE;
	}
	return TRUE;
}

//GET_ONE_VALUE_FROM_FILE
BOOL GetOneValueFromFile(HANDLE hFile, char* tBuffer, int tBufferSize)
{
	int index01;
	DWORD nReadByte;
	BOOL tCheckSaveState;
	char tData;

	index01 = 0;
	tCheckSaveState = FALSE;
	while (TRUE)
	{
		if (!ReadFile(hFile, &tData, 1, &nReadByte, NULL))
		{
			return FALSE;
		}
		if (nReadByte != 1)
		{
			return FALSE;
		}
		if (!tCheckSaveState)
		{
			if (tData == '[')
			{
				tCheckSaveState = TRUE;
			}
		}
		else
		{
			if (tData == ']')
			{
				tBuffer[index01] = '\0';
				break;
			}
			else
			{
				if (index01 < (tBufferSize - 1))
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

//APPLICATION_INIT
BOOL ApplicationInit(void)
{
	char tempString01[1000];
	int tResult;

	if (!mSERVER.Init(&tResult))
	{
		sprintf(tempString01, "[Error::mSERVER.Init()]-(%d)", tResult);
		MessageBox(NULL, tempString01, mSERVER_INFO.mServerName, (MB_OK | MB_SYSTEMMODAL));
		return FALSE;
	}
	return TRUE;
}
//APPLICATION_FREE
void ApplicationFree(void)
{
	mSERVER.Free();
}
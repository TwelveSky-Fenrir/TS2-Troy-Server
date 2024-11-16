#pragma once

#include <iostream>
#include <string>
#include <map>

#include <Winsock2.h>
#include <fstream>
#include <tchar.h>
#include <time.h>
#include "..\include\struct.h"
#include "..\include\TimeLog.h"
#include "../include/Coredump.h"

#include "H02_MyServer.h"
#include "H03_MyUser.h"
#include "H04_MyWork.h"
#include "H05_MyTransfer.h"

#pragma comment(lib,"WS2_32")


#define WM_USER_NEW                                                 10
#define WM_NETWORK_MESSAGE_1										WM_USER_NEW + 1


typedef struct
{
	char mServerName[100];
	int mServerPort;
	int mWorldNumber;
	HWND mWindow;
	MSG msg;
}
SERVER_INFO;
extern SERVER_INFO mSERVER_INFO;

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL GetOneValueFromFile(HANDLE hFile, char* tBuffer, int tBufferSize);
BOOL ReadServerInfo(void);
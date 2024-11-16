#pragma once

#include <iostream>
#include <string>
#include <time.h>
#include <tchar.h>
#include <WinSock2.h>
#include "WS2tcpip.h"

#include "..\include\TimeLog.h"
#include "..\Include\struct.h"
#include "..\include\cts_mysql.h"
#include "Macros.h"

#include "Myserver.h"
#include "H03_MyUser.h"
#include "H04_MyWork.h"
#include "H05_MyTransfer.h"
#include "H06_MyUpperCom.h"
#include "H07_MyGame.h"
#include "MyDB.h"

#pragma comment(lib,"WS2_32")

#define ID_TIMER                                                    0

using namespace std;

typedef struct _SERVER_INFO
{
	char mServerName[100];
	int mServerPort;
	int mIslandNum;
	int mPartitionNum;
	int mWorldNumber;
	int mServerVersion;
	char mUpperServer_1_IP[16];
	int mUpperServer_1_Port;
	char mUpperServer_2_IP[16];
	int mUpperServer_2_Port;
	char mUpperServer_3_IP[16];
	int mUpperServer_3_Port;
	char mUpperServer_4_IP[16];
	int mUpperServer_4_Port;
	int mIyoyoAPNum;

	char mDB_1_IP[16];
	int mDB_1_PORT;
	char mDB_1_ID[100];
	char mDB_1_PASSWORD[100];
	char mDB_1_Table01[100];
	char mDB_1_Table02[100];
	char mDB_1_Table03[100];
	char mDB_1_Table04[100];
	char mDB_1_Table05[100];
	char mDB_1_Table06[100];
	char mDB_1_Table07[100];
	char mDB_1_Table08[100];
	char mDB_1_Table09[100];
	char mDB_1_Table10[100];
	char mDB_2_IP[16];
	int mDB_2_PORT;
	char mDB_2_ID[100];
	char mDB_2_PASSWORD[100];
	char mDB_2_Table01[100];
	char mDB_2_Table02[100];
	char mDB_2_Table03[100];
	char mDB_2_Table04[100];
	char mDB_2_Table05[100];
	char mDB_2_Table06[100];
	char mDB_2_Table07[100];
	char mDB_2_Table08[100];
	char mDB_2_Table09[100];
	char mDB_2_Table10[100];
	char mDB_3_IP[16];
	int mDB_3_PORT;
	char mDB_3_ID[100];
	char mDB_3_PASSWORD[100];
	char mDB_3_Table01[100];
	char mDB_3_Table02[100];
	char mDB_3_Table03[100];
	char mDB_3_Table04[100];
	char mDB_3_Table05[100];
	char mDB_3_Table06[100];
	char mDB_3_Table07[100];
	char mDB_3_Table08[100];
	char mDB_3_Table09[100];
	char mDB_3_Table10[100];
	HWND mWindow;
	MSG msg;
} 
SERVER_INFO;
extern SERVER_INFO mSERVER_INFO;

BOOL ReadServerInfo(void);
BOOL GetOneValueFromFile(HANDLE hFile, char* tBuffer, int tBufferSize);
VOID CALLBACK TimerProc(HWND hwnd, UINT message, UINT iTimerID, DWORD dwTimer);
LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
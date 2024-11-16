#pragma once
//-------------------------------------------------------------------------------------------------
//MAIN_APPLICATION_H
//-------------------------------------------------------------------------------------------------
#ifndef MAIN_APPLICATION_H
#define MAIN_APPLICATION_H
//-------------------------------------------------------------------------------------------------
#include <WS2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <cstdio>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <tchar.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "../../include/struct.h"
#include "../Include/GameLog.h"

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

#include "./H02_MyServer.h"
//-------------------------------------------------------------------------------------------------
//DEFINE_GLOBAL_MACRO
//-------------------------------------------------------------------------------------------------
#define	WM_USER														10
#define WM_NETWORK_MESSAGE_1										WM_USER + 1
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//SERVER_INFO
//-------------------------------------------------------------------------------------------------
typedef struct
{
	char mServerName[100];
	int mServerPort;
	int mWorldNumber;
	char mDB_1_IP[16];
	int mDB_1_PORT;
	char mDB_1_Name[100];
	char mDB_1_ID[100];
	char mDB_1_PASSWORD[100];
	int mCheckTestServer;
}
SERVER_INFO;
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//CALLBACK_FUNCTION
//-------------------------------------------------------------------------------------------------
extern LRESULT CALLBACK WinMainProcedure( HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm );
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//APPLICATION_FUNCTION
//-------------------------------------------------------------------------------------------------
extern BOOL ReadServerInfo( void );
extern BOOL GetOneValueFromFile( HANDLE hFile, char *tBuffer, int tBufferSize );
extern BOOL ApplicationInit( void );
extern void ApplicationFree( void );
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
//GLOBAL_VARIABLE
//-------------------------------------------------------------------------------------------------
extern HWND hMainWindow;
extern SERVER_INFO mSERVER_INFO;
//-------------------------------------------------------------------------------------------------
#endif
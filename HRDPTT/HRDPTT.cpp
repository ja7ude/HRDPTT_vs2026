//
// HRDPTT.cpp
// Bridge program between MMHAMSOFT and HamRadioDeluxe
// Programmed by JA7UDE
// Version 0.53 May 30, 2005 
// Version 0.60 December 8, 2026, Modified for HRD version v6.10.0.290 (November 29, 2026)

#include "stdafx.h"
#include <tchar.h>
#include <stdio.h>
#include <stdarg.h>
#include <winsock.h>

HWND m_hWnd;
UINT m_uMsg;

//////////////////////////////////////////////////////////////////

SOCKET m_sock = INVALID_SOCKET;
SOCKADDR_IN	m_AddrTo;
const USHORT HRD_TCP_PORT = 7809;
const int BUFFER_SIZE = 1024;

static void LogLine(const char *fmt, ...){ } // final: logging disabled

//////////////////////////////////////////////////////////////////


void mmDisconnectTcp(){
	if( m_sock == INVALID_SOCKET )
		return; //Just in case
	shutdown( m_sock, 2 );
	closesocket( m_sock );
	m_sock = INVALID_SOCKET;
}

static ULONG IP2Addr(LPCSTR pIP)
{
	ULONG addr;						// IPアドレス
	struct hostent *serverhostent;	// ホスト情報を指すポインタ

	addr = inet_addr(LPSTR(pIP));
	if( addr == INADDR_NONE ){
		// ホスト情報を取得(DNS参照)
		serverhostent = gethostbyname(pIP);
		if( serverhostent == NULL ){
			return INADDR_NONE;
		}
		else{
			// IPアドレスを取得
			addr = *((ULONG *)((serverhostent->h_addr_list)[0]));
		}
	}
	return addr;
}

BOOL mmConnectTcp(){
	ULONG val = 1; //Non-blocking IO
	if( m_sock != INVALID_SOCKET )
		mmDisconnectTcp();
	m_sock = socket( AF_INET, SOCK_STREAM, 0 );
	if( m_sock == INVALID_SOCKET )
		return false;
	memset( &m_AddrTo, 0, sizeof(m_AddrTo) );
	m_AddrTo.sin_family = AF_INET;
	m_AddrTo.sin_addr.s_addr = IP2Addr( "127.0.0.1" );
	m_AddrTo.sin_port = htons( USHORT( HRD_TCP_PORT ) );
	{
		int rc_conn = connect( m_sock, (SOCKADDR *)&m_AddrTo, sizeof(m_AddrTo) );
		LogLine("Connect rc=%d err=%d", rc_conn, WSAGetLastError());
		if( rc_conn == SOCKET_ERROR ){
			mmDisconnectTcp();
			return false;
		}
		ioctlsocket( m_sock, FIONBIO, &val );
		return true;
	}
}


void mmActivateTcp(){
	WSADATA data;
	{ int rc_ws = WSAStartup( MAKEWORD(2,2), &data ); LogLine("WSAStartup rc=%d", rc_ws); }
	mmConnectTcp();
}

void mmDeactivateTcp(){
	mmDisconnectTcp();
	WSACleanup();
}


////////////////////////////////////////////////////////////////////////////////////////////////////////


void mmSetHandle( HWND hWnd, UINT uMsg ){
	m_hWnd = hWnd;
	m_uMsg = uMsg;
}

DWORD mmGetStatus(){
/*
	if( !m_hConv ){
		if( interleaver == 0 ){
			mmActivateDde();
			interleaver = INTERLEAVER_MAX;
		}
		else
			--interleaver;
	}
	if( !m_hConv )
		return 0;
	else
		return 4; //Why not 6?
*/
	// v11: FindWindow gate removed - the TCP connection itself shows HRD is there
	if( m_sock == INVALID_SOCKET )
		mmActivateTcp();
	if( m_sock == INVALID_SOCKET )
		return 0;
	else
		return 4;

/*
	[戻り値]
	b0 : 受信データが存在する
	b1 : 回線の送信ビジー状態
	b2 : 周波数情報が存在する
	b3 : デフォルトコマンド送信要求
	[解説]
	b0が１の時、呼び出し側スレッドはmmrpGetChar()を呼び出し受信文字を取り出します。
	b1が１の時、呼び出し側スレッドはmmrpPutChar()での送信を待ちます。
　	b2が１の時、呼び出し側スレッドはmmrpGetFreq()を呼び出し周波数情報を取り出します。
	b3が１の時、呼び出し側スレッドはmmrpGetDefCommand()を呼び出しデフォルトコマンドを送信します。

　	低レベルなMMRの場合b2は常に０でなければなりません。
　	高レベルなMMRの場合、b0とb3は常に０、b1は常に１でなければなりません。
*/
}

// HRD v6 framed protocol: 16-byte header + UTF-16LE text
static BOOL mmSendFramed(const char *cmd){
	unsigned char frame[16 + 512];
	int chars = (int)strlen(cmd);
	int payload, total, i;
	unsigned int *hdr;
	if( chars > 200 ) return FALSE;
	payload = (chars + 1) * 2;
	total = 16 + payload;
	hdr = (unsigned int*)frame;
	hdr[0] = (unsigned int)total; hdr[1] = 0x1234ABCD; hdr[2] = 0xABCD1234; hdr[3] = 0;
	for( i = 0; i <= chars; i++ ){ frame[16+i*2] = (unsigned char)cmd[i]; frame[16+i*2+1] = 0; }
	return send( m_sock, (char*)frame, total, 0 ) == total;
}

static char s_rxBuf[4096];
static int s_rxLen = 0;
static LONG s_freqHz = 0;

void mmSetPTT( LONG tx ){
/*
	CString command;
	if( m_hConv == NULL )
		mmActivateDde();
	if( m_hConv == NULL ) return;
	if( tx == 1 )
		command = "butn tx=on";
	else
		command = "butn tx=off";
	for( int i = 0; i < COMMAND_REPEAT; i++ ){ //Make sure it happens, no need anymore?
		mmExecuteDde( command );
		Sleep(1);
	}
	return;
*/
	char buf[BUFFER_SIZE];
	if( m_sock == INVALID_SOCKET )
		mmActivateTcp();
	if( m_sock == INVALID_SOCKET )
		return;
	{
		BOOL ok = mmSendFramed( tx == 1 ? "set button-select TX 1" : "set button-select TX 0" );
		LogLine("SetPTT framed tx=%d ok=%d err=%d", (int)tx, (int)ok, WSAGetLastError());
	}
	return;
}

void mmPutChar( BYTE c ){
	return;
}

BYTE mmGetChar(){
	return 0;
}

static void mmQueryFreq(){
	static DWORD s_last = 0;
	DWORD now = GetTickCount();
	char buf[BUFFER_SIZE];
	if( now - s_last < 300 ) return;
	s_last = now;
	if( m_sock == INVALID_SOCKET ) return;
	mmSendFramed( "get frequency" );
}

void mmPolling(){
	/*
	CString item = "HRD_HERTZ";
	CString data;
	LONG freq;
	//if( !m_hConv )	mmActivateDde();
	if( !m_hConv ){
		return;
	}
	mmPeekDde( item, data );
	if( sscanf( data, "%d", &freq ) )
		m_frequency = freq/100;
	return;
	*/
	char buf[BUFFER_SIZE];
	if( m_sock == INVALID_SOCKET )
		mmActivateTcp();
	if( m_sock == INVALID_SOCKET )
		return;
	mmQueryFreq();
	return;	
}

LONG mmGetFreq(){
	/*
	if( !m_hConv )
		return 0;
	else
		return m_frequency;
	*/
	char buf[BUFFER_SIZE];
	int freq = 10;
	int rc;
	//fd_set fds;
	//struct timeval tv;
	if( m_sock == INVALID_SOCKET )
		mmActivateTcp();
	if( m_sock == INVALID_SOCKET )
		return 0;
	/*
	FD_ZERO( &fds );
	FD_SET( m_sock, &fds );
	tv.tv_sec = 0;
	tv.tv_usec = 100;
	if( select( 0, &fds, NULL, NULL, &tv ) == 0 ){
		return 0;
	}
	if( FD_ISSET( m_sock, &fds) ){
		memset( buf, 0, sizeof(buf) );
		recv( m_sock, buf, sizeof(buf), 0 );
		if( sscanf( buf, "%d", &freq ) )
			return freq/100;
		else
			return 0;
	}
	else{
		return 0;
	}
	*/
	mmQueryFreq();
	{
		char tmp[1024];
		int nrecv = recv( m_sock, tmp, sizeof(tmp), 0 );
		if( nrecv > 0 ){
			if( s_rxLen + nrecv > (int)sizeof(s_rxBuf) ) s_rxLen = 0;
			memcpy( s_rxBuf + s_rxLen, tmp, nrecv );
			s_rxLen += nrecv;
			while( s_rxLen >= 16 ){
				unsigned int total = *(unsigned int*)s_rxBuf;
				char ascii[512];
				int alen = 0;
				unsigned int off;
				int f;
				if( total < 18 || total > (unsigned int)sizeof(s_rxBuf) ){ s_rxLen = 0; break; }
				if( s_rxLen < (int)total ) break;
				for( off = 16; off + 1 < total && alen < 500; off += 2 ){
					char c = s_rxBuf[off];
					if( c == 0 ) break;
					ascii[alen++] = c;
				}
				ascii[alen] = 0;
				if( sscanf( ascii, "%d", &f ) == 1 && f > 0 ) s_freqHz = f;
				LogLine("Frame text='%s'", ascii);
				memmove( s_rxBuf, s_rxBuf + total, s_rxLen - (int)total );
				s_rxLen -= (int)total;
			}
		}
		else if( nrecv == 0 ){
			mmDeactivateTcp();
			s_rxLen = 0;
		}
		else {
			int e = WSAGetLastError();
			if( e != WSAEWOULDBLOCK ){
				static int s_err = 0;
				if( e != s_err ){ s_err = e; LogLine("GetFreq recv err=%d", e); }
				mmDeactivateTcp();
				s_rxLen = 0;
			}
		}
	}
	return s_freqHz/100;
}

LONG mmGetDefCommand(){
	return 0;
}



/////////////////////////////////////////////////////////////////////////////
// EXPORTed functions
//---------------------------------------------------------------------------
extern "C" LONG __declspec(dllexport) __stdcall
mmrpOpen(HWND hWnd, UINT uMsg)
{
	// DLLがアタッチされた直後このファンクションが呼び出される。
	// このDLLでは既にオブジェクトが生成されているので、ここで生成する必要なし。
	mmSetHandle(hWnd, uMsg);
	mmActivateTcp();
	//mmActivateDde();
	return TRUE;
}
//---------------------------------------------------------------------------
extern "C" void __declspec(dllexport) __stdcall
mmrpClose(void)
{
	// DLLがデタッチされる直前にこのファンクションが呼び出される。
	// このDLLでは後で呼ばれるExitInstance()で後処理を行う。
	//mmDeactivateDde();
	mmDeactivateTcp();
}
//---------------------------------------------------------------------------
extern "C" void __declspec(dllexport) __stdcall
mmrpSetHandle(HWND hWnd, UINT uMsg)
{
	mmSetHandle(hWnd, uMsg);
}
//---------------------------------------------------------------------------
extern "C" DWORD __declspec(dllexport) __stdcall
mmrpGetStatus(void)
{
	return mmGetStatus();
}
//---------------------------------------------------------------------------
extern "C" void __declspec(dllexport) __stdcall
mmrpSetPTT(LONG tx)
{
	mmSetPTT(tx);
}
//---------------------------------------------------------------------------
extern "C" void __declspec(dllexport) __stdcall
mmrpPutChar(BYTE c)
{
	mmPutChar(c);
}
//---------------------------------------------------------------------------
extern "C" BYTE __declspec(dllexport) __stdcall
mmrpGetChar(void)
{
	return mmGetChar();
}
//---------------------------------------------------------------------------
extern "C" void __declspec(dllexport) __stdcall
mmrpPolling(void)
{
	mmPolling();
}
//---------------------------------------------------------------------------
extern "C" LONG __declspec(dllexport) __stdcall
mmrpGetFreq(void)
{
	return mmGetFreq();
}
//---------------------------------------------------------------------------
extern "C" LONG __declspec(dllexport) __stdcall
mmrpGetDefCommand(void)
{
	return mmGetDefCommand();
}


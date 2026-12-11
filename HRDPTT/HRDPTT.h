// HRDPTT.h : HRDPTT アプリケーションのメイン ヘッダー ファイルです。
//

#if !defined(AFX_HRDPTT_H__7B56F754_BCC9_4DE1_9F9B_FC345DA997EC__INCLUDED_)
#define AFX_HRDPTT_H__7B56F754_BCC9_4DE1_9F9B_FC345DA997EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// メイン シンボル

/////////////////////////////////////////////////////////////////////////////
// CHRDPTTApp
// このクラスの動作の定義に関しては HRDPTT.cpp ファイルを参照してください。
//

class CHRDPTTApp : public CWinApp
{
public:
	CHRDPTTApp();

// オーバーライド
	// ClassWizard は仮想関数のオーバーライドを生成します。
	//{{AFX_VIRTUAL(CHRDPTTApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CHRDPTTApp)
		// メモ -  ClassWizard はこの位置にメンバ関数を追加または削除します。
		//         この位置に生成されるコードを編集しないでください。
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ は前行の直前に追加の宣言を挿入します。

#endif // !defined(AFX_HRDPTT_H__7B56F754_BCC9_4DE1_9F9B_FC345DA997EC__INCLUDED_)

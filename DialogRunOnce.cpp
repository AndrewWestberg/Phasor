// DialogRunOnce.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogRunOnce.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogRunOnce dialog


CDialogRunOnce::CDialogRunOnce(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogRunOnce::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogRunOnce)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDialogRunOnce::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogRunOnce)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogRunOnce, CDialog)
	//{{AFX_MSG_MAP(CDialogRunOnce)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogRunOnce message handlers

BOOL CDialogRunOnce::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

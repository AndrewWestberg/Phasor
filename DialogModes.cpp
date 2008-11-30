// DialogModes.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogModes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogModes dialog


CDialogModes::CDialogModes(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogModes::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogModes)
	m_ModeName1 = _T("");
	m_ModeName2 = _T("");
	m_ModeName3 = _T("");
	//}}AFX_DATA_INIT
}


void CDialogModes::DoDataExchange(CDataExchange* pDX)
{
	
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogModes)
	DDX_Control(pDX, IDC_RADIO3, m_Radio3);
	DDX_Control(pDX, IDC_RADIO2, m_Radio2);
	DDX_Control(pDX, IDC_RADIO1, m_Radio1);
	DDX_Text(pDX, IDC_MODENAME1, m_ModeName1);
	DDV_MaxChars(pDX, m_ModeName1, 50);
	DDX_Text(pDX, IDC_MODENAME2, m_ModeName2);
	DDV_MaxChars(pDX, m_ModeName2, 50);
	DDX_Text(pDX, IDC_MODENAME3, m_ModeName3);
	DDV_MaxChars(pDX, m_ModeName3, 50);
	//}}AFX_DATA_MAP
	if((pDX->m_bSaveAndValidate) && (action==1))
	{
	if(m_ModeName1=="")
	{
		AfxMessageBox("ERROR: Mode 1 must have a label.");
		DDX_Text(pDX, IDC_MODENAME1, m_ModeName1);
		pDX->Fail();
	}
	if((m_Modes==2)&&(m_ModeName2==""))
	{
		AfxMessageBox("ERROR: Mode 2 must have a label.");
		DDX_Text(pDX, IDC_MODENAME2, m_ModeName2);
		pDX->Fail();
	}
	if((m_Modes==3)&&(m_ModeName3==""))
	{
		AfxMessageBox("ERROR: Mode 3 must have a label.");
		DDX_Text(pDX, IDC_MODENAME3, m_ModeName3);
		pDX->Fail();
	}
	}
}


BEGIN_MESSAGE_MAP(CDialogModes, CDialog)
	//{{AFX_MSG_MAP(CDialogModes)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnRadio3)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_RADIO1, OnRadio1)
	ON_EN_SETFOCUS(IDC_MODENAME1, OnSetfocusModename1)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogModes message handlers

void CDialogModes::OnRadio1() 
{
	GetDlgItem(IDC_MODENAME1)->EnableWindow();
	GetDlgItem(IDC_STATIC1)->EnableWindow();
	GetDlgItem(IDC_MODENAME2)->EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC2)->EnableWindow(FALSE);
	GetDlgItem(IDC_MODENAME3)->EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC3)->EnableWindow(FALSE);
	m_Modes=1;
}

void CDialogModes::OnRadio2() 
{
	GetDlgItem(IDC_MODENAME1)->EnableWindow();
	GetDlgItem(IDC_STATIC1)->EnableWindow();
	GetDlgItem(IDC_MODENAME2)->EnableWindow();
	GetDlgItem(IDC_STATIC2)->EnableWindow();
	GetDlgItem(IDC_MODENAME3)->EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC3)->EnableWindow(FALSE);
	m_Modes=2;
}

void CDialogModes::OnRadio3() 
{
	GetDlgItem(IDC_MODENAME1)->EnableWindow();
	GetDlgItem(IDC_STATIC1)->EnableWindow();
	GetDlgItem(IDC_MODENAME2)->EnableWindow();
	GetDlgItem(IDC_STATIC2)->EnableWindow();
	GetDlgItem(IDC_MODENAME3)->EnableWindow();
	GetDlgItem(IDC_STATIC3)->EnableWindow();
	m_Modes=3;
}

void CDialogModes::OnPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

void CDialogModes::OnOK() 
{
	// TODO: Add extra validation here
	action=1;
	CDialog::OnOK();
}

void CDialogModes::OnSetfocusModename1() 
{
	if(m_Modes==1)
	{
		m_Radio1.SetCheck(1);
		GetDlgItem(IDC_MODENAME1)->EnableWindow();
		GetDlgItem(IDC_STATIC1)->EnableWindow();
		GetDlgItem(IDC_MODENAME2)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC2)->EnableWindow(FALSE);
		GetDlgItem(IDC_MODENAME3)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC3)->EnableWindow(FALSE);
	}
	else
		if(m_Modes==2)
		{
			m_Radio2.SetCheck(1);
			GetDlgItem(IDC_MODENAME1)->EnableWindow();
			GetDlgItem(IDC_STATIC1)->EnableWindow();
			GetDlgItem(IDC_MODENAME2)->EnableWindow();
			GetDlgItem(IDC_STATIC2)->EnableWindow();
			GetDlgItem(IDC_MODENAME3)->EnableWindow(FALSE);
			GetDlgItem(IDC_STATIC3)->EnableWindow(FALSE);
		}
		else
		{
			m_Radio3.SetCheck(1);
			GetDlgItem(IDC_MODENAME1)->EnableWindow();
			GetDlgItem(IDC_STATIC1)->EnableWindow();
			GetDlgItem(IDC_MODENAME2)->EnableWindow();
			GetDlgItem(IDC_STATIC2)->EnableWindow();
			GetDlgItem(IDC_MODENAME3)->EnableWindow();
			GetDlgItem(IDC_STATIC3)->EnableWindow();
		}
}

void CDialogModes::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas9tm6.htm", HH_DISPLAY_TOPIC, 0);
}

BOOL CDialogModes::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

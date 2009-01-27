// DialogFields.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogFields.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogFields dialog

extern BOOL HARRIS;

CDialogFields::CDialogFields(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogFields::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogFields)
	m_Phase1 = 0.0;
	m_Phase2 = 0.0;
	m_Phase3 = 0.0;
	m_Phase4 = 0.0;
	m_Phase5 = 0.0;
	m_Phase6 = 0.0;
	m_Phase7 = 0.0;
	m_Phase8 = 0.0;
	m_Ratio1 = 0.0;
	m_Ratio2 = 0.0;
	m_Ratio3 = 0.0;
	m_Ratio4 = 0.0;
	m_Ratio5 = 0.0;
	m_Ratio6 = 0.0;
	m_Ratio7 = 0.0;
	m_Ratio8 = 0.0;
	m_Towers = 0;
	m_Mode = _T("");
	m_SysPower = 0.0;
	//}}AFX_DATA_INIT
}


void CDialogFields::DoDataExchange(CDataExchange* pDX)
{
    char str[60];
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogFields)
	DDX_Text(pDX, IDC_EDIT_PHASE1, m_Phase1);
	DDV_MinMaxDouble(pDX, m_Phase1, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE2, m_Phase2);
	DDV_MinMaxDouble(pDX, m_Phase2, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE3, m_Phase3);
	DDV_MinMaxDouble(pDX, m_Phase3, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE4, m_Phase4);
	DDV_MinMaxDouble(pDX, m_Phase4, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE5, m_Phase5);
	DDV_MinMaxDouble(pDX, m_Phase5, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE6, m_Phase6);
	DDV_MinMaxDouble(pDX, m_Phase6, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE7, m_Phase7);
	DDV_MinMaxDouble(pDX, m_Phase7, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_PHASE8, m_Phase8);
	DDV_MinMaxDouble(pDX, m_Phase8, -360., 360.);
	DDX_Text(pDX, IDC_EDIT_RATIO1, m_Ratio1);
	DDV_MinMaxDouble(pDX, m_Ratio1, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO2, m_Ratio2);
	DDV_MinMaxDouble(pDX, m_Ratio2, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO3, m_Ratio3);
	DDV_MinMaxDouble(pDX, m_Ratio3, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO4, m_Ratio4);
	DDV_MinMaxDouble(pDX, m_Ratio4, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO5, m_Ratio5);
	DDV_MinMaxDouble(pDX, m_Ratio5, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO6, m_Ratio6);
	DDV_MinMaxDouble(pDX, m_Ratio6, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO7, m_Ratio7);
	DDV_MinMaxDouble(pDX, m_Ratio7, 0., 100.);
	DDX_Text(pDX, IDC_EDIT_RATIO8, m_Ratio8);
	DDV_MinMaxDouble(pDX, m_Ratio8, 0., 100.);
	DDX_Text(pDX, IDC_TOWERS, m_Towers);
	DDX_Text(pDX, IDC_MODENAMEHERE, m_Mode);
	DDX_Text(pDX, IDC_EDIT_SYSPOWER, m_SysPower);
	//}}AFX_DATA_MAP
	if(pDX->m_bSaveAndValidate && action==1)
	{
		DDX_Text(pDX, IDC_EDIT_SYSPOWER, m_SysPower);
		if(!HARRIS)
			DDV_MinMaxDouble(pDX, m_SysPower, 1., 75000.);

        if(m_Ratio1==0 && 
           m_Ratio2==0 && 
           m_Ratio3==0 && 
           m_Ratio4==0 && 
           m_Ratio5==0 && 
           m_Ratio6==0 && 
           m_Ratio7==0 && 
           m_Ratio8==0)
        {
            sprintf_s(str,60,"ERROR: At least one Tower\nmust be defined for this mode.");
		    AfxMessageBox(str);
		    DDX_Text(pDX, IDC_EDIT_RATIO1, m_Ratio1);
		    pDX->Fail();
        }
	}
	else
		if(pDX->m_bSaveAndValidate && action==0)
			DDX_Text(pDX, IDC_EDIT_SYSPOWER, m_SysPower);
}


BEGIN_MESSAGE_MAP(CDialogFields, CDialog)
	//{{AFX_MSG_MAP(CDialogFields)
	ON_EN_SETFOCUS(IDC_EDIT_RATIO1, OnSetfocusEditRatio1)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO1, OnKillfocusEditRatio1)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO2, OnKillfocusEditRatio2)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO3, OnKillfocusEditRatio3)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO4, OnKillfocusEditRatio4)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO5, OnKillfocusEditRatio5)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO6, OnKillfocusEditRatio6)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO7, OnKillfocusEditRatio7)
	ON_EN_KILLFOCUS(IDC_EDIT_RATIO8, OnKillfocusEditRatio8)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogFields message handlers

void CDialogFields::OnSetfocusEditRatio1() 
{
	SetDlgItemText(IDC_MODENAMEHERE, m_Mode);
	if (m_Towers > 1) // enable row 2
	{
		GetDlgItem(IDC_STATIC2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO2)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE2)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE2)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 2) // enable row 3
	{
		GetDlgItem(IDC_STATIC3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO3)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE3)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE3)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 3) // enable row 4
	{
		GetDlgItem(IDC_STATIC4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO4)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE4)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE4)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 4) // enable row 5
	{
		GetDlgItem(IDC_STATIC5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO5)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE5)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE5)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 5) // enable row 6
	{
		GetDlgItem(IDC_STATIC6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO6)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE6)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE6)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 6) // enable row 7
	{
		GetDlgItem(IDC_STATIC7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO7)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE7)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE7)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 7) // enable row 8
	{
		GetDlgItem(IDC_STATIC8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RATIO8)->EnableWindow();
		GetDlgItem(IDC_EDIT_RATIO8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_PHASE8)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE8)->ShowWindow(SW_SHOW);
	}
}

void CDialogFields::OnPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}


void CDialogFields::OnKillfocusEditRatio1() 
{
/*	UpdateData();
	if(m_Ratio1==0.)
	{
		SetDlgItemText(IDC_EDIT_PHASE1,"0");
		GetDlgItem(IDC_EDIT_PHASE1)->EnableWindow(FALSE);
		if(m_Towers>=2)
			GetDlgItem(IDC_EDIT_RATIO2)->SetFocus();
	}
	else
	{
		GetDlgItem(IDC_EDIT_PHASE1)->EnableWindow();
		GetDlgItem(IDC_EDIT_PHASE1)->SetFocus();
	}*/
}

void CDialogFields::OnKillfocusEditRatio2() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio3() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio4() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio5() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio6() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio7() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnKillfocusEditRatio8() 
{
	// TODO: Add your control notification handler code here
	
}

void CDialogFields::OnOK() 
{
	// TODO: Add extra validation here
	action=1;	
	CDialog::OnOK();
}

void CDialogFields::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas3y9a.htm", HH_DISPLAY_TOPIC, 0);
}

BOOL CDialogFields::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

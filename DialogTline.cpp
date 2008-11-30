// DialogTline.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogTline.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogTline dialog


CDialogTline::CDialogTline(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogTline::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogTline)
	m_Length2 = 0.0;
	m_Length1 = 0.0;
	m_Length3 = 0.0;
	m_Length4 = 0.0;
	m_Length5 = 0.0;
	m_Length6 = 0.0;
	m_Length7 = 0.0;
	m_Length8 = 0.0;
	m_Velocity1 = 0.0;
	m_Velocity2 = 0.0;
	m_Velocity3 = 0.0;
	m_Velocity4 = 0.0;
	m_Velocity5 = 0.0;
	m_Velocity6 = 0.0;
	m_Velocity7 = 0.0;
	m_Velocity8 = 0.0;
	m_Mode = _T("");
	//}}AFX_DATA_INIT
	action=0;
}


void CDialogTline::DoDataExchange(CDataExchange* pDX)
{
char str[400];

	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogTline)
	DDX_Text(pDX, IDC_EDIT_LENGTH2, m_Length2);
	DDX_Text(pDX, IDC_EDIT_LENGTH1, m_Length1);
	DDX_Text(pDX, IDC_EDIT_LENGTH3, m_Length3);
	DDX_Text(pDX, IDC_EDIT_LENGTH4, m_Length4);
	DDX_Text(pDX, IDC_EDIT_LENGTH5, m_Length5);
	DDX_Text(pDX, IDC_EDIT_LENGTH6, m_Length6);
	DDX_Text(pDX, IDC_EDIT_LENGTH7, m_Length7);
	DDX_Text(pDX, IDC_EDIT_LENGTH8, m_Length8);
	DDX_Text(pDX, IDC_EDIT_VELOCITY1, m_Velocity1);
	DDX_Text(pDX, IDC_EDIT_VELOCITY2, m_Velocity2);
	DDX_Text(pDX, IDC_EDIT_VELOCITY3, m_Velocity3);
	DDX_Text(pDX, IDC_EDIT_VELOCITY4, m_Velocity4);
	DDX_Text(pDX, IDC_EDIT_VELOCITY5, m_Velocity5);
	DDX_Text(pDX, IDC_EDIT_VELOCITY6, m_Velocity6);
	DDX_Text(pDX, IDC_EDIT_VELOCITY7, m_Velocity7);
	DDX_Text(pDX, IDC_EDIT_VELOCITY8, m_Velocity8);
	//}}AFX_DATA_MAP

	if(pDX->m_bSaveAndValidate && action==1)
	{
		if(m_Towers>=1)
		{
			if(m_Length1<=0)
			{
				sprintf_s(str,"ERROR:Tower 1 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH1, m_Length1);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY1, m_Velocity1);
			DDV_MinMaxDouble(pDX, m_Velocity1, 1.0, 100.0);
		}
		if(m_Towers>=2)
		{
			if(m_Length2<=0)
			{
				sprintf_s(str,"ERROR:Tower 2 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH2, m_Length2);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY2, m_Velocity2);
			DDV_MinMaxDouble(pDX, m_Velocity2, 1.0, 100.0);
		}
		if(m_Towers>=3)
		{
			if(m_Length3<=0)
			{
				sprintf_s(str,"ERROR:Tower 3 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH3, m_Length3);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY3, m_Velocity3);
			DDV_MinMaxDouble(pDX, m_Velocity3, 1.0, 100.0);
		}
		if(m_Towers>=4)
		{
			if(m_Length4<=0)
			{
				sprintf_s(str,"ERROR:Tower 4 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH4, m_Length4);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY4, m_Velocity4);
			DDV_MinMaxDouble(pDX, m_Velocity4, 1.0, 100.0);
		}
		if(m_Towers>=5)
		{
			if(m_Length5<=0)
			{
				sprintf_s(str,"ERROR:Tower 5 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH5, m_Length5);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY5, m_Velocity5);
			DDV_MinMaxDouble(pDX, m_Velocity5, 1.0, 100.0);
		}
		if(m_Towers>=6)
		{
			if(m_Length6<=0)
			{
				sprintf_s(str,"ERROR:Tower 6 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH6, m_Length6);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY6, m_Velocity6);
			DDV_MinMaxDouble(pDX, m_Velocity6, 1.0, 100.0);
		}
		if(m_Towers>=7)
		{
			if(m_Length7<=0)
			{
				sprintf_s(str,"ERROR:Tower 7 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH7, m_Length7);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY7, m_Velocity7);
			DDV_MinMaxDouble(pDX, m_Velocity7, 1.0, 100.0);
		}
		if(m_Towers>=8)
		{
			if(m_Length8<=0)
			{
				sprintf_s(str,"ERROR:Tower 8 must have\nlength greater than 0.");
				AfxMessageBox(str);
				DDX_Text(pDX, IDC_EDIT_LENGTH8, m_Length8);
				pDX->Fail();
			}
			DDX_Text(pDX, IDC_EDIT_VELOCITY8, m_Velocity8);
			DDV_MinMaxDouble(pDX, m_Velocity8, 1.0, 100.0);
		}
	}

}


BEGIN_MESSAGE_MAP(CDialogTline, CDialog)
	//{{AFX_MSG_MAP(CDialogTline)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogTline message handlers

void CDialogTline::OnPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);
}

BOOL CDialogTline::OnInitDialog() 
{
//int firstbox=1;

	CDialog::OnInitDialog();
	
	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

//	SetDlgItemText(IDC_MODENAMEHERE, m_Mode);
	
/*	if(m_Ratio[1]==0)
	{
		GetDlgItem(IDC_EDIT_LENGTH1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_VELOCITY1)->EnableWindow(FALSE);
	}
	else
	{
		firstbox=1;
	}*/
	if (m_Towers > 1) // enable row 2
	{
		GetDlgItem(IDC_STATIC2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH2)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY2)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY2)->ShowWindow(SW_SHOW);
	/*	if(m_Ratio[2]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH2)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY2)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=2;*/
	}
	if (m_Towers > 2) // enable row 3
	{
		GetDlgItem(IDC_STATIC3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH3)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY3)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY3)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[3]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH3)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY3)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=3;*/
	}
	if (m_Towers > 3) // enable row 4
	{
		GetDlgItem(IDC_STATIC4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH4)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY4)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY4)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[4]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH4)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY4)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=4;*/
	}
	if (m_Towers > 4) // enable row 5
	{
		GetDlgItem(IDC_STATIC5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH5)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY5)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY5)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[5]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH5)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY5)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=5;*/
	}
	if (m_Towers > 5) // enable row 6
	{
		GetDlgItem(IDC_STATIC6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH6)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY6)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY6)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[6]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH6)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY6)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=6;*/
	}
	if (m_Towers > 6) // enable row 7
	{
		GetDlgItem(IDC_STATIC7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH7)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY7)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY7)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[7]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH7)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY7)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=7;*/
	}
	if (m_Towers > 7) // enable row 8
	{
		GetDlgItem(IDC_STATIC8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_LENGTH8)->EnableWindow();
		GetDlgItem(IDC_EDIT_LENGTH8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY8)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY8)->ShowWindow(SW_SHOW);
/*		if(m_Ratio[8]==0)
		{
			GetDlgItem(IDC_EDIT_LENGTH8)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_VELOCITY8)->EnableWindow(FALSE);
		}
		else if(firstbox==0)
			firstbox=8;*/
	}
/*	switch(firstbox)
	{
	case 1:
		GetDlgItem(IDC_EDIT_LENGTH1)->SetFocus();
	break;
	case 2:
		GetDlgItem(IDC_EDIT_LENGTH2)->SetFocus();
	break;
	case 3:
		GetDlgItem(IDC_EDIT_LENGTH3)->SetFocus();
	break;
	case 4:
		GetDlgItem(IDC_EDIT_LENGTH4)->SetFocus();
	break;
	case 5:
		GetDlgItem(IDC_EDIT_LENGTH5)->SetFocus();
	break;
	case 6:
		GetDlgItem(IDC_EDIT_LENGTH6)->SetFocus();
	break;
	case 7:
		GetDlgItem(IDC_EDIT_LENGTH7)->SetFocus();
	break;
	case 8:
		GetDlgItem(IDC_EDIT_LENGTH8)->SetFocus();
	break;
	}*/

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogTline::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas5icu.htm", HH_DISPLAY_TOPIC, 0);
}

void CDialogTline::OnOK() 
{
	// TODO: Add extra validation here
	action=1;
	CDialog::OnOK();
}

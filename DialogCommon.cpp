// DialogCommon.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogCommon.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogCommon dialog


CDialogCommon::CDialogCommon(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogCommon::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogCommon)
	Check1_1 = FALSE;
	Check1_2 = FALSE;
	Check1_3 = FALSE;
	Check1_4 = FALSE;
	Check2_1 = FALSE;
	Check2_2 = FALSE;
	Check2_3 = FALSE;
	Check2_4 = FALSE;
	Check3_1 = FALSE;
	Check3_2 = FALSE;
	Check3_3 = FALSE;
	Check3_4 = FALSE;
	Check4_1 = FALSE;
	Check4_2 = FALSE;
	Check4_3 = FALSE;
	Check4_4 = FALSE;
	Check5_1 = FALSE;
	Check5_2 = FALSE;
	Check5_3 = FALSE;
	Check5_4 = FALSE;
	Check6_1 = FALSE;
	Check6_2 = FALSE;
	Check6_3 = FALSE;
	Check6_4 = FALSE;
	Check7_1 = FALSE;
	Check7_2 = FALSE;
	Check7_3 = FALSE;
	Check7_4 = FALSE;
	Check8_1 = FALSE;
	Check8_2 = FALSE;
	Check8_3 = FALSE;
	Check8_4 = FALSE;
	//}}AFX_DATA_INIT
}


void CDialogCommon::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogCommon)
	DDX_Control(pDX, IDC_CHECK8_4, m_Check8_4);
	DDX_Control(pDX, IDC_CHECK8_3, m_Check8_3);
	DDX_Control(pDX, IDC_CHECK8_2, m_Check8_2);
	DDX_Control(pDX, IDC_CHECK8_1, m_Check8_1);
	DDX_Control(pDX, IDC_CHECK7_4, m_Check7_4);
	DDX_Control(pDX, IDC_CHECK7_3, m_Check7_3);
	DDX_Control(pDX, IDC_CHECK7_2, m_Check7_2);
	DDX_Control(pDX, IDC_CHECK7_1, m_Check7_1);
	DDX_Control(pDX, IDC_CHECK6_4, m_Check6_4);
	DDX_Control(pDX, IDC_CHECK6_3, m_Check6_3);
	DDX_Control(pDX, IDC_CHECK6_2, m_Check6_2);
	DDX_Control(pDX, IDC_CHECK6_1, m_Check6_1);
	DDX_Control(pDX, IDC_CHECK5_4, m_Check5_4);
	DDX_Control(pDX, IDC_CHECK5_3, m_Check5_3);
	DDX_Control(pDX, IDC_CHECK5_2, m_Check5_2);
	DDX_Control(pDX, IDC_CHECK5_1, m_Check5_1);
	DDX_Control(pDX, IDC_CHECK4_4, m_Check4_4);
	DDX_Control(pDX, IDC_CHECK4_3, m_Check4_3);
	DDX_Control(pDX, IDC_CHECK4_2, m_Check4_2);
	DDX_Control(pDX, IDC_CHECK4_1, m_Check4_1);
	DDX_Control(pDX, IDC_CHECK3_4, m_Check3_4);
	DDX_Control(pDX, IDC_CHECK3_3, m_Check3_3);
	DDX_Control(pDX, IDC_CHECK3_2, m_Check3_2);
	DDX_Control(pDX, IDC_CHECK3_1, m_Check3_1);
	DDX_Control(pDX, IDC_CHECK2_4, m_Check2_4);
	DDX_Control(pDX, IDC_CHECK2_3, m_Check2_3);
	DDX_Control(pDX, IDC_CHECK2_2, m_Check2_2);
	DDX_Control(pDX, IDC_CHECK2_1, m_Check2_1);
	DDX_Control(pDX, IDC_CHECK1_4, m_Check1_4);
	DDX_Control(pDX, IDC_CHECK1_3, m_Check1_3);
	DDX_Control(pDX, IDC_CHECK1_2, m_Check1_2);
	DDX_Control(pDX, IDC_CHECK1_1, m_Check1_1);
	DDX_Check(pDX, IDC_CHECK1_1, Check1_1);
	DDX_Check(pDX, IDC_CHECK1_2, Check1_2);
	DDX_Check(pDX, IDC_CHECK1_3, Check1_3);
	DDX_Check(pDX, IDC_CHECK1_4, Check1_4);
	DDX_Check(pDX, IDC_CHECK2_1, Check2_1);
	DDX_Check(pDX, IDC_CHECK2_2, Check2_2);
	DDX_Check(pDX, IDC_CHECK2_3, Check2_3);
	DDX_Check(pDX, IDC_CHECK2_4, Check2_4);
	DDX_Check(pDX, IDC_CHECK3_1, Check3_1);
	DDX_Check(pDX, IDC_CHECK3_2, Check3_2);
	DDX_Check(pDX, IDC_CHECK3_3, Check3_3);
	DDX_Check(pDX, IDC_CHECK3_4, Check3_4);
	DDX_Check(pDX, IDC_CHECK4_1, Check4_1);
	DDX_Check(pDX, IDC_CHECK4_2, Check4_2);
	DDX_Check(pDX, IDC_CHECK4_3, Check4_3);
	DDX_Check(pDX, IDC_CHECK4_4, Check4_4);
	DDX_Check(pDX, IDC_CHECK5_1, Check5_1);
	DDX_Check(pDX, IDC_CHECK5_2, Check5_2);
	DDX_Check(pDX, IDC_CHECK5_3, Check5_3);
	DDX_Check(pDX, IDC_CHECK5_4, Check5_4);
	DDX_Check(pDX, IDC_CHECK6_1, Check6_1);
	DDX_Check(pDX, IDC_CHECK6_2, Check6_2);
	DDX_Check(pDX, IDC_CHECK6_3, Check6_3);
	DDX_Check(pDX, IDC_CHECK6_4, Check6_4);
	DDX_Check(pDX, IDC_CHECK7_1, Check7_1);
	DDX_Check(pDX, IDC_CHECK7_2, Check7_2);
	DDX_Check(pDX, IDC_CHECK7_3, Check7_3);
	DDX_Check(pDX, IDC_CHECK7_4, Check7_4);
	DDX_Check(pDX, IDC_CHECK8_1, Check8_1);
	DDX_Check(pDX, IDC_CHECK8_2, Check8_2);
	DDX_Check(pDX, IDC_CHECK8_3, Check8_3);
	DDX_Check(pDX, IDC_CHECK8_4, Check8_4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogCommon, CDialog)
	//{{AFX_MSG_MAP(CDialogCommon)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_CHECK1_1, OnCheck11)
	ON_BN_CLICKED(IDC_CHECK1_2, OnCheck12)
	ON_BN_CLICKED(IDC_CHECK1_3, OnCheck13)
	ON_BN_CLICKED(IDC_CHECK1_4, OnCheck14)
	ON_BN_CLICKED(IDC_CHECK2_1, OnCheck21)
	ON_BN_CLICKED(IDC_CHECK2_2, OnCheck22)
	ON_BN_CLICKED(IDC_CHECK2_3, OnCheck23)
	ON_BN_CLICKED(IDC_CHECK2_4, OnCheck24)
	ON_BN_CLICKED(IDC_CHECK3_1, OnCheck31)
	ON_BN_CLICKED(IDC_CHECK3_2, OnCheck32)
	ON_BN_CLICKED(IDC_CHECK3_3, OnCheck33)
	ON_BN_CLICKED(IDC_CHECK3_4, OnCheck34)
	ON_BN_CLICKED(IDC_CHECK4_1, OnCheck41)
	ON_BN_CLICKED(IDC_CHECK4_2, OnCheck42)
	ON_BN_CLICKED(IDC_CHECK4_3, OnCheck43)
	ON_BN_CLICKED(IDC_CHECK4_4, OnCheck44)
	ON_BN_CLICKED(IDC_CHECK5_1, OnCheck51)
	ON_BN_CLICKED(IDC_CHECK5_2, OnCheck52)
	ON_BN_CLICKED(IDC_CHECK5_3, OnCheck53)
	ON_BN_CLICKED(IDC_CHECK5_4, OnCheck54)
	ON_BN_CLICKED(IDC_CHECK6_1, OnCheck61)
	ON_BN_CLICKED(IDC_CHECK6_2, OnCheck62)
	ON_BN_CLICKED(IDC_CHECK6_3, OnCheck63)
	ON_BN_CLICKED(IDC_CHECK6_4, OnCheck64)
	ON_BN_CLICKED(IDC_CHECK7_1, OnCheck71)
	ON_BN_CLICKED(IDC_CHECK7_2, OnCheck72)
	ON_BN_CLICKED(IDC_CHECK7_3, OnCheck73)
	ON_BN_CLICKED(IDC_CHECK7_4, OnCheck74)
	ON_BN_CLICKED(IDC_CHECK8_1, OnCheck81)
	ON_BN_CLICKED(IDC_CHECK8_2, OnCheck82)
	ON_BN_CLICKED(IDC_CHECK8_3, OnCheck83)
	ON_BN_CLICKED(IDC_CHECK8_4, OnCheck84)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogCommon message handlers

void CDialogCommon::OnPrev() 
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

void CDialogCommon::OnCheck11() 
{
	m_Check1_1.SetCheck(1);
	m_Check1_2.SetCheck(0);
	m_Check1_3.SetCheck(0);
	m_Check1_4.SetCheck(0);
	Check1_1=TRUE;
	Check1_2=FALSE;
	Check1_3=FALSE;
	Check1_4=FALSE;
}

void CDialogCommon::OnCheck12() 
{
	m_Check1_1.SetCheck(0);
	m_Check1_2.SetCheck(1);
	m_Check1_3.SetCheck(0);
	m_Check1_4.SetCheck(0);
	Check1_1=FALSE;
	Check1_2=TRUE;
	Check1_3=FALSE;
	Check1_4=FALSE;
}

void CDialogCommon::OnCheck13() 
{
	m_Check1_1.SetCheck(0);
	m_Check1_2.SetCheck(0);
	m_Check1_3.SetCheck(1);
	m_Check1_4.SetCheck(0);
	Check1_1=FALSE;
	Check1_2=FALSE;
	Check1_3=TRUE;
	Check1_4=FALSE;
}

void CDialogCommon::OnCheck14() 
{
	m_Check1_1.SetCheck(0);
	m_Check1_2.SetCheck(0);
	m_Check1_3.SetCheck(0);
	m_Check1_4.SetCheck(1);
	Check1_1=FALSE;
	Check1_2=FALSE;
	Check1_3=FALSE;
	Check1_4=TRUE;
}

BOOL CDialogCommon::OnInitDialog() 
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	CString str1, str2, str3;
	str1=ModeName[1] + "-" + ModeName[2];
	str2=ModeName[1] + "-" + ModeName[3];
	str3=ModeName[2] + "-" + ModeName[3];
	SetDlgItemText(IDC_CHECK1_2, str1);
	SetDlgItemText(IDC_CHECK1_3, str2);
	SetDlgItemText(IDC_CHECK1_4, str3);
	if(Modes<3)
	{
		GetDlgItem(IDC_CHECK1_4)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK1_4)->ShowWindow(FALSE);
		GetDlgItem(IDC_CHECK1_3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK1_3)->ShowWindow(FALSE);
	}
	
	if(FieldRatio[1][1]==0)
	{
		GetDlgItem(IDC_CHECK1_2)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK1_3)->EnableWindow(FALSE);
	}
	if(FieldRatio[2][1]==0)
	{
		GetDlgItem(IDC_CHECK1_2)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK1_4)->EnableWindow(FALSE);
	}
	if(FieldRatio[3][1]==0)
	{
		GetDlgItem(IDC_CHECK1_3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK1_4)->EnableWindow(FALSE);
	}
	if(Towers>1) //enable Tower 2
	{
		GetDlgItem(IDC_CHECK2_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK2_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_2)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK2_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK2_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK2_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK2_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK2_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK2_4,str3);
			GetDlgItem(IDC_CHECK2_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK2_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK2_3,str2);
		}
		if(FieldRatio[1][2]==0)
		{
			GetDlgItem(IDC_CHECK2_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK2_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][2]==0)
		{
			GetDlgItem(IDC_CHECK2_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK2_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][2]==0)
		{
			GetDlgItem(IDC_CHECK2_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK2_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>2) //enable Tower 3
	{
		GetDlgItem(IDC_CHECK3_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK3_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_3)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_3)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK3_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK3_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK3_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK3_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK3_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK3_4,str3);
			GetDlgItem(IDC_CHECK3_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK3_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK3_3,str2);
		}
		if(FieldRatio[1][3]==0)
		{
			GetDlgItem(IDC_CHECK3_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK3_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][3]==0)
		{
			GetDlgItem(IDC_CHECK3_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK3_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][3]==0)
		{
			GetDlgItem(IDC_CHECK3_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK3_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>3) //enable Tower 4
	{
		GetDlgItem(IDC_CHECK4_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK4_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_4)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_4)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK4_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK4_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK4_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK4_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK4_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK4_4,str3);
			GetDlgItem(IDC_CHECK4_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK4_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK4_3,str2);
		}
		if(FieldRatio[1][4]==0)
		{
			GetDlgItem(IDC_CHECK4_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK4_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][4]==0)
		{
			GetDlgItem(IDC_CHECK4_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK4_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][4]==0)
		{
			GetDlgItem(IDC_CHECK4_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK4_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>4) //enable tower 5
	{
		GetDlgItem(IDC_CHECK5_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK5_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_5)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_5)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK5_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK5_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK5_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK5_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK5_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK5_4,str3);
			GetDlgItem(IDC_CHECK5_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK5_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK5_3,str2);
		}
		if(FieldRatio[1][5]==0)
		{
			GetDlgItem(IDC_CHECK5_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK5_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][5]==0)
		{
			GetDlgItem(IDC_CHECK5_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK5_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][5]==0)
		{
			GetDlgItem(IDC_CHECK5_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK5_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>5)//enable tower 6
	{
		GetDlgItem(IDC_CHECK6_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK6_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_6)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_6)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK6_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK6_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK6_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK6_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK6_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK6_4,str3);
			GetDlgItem(IDC_CHECK6_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK6_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK6_3,str2);
		}
		if(FieldRatio[1][6]==0)
		{
			GetDlgItem(IDC_CHECK6_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK6_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][6]==0)
		{
			GetDlgItem(IDC_CHECK6_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK6_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][6]==0)
		{
			GetDlgItem(IDC_CHECK6_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK6_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>6) //enable tower 7
	{
		GetDlgItem(IDC_CHECK7_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK7_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_7)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_7)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK7_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK7_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK7_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK7_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK7_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK7_4,str3);
			GetDlgItem(IDC_CHECK7_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK7_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK7_3,str2);
		}
		if(FieldRatio[1][7]==0)
		{
			GetDlgItem(IDC_CHECK7_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK7_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][7]==0)
		{
			GetDlgItem(IDC_CHECK7_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK7_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][7]==0)
		{
			GetDlgItem(IDC_CHECK7_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK7_4)->EnableWindow(FALSE);
		}
	}
	if(Towers>7) //enable tower 8
	{
		GetDlgItem(IDC_CHECK8_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK8_1)->ShowWindow(TRUE);
		GetDlgItem(IDC_TOWER_8)->EnableWindow(TRUE);
		GetDlgItem(IDC_TOWER_8)->ShowWindow(TRUE);
		GetDlgItem(IDC_CHECK8_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK8_2)->ShowWindow(TRUE);
		SetDlgItemText(IDC_CHECK8_2,str1);
		if(Modes>2)
		{
			GetDlgItem(IDC_CHECK8_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK8_4)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK8_4,str3);
			GetDlgItem(IDC_CHECK8_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK8_3)->ShowWindow(TRUE);
			SetDlgItemText(IDC_CHECK8_3,str2);
		}
		if(FieldRatio[1][8]==0)
		{
			GetDlgItem(IDC_CHECK8_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK8_3)->EnableWindow(FALSE);
		}
		if(FieldRatio[2][8]==0)
		{
			GetDlgItem(IDC_CHECK8_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK8_4)->EnableWindow(FALSE);
		}
		if(FieldRatio[3][8]==0)
		{
			GetDlgItem(IDC_CHECK8_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_CHECK8_4)->EnableWindow(FALSE);
		}
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogCommon::OnCheck21() 
{
	m_Check2_1.SetCheck(1);
	m_Check2_2.SetCheck(0);
	m_Check2_3.SetCheck(0);
	m_Check2_4.SetCheck(0);
	Check2_1=TRUE;
	Check2_2=FALSE;
	Check2_3=FALSE;
	Check2_4=FALSE;
}

void CDialogCommon::OnCheck22() 
{
	m_Check2_1.SetCheck(0);
	m_Check2_2.SetCheck(1);
	m_Check2_3.SetCheck(0);
	m_Check2_4.SetCheck(0);
	Check2_1=FALSE;
	Check2_2=TRUE;
	Check2_3=FALSE;
	Check2_4=FALSE;
}

void CDialogCommon::OnCheck23() 
{
	m_Check2_1.SetCheck(0);
	m_Check2_2.SetCheck(0);
	m_Check2_3.SetCheck(1);
	m_Check2_4.SetCheck(0);
	Check2_1=FALSE;
	Check2_2=FALSE;
	Check2_3=TRUE;
	Check2_4=FALSE;
}

void CDialogCommon::OnCheck24() 
{
	m_Check2_1.SetCheck(0);
	m_Check2_2.SetCheck(0);
	m_Check2_3.SetCheck(0);
	m_Check2_4.SetCheck(1);
	Check2_1=FALSE;
	Check2_2=FALSE;
	Check2_3=FALSE;
	Check2_4=TRUE;
}

void CDialogCommon::OnCheck31() 
{
	m_Check3_1.SetCheck(1);
	m_Check3_2.SetCheck(0);
	m_Check3_3.SetCheck(0);
	m_Check3_4.SetCheck(0);
	Check3_1=TRUE;
	Check3_2=FALSE;
	Check3_3=FALSE;
	Check3_4=FALSE;
}

void CDialogCommon::OnCheck32() 
{
	m_Check3_1.SetCheck(0);
	m_Check3_2.SetCheck(1);
	m_Check3_3.SetCheck(0);
	m_Check3_4.SetCheck(0);
	Check3_1=FALSE;
	Check3_2=TRUE;
	Check3_3=FALSE;
	Check3_4=FALSE;
}

void CDialogCommon::OnCheck33() 
{
	m_Check3_1.SetCheck(0);
	m_Check3_2.SetCheck(0);
	m_Check3_3.SetCheck(1);
	m_Check3_4.SetCheck(0);
	Check3_1=FALSE;
	Check3_2=FALSE;
	Check3_3=TRUE;
	Check3_4=FALSE;
}

void CDialogCommon::OnCheck34() 
{
	m_Check3_1.SetCheck(0);
	m_Check3_2.SetCheck(0);
	m_Check3_3.SetCheck(0);
	m_Check3_4.SetCheck(1);
	Check3_1=FALSE;
	Check3_2=FALSE;
	Check3_3=FALSE;
	Check3_4=TRUE;
}

void CDialogCommon::OnCheck41() 
{
	m_Check4_1.SetCheck(1);
	m_Check4_2.SetCheck(0);
	m_Check4_3.SetCheck(0);
	m_Check4_4.SetCheck(0);
	Check4_1=TRUE;
	Check4_2=FALSE;
	Check4_3=FALSE;
	Check4_4=FALSE;
}

void CDialogCommon::OnCheck42() 
{
	m_Check4_1.SetCheck(0);
	m_Check4_2.SetCheck(1);
	m_Check4_3.SetCheck(0);
	m_Check4_4.SetCheck(0);
	Check4_1=FALSE;
	Check4_2=TRUE;
	Check4_3=FALSE;
	Check4_4=FALSE;
}

void CDialogCommon::OnCheck43() 
{
	m_Check4_1.SetCheck(0);
	m_Check4_2.SetCheck(0);
	m_Check4_3.SetCheck(1);
	m_Check4_4.SetCheck(0);
	Check4_1=FALSE;
	Check4_2=FALSE;
	Check4_3=TRUE;
	Check4_4=FALSE;
}

void CDialogCommon::OnCheck44() 
{
	m_Check4_1.SetCheck(0);
	m_Check4_2.SetCheck(0);
	m_Check4_3.SetCheck(0);
	m_Check4_4.SetCheck(1);
	Check4_1=FALSE;
	Check4_2=FALSE;
	Check4_3=FALSE;
	Check4_4=TRUE;
}

void CDialogCommon::OnCheck51() 
{
	m_Check5_1.SetCheck(1);
	m_Check5_2.SetCheck(0);
	m_Check5_3.SetCheck(0);
	m_Check5_4.SetCheck(0);
	Check5_1=TRUE;
	Check5_2=FALSE;
	Check5_3=FALSE;
	Check5_4=FALSE;
}

void CDialogCommon::OnCheck52() 
{
	m_Check5_1.SetCheck(0);
	m_Check5_2.SetCheck(1);
	m_Check5_3.SetCheck(0);
	m_Check5_4.SetCheck(0);
	Check5_1=FALSE;
	Check5_2=TRUE;
	Check5_3=FALSE;
	Check5_4=FALSE;
}

void CDialogCommon::OnCheck53() 
{
	m_Check5_1.SetCheck(0);
	m_Check5_2.SetCheck(0);
	m_Check5_3.SetCheck(1);
	m_Check5_4.SetCheck(0);
	Check5_1=FALSE;
	Check5_2=FALSE;
	Check5_3=TRUE;
	Check5_4=FALSE;
}

void CDialogCommon::OnCheck54() 
{
	m_Check5_1.SetCheck(0);
	m_Check5_2.SetCheck(0);
	m_Check5_3.SetCheck(0);
	m_Check5_4.SetCheck(1);
	Check5_1=FALSE;
	Check5_2=FALSE;
	Check5_3=FALSE;
	Check5_4=TRUE;
}

void CDialogCommon::OnCheck61() 
{
	m_Check6_1.SetCheck(1);
	m_Check6_2.SetCheck(0);
	m_Check6_3.SetCheck(0);
	m_Check6_4.SetCheck(0);
	Check6_1=TRUE;
	Check6_2=FALSE;
	Check6_3=FALSE;
	Check6_4=FALSE;
}

void CDialogCommon::OnCheck62() 
{
	m_Check6_1.SetCheck(0);
	m_Check6_2.SetCheck(1);
	m_Check6_3.SetCheck(0);
	m_Check6_4.SetCheck(0);
	Check6_1=FALSE;
	Check6_2=TRUE;
	Check6_3=FALSE;
	Check6_4=FALSE;
}

void CDialogCommon::OnCheck63() 
{
	m_Check6_1.SetCheck(0);
	m_Check6_2.SetCheck(0);
	m_Check6_3.SetCheck(1);
	m_Check6_4.SetCheck(0);
	Check6_1=FALSE;
	Check6_2=FALSE;
	Check6_3=TRUE;
	Check6_4=FALSE;
}

void CDialogCommon::OnCheck64() 
{
	m_Check6_1.SetCheck(0);
	m_Check6_2.SetCheck(0);
	m_Check6_3.SetCheck(0);
	m_Check6_4.SetCheck(1);
	Check6_1=FALSE;
	Check6_2=FALSE;
	Check6_3=FALSE;
	Check6_4=TRUE;
}

void CDialogCommon::OnCheck71() 
{
	m_Check7_1.SetCheck(1);
	m_Check7_2.SetCheck(0);
	m_Check7_3.SetCheck(0);
	m_Check7_4.SetCheck(0);
	Check7_1=TRUE;
	Check7_2=FALSE;
	Check7_3=FALSE;
	Check7_4=FALSE;
}

void CDialogCommon::OnCheck72() 
{
	m_Check7_1.SetCheck(0);
	m_Check7_2.SetCheck(1);
	m_Check7_3.SetCheck(0);
	m_Check7_4.SetCheck(0);
	Check7_1=FALSE;
	Check7_2=TRUE;
	Check7_3=FALSE;
	Check7_4=FALSE;
}

void CDialogCommon::OnCheck73() 
{
	m_Check7_1.SetCheck(0);
	m_Check7_2.SetCheck(0);
	m_Check7_3.SetCheck(1);
	m_Check7_4.SetCheck(0);
	Check7_1=FALSE;
	Check7_2=FALSE;
	Check7_3=TRUE;
	Check7_4=FALSE;
}

void CDialogCommon::OnCheck74() 
{
	m_Check7_1.SetCheck(0);
	m_Check7_2.SetCheck(0);
	m_Check7_3.SetCheck(0);
	m_Check7_4.SetCheck(1);
	Check7_1=FALSE;
	Check7_2=FALSE;
	Check7_3=FALSE;
	Check7_4=TRUE;
}

void CDialogCommon::OnCheck81() 
{
	m_Check8_1.SetCheck(1);
	m_Check8_2.SetCheck(0);
	m_Check8_3.SetCheck(0);
	m_Check8_4.SetCheck(0);
	Check8_1=TRUE;
	Check8_2=FALSE;
	Check8_3=FALSE;
	Check8_4=FALSE;
}

void CDialogCommon::OnCheck82() 
{
	m_Check8_1.SetCheck(0);
	m_Check8_2.SetCheck(1);
	m_Check8_3.SetCheck(0);
	m_Check8_4.SetCheck(0);
	Check8_1=FALSE;
	Check8_2=TRUE;
	Check8_3=FALSE;
	Check8_4=FALSE;
}

void CDialogCommon::OnCheck83() 
{
	m_Check8_1.SetCheck(0);
	m_Check8_2.SetCheck(0);
	m_Check8_3.SetCheck(1);
	m_Check8_4.SetCheck(0);
	Check8_1=FALSE;
	Check8_2=FALSE;
	Check8_3=TRUE;
	Check8_4=FALSE;
}

void CDialogCommon::OnCheck84() 
{
	m_Check8_1.SetCheck(0);
	m_Check8_2.SetCheck(0);
	m_Check8_3.SetCheck(0);
	m_Check8_4.SetCheck(1);
	Check8_1=FALSE;
	Check8_2=FALSE;
	Check8_3=FALSE;
	Check8_4=TRUE;
}

void CDialogCommon::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas1zeb.htm", HH_DISPLAY_TOPIC, 0);
}

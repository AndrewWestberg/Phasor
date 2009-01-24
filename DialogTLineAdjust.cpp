// DialogTLineAdjust.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "PhasorType.h"
#include "DialogTLineAdjust.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogTLineAdjust dialog


CDialogTLineAdjust::CDialogTLineAdjust(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogTLineAdjust::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogTLineAdjust)
	m_TLinePhase1 = 0.0;
	m_TLinePhase2 = 0.0;
	m_TLinePhase3 = 0.0;
	//}}AFX_DATA_INIT
}


void CDialogTLineAdjust::DoDataExchange(CDataExchange* pDX)
{
	int i,j;
	double modemin[4],modemax[4];
	double CurrentMinPhase,CurrentMaxPhase;
	for(i=0;i<4;i++)
	{
		modemin[i] = -180;
		modemax[i] = 180;
	}
	for(i=1;i<=p_Phasor->Modes;i++)
	{
		//find shortest tline for positive power towers
		for(j=1;j<=p_Phasor->Towers;j++)
		{
			if(p_Phasor->TowerPower[i][j] > 0) //do positive power towers only
			{
				CurrentMinPhase = -((p_Phasor->TlineLength[i][j]-1)*p_Phasor->Frequency*360)/(984*p_Phasor->TlineVelocity[i][j]/100);
				if(CurrentMinPhase > modemin[i])
					modemin[i] = CurrentMinPhase;
			}
		}
		//find shortest tline for negative power towers
		for(j=1;j<=p_Phasor->Towers;j++)
		{
			if(p_Phasor->TowerPower[i][j] < 0) //do negative power towers only
			{
				CurrentMaxPhase = ((p_Phasor->TlineLength[i][j]-1)*p_Phasor->Frequency*360)/(984*p_Phasor->TlineVelocity[i][j]/100);
				if(CurrentMaxPhase < modemax[i])
					modemax[i] = CurrentMaxPhase;
			}
		}
	}
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogTLineAdjust)
	DDX_Text(pDX, IDC_EDIT_TLINE_PHASE1, m_TLinePhase1);
	DDX_Text(pDX, IDC_EDIT_TLINE_PHASE2, m_TLinePhase2);
	DDX_Text(pDX, IDC_EDIT_TLINE_PHASE3, m_TLinePhase3);
	//}}AFX_DATA_MAP
	DDV_MinMaxDouble(pDX, m_TLinePhase1, modemin[1], modemax[1]);
	DDV_MinMaxDouble(pDX, m_TLinePhase2, modemin[2], modemax[2]);
	DDV_MinMaxDouble(pDX, m_TLinePhase3, modemin[3], modemax[3]);

}


BEGIN_MESSAGE_MAP(CDialogTLineAdjust, CDialog)
	//{{AFX_MSG_MAP(CDialogTLineAdjust)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogTLineAdjust message handlers

BOOL CDialogTLineAdjust::OnInitDialog() 
{

	CDialog::OnInitDialog();
	
	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	if(p_Phasor->Modes > 1)
	{
		GetDlgItem(IDC_EDIT_TLINE_PHASE2)->EnableWindow();
		GetDlgItem(IDC_EDIT_TLINE_PHASE2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC2)->EnableWindow();
		GetDlgItem(IDC_STATIC2)->ShowWindow(SW_SHOW);
	}
	if(p_Phasor->Modes > 2)
	{
		GetDlgItem(IDC_EDIT_TLINE_PHASE3)->EnableWindow();
		GetDlgItem(IDC_EDIT_TLINE_PHASE3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC3)->EnableWindow();
		GetDlgItem(IDC_STATIC3)->ShowWindow(SW_SHOW);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogTLineAdjust::OnOK() 
{
	action = 1;	
	CDialog::OnOK();
}

void CDialogTLineAdjust::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/tlineadjust.htm", HH_DISPLAY_TOPIC, 0);
}

void CDialogTLineAdjust::OnPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);
}

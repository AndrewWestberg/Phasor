// DialogPhasing.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "Cmplx.h"
#include "MainFrm.h"

#include "DialogPhasing.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CDialogPhasing dialog


CDialogPhasing::CDialogPhasing(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogPhasing::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogPhasing)
	m_ACU1 = 0.0;
	m_ACU2 = 0.0;
	m_ACU3 = 0.0;
	m_ACU4 = 0.0;
	m_ACU5 = 0.0;
	m_ACU6 = 0.0;
	m_ACU7 = 0.0;
	m_ACU8 = 0.0;
	m_CPTee = 0.0;
	m_PDPhase2 = 0.0;
	m_PDPhase1 = 0.0;
	m_PDPhase3 = 0.0;
	m_PDPhase4 = 0.0;
	m_PDPhase5 = 0.0;
	m_PDPhase6 = 0.0;
	m_PDPhase7 = 0.0;
	m_PDPhase8 = 0.0;
	m_PShifter1 = 0.0;
	m_PShifter2 = 0.0;
	m_PShifter3 = 0.0;
	m_PShifter4 = 0.0;
	m_PShifter5 = 0.0;
	m_PShifter6 = 0.0;
	m_PShifter7 = 0.0;
	m_PShifter8 = 0.0;
	m_PDType2 = _T("");
	m_PDType1 = _T("");
	m_PDType3 = _T("");
	m_PDType4 = _T("");
	m_PDType5 = _T("");
	m_PDType6 = _T("");
	m_PDType7 = _T("");
	m_PDType8 = _T("");
	m_BusPhase = 0;
	//}}AFX_DATA_INIT
}


void CDialogPhasing::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogPhasing)
	DDX_Control(pDX, IDC_UH, m_uh);
	DDX_Control(pDX, IDC_PDTYPE8, m_PDControl8);
	DDX_Control(pDX, IDC_PDTYPE7, m_PDControl7);
	DDX_Control(pDX, IDC_PDTYPE6, m_PDControl6);
	DDX_Control(pDX, IDC_PDTYPE5, m_PDControl5);
	DDX_Control(pDX, IDC_PDTYPE4, m_PDControl4);
	DDX_Control(pDX, IDC_PDTYPE3, m_PDControl3);
	DDX_Control(pDX, IDC_PDTYPE1, m_PDControl1);
	DDX_Control(pDX, IDC_PDTYPE2, m_PDControl2);
	DDX_Text(pDX, IDC_EDIT_ACU1, m_ACU1);
	DDX_Text(pDX, IDC_EDIT_ACU2, m_ACU2);
	DDX_Text(pDX, IDC_EDIT_ACU3, m_ACU3);
	DDX_Text(pDX, IDC_EDIT_ACU4, m_ACU4);
	DDX_Text(pDX, IDC_EDIT_ACU5, m_ACU5);
	DDX_Text(pDX, IDC_EDIT_ACU6, m_ACU6);
	DDX_Text(pDX, IDC_EDIT_ACU7, m_ACU7);
	DDX_Text(pDX, IDC_EDIT_ACU8, m_ACU8);
	DDX_Text(pDX, IDC_EDIT_CPTEE, m_CPTee);
	DDV_MinMaxDouble(pDX, m_CPTee, -120., 120.);
	DDX_Text(pDX, IDC_EDIT_PDPHASE2, m_PDPhase2);
	DDX_Text(pDX, IDC_EDIT_PDPHASE1, m_PDPhase1);
	DDX_Text(pDX, IDC_EDIT_PDPHASE3, m_PDPhase3);
	DDX_Text(pDX, IDC_EDIT_PDPHASE4, m_PDPhase4);
	DDX_Text(pDX, IDC_EDIT_PDPHASE5, m_PDPhase5);
	DDX_Text(pDX, IDC_EDIT_PDPHASE6, m_PDPhase6);
	DDX_Text(pDX, IDC_EDIT_PDPHASE7, m_PDPhase7);
	DDX_Text(pDX, IDC_EDIT_PDPHASE8, m_PDPhase8);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER1, m_PShifter1);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER2, m_PShifter2);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER3, m_PShifter3);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER4, m_PShifter4);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER5, m_PShifter5);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER6, m_PShifter6);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER7, m_PShifter7);
	DDX_Text(pDX, IDC_EDIT_PSHIFTER8, m_PShifter8);
	DDX_CBString(pDX, IDC_PDTYPE2, m_PDType2);
	DDX_CBString(pDX, IDC_PDTYPE1, m_PDType1);
	DDX_CBString(pDX, IDC_PDTYPE3, m_PDType3);
	DDX_CBString(pDX, IDC_PDTYPE4, m_PDType4);
	DDX_CBString(pDX, IDC_PDTYPE5, m_PDType5);
	DDX_CBString(pDX, IDC_PDTYPE6, m_PDType6);
	DDX_CBString(pDX, IDC_PDTYPE7, m_PDType7);
	DDX_CBString(pDX, IDC_PDTYPE8, m_PDType8);
	DDX_Text(pDX, IDC_EDIT_BUSPHASE, m_BusPhase);
	//}}AFX_DATA_MAP
char str[60];
	if((pDX->m_bSaveAndValidate) && (action==1))
		if(m_CPTee>-30 && m_CPTee<30 && !singletower)
		{	
			sprintf_s(str,60,"ERROR: Common Point Tee Phase must be greater than 30°");
			AfxMessageBox(str);
			DDX_Text(pDX, IDC_EDIT_CPTEE, m_CPTee);
			pDX->Fail();
		}
}
BEGIN_MESSAGE_MAP(CDialogPhasing, CDialog)
	//{{AFX_MSG_MAP(CDialogPhasing)
	ON_EN_SETFOCUS(IDC_EDIT_CPTEE, OnSetfocusEditCptee)
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER1, OnKillfocusEditPshifter1)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER2, OnKillfocusEditPshifter2)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER3, OnKillfocusEditPshifter3)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER4, OnKillfocusEditPshifter4)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER5, OnKillfocusEditPshifter5)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER6, OnKillfocusEditPshifter6)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER7, OnKillfocusEditPshifter7)
	ON_EN_KILLFOCUS(IDC_EDIT_PSHIFTER8, OnKillfocusEditPshifter8)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU1, OnKillfocusEditAcu1)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU2, OnKillfocusEditAcu2)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU3, OnKillfocusEditAcu3)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU4, OnKillfocusEditAcu4)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU5, OnKillfocusEditAcu5)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU6, OnKillfocusEditAcu6)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU7, OnKillfocusEditAcu7)
	ON_EN_KILLFOCUS(IDC_EDIT_ACU8, OnKillfocusEditAcu8)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE1, OnKillfocusEditPdphase1)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE2, OnKillfocusEditPdphase2)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE3, OnKillfocusEditPdphase3)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE4, OnKillfocusEditPdphase4)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE5, OnKillfocusEditPdphase5)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE6, OnKillfocusEditPdphase6)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE7, OnKillfocusEditPdphase7)
	ON_EN_KILLFOCUS(IDC_EDIT_PDPHASE8, OnKillfocusEditPdphase8)
	ON_BN_CLICKED(IDC_INITIALVALUES, OnInitialvalues)
	ON_EN_CHANGE(IDC_EDIT_CPTEE, OnChangeEditCptee)
	ON_CBN_CLOSEUP(IDC_PDTYPE2, OnCloseupPdtype2)
	ON_CBN_CLOSEUP(IDC_PDTYPE1, OnCloseupPdtype1)
	ON_CBN_CLOSEUP(IDC_PDTYPE3, OnCloseupPdtype3)
	ON_CBN_CLOSEUP(IDC_PDTYPE4, OnCloseupPdtype4)
	ON_CBN_CLOSEUP(IDC_PDTYPE5, OnCloseupPdtype5)
	ON_CBN_CLOSEUP(IDC_PDTYPE6, OnCloseupPdtype6)
	ON_CBN_CLOSEUP(IDC_PDTYPE7, OnCloseupPdtype7)
	ON_CBN_CLOSEUP(IDC_PDTYPE8, OnCloseupPdtype8)
	ON_EN_KILLFOCUS(IDC_EDIT_BUSPHASE, OnKillfocusEditBusphase)
	ON_CBN_CLOSEUP(IDC_UH, OnCloseupUh)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogPhasing message handlers

void CDialogPhasing::OnSetfocusEditCptee() 
{
	//erase towers not existing
	if(towers<8) //only one tower
	{
		GetDlgItem(IDC_LINE1_8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_LINE2_8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_LINE3_8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_LINE4_8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_DOWN8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_ACU8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_ACU8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_PDPHASE8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_PSHIFTER8)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_PDTYPE8)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_IMPED8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_PHASE8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_POWER8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TLINEPHASE8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TOWER8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_Z8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_W8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_D8)->ShowWindow(SW_HIDE);
		if(towers<7)
		{
			GetDlgItem(IDC_LINE1_7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_LINE2_7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_LINE3_7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_LINE4_7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_DOWN7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDIT_ACU7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDIT_ACU7)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PDPHASE7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDIT_PDPHASE7)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDIT_PSHIFTER7)->EnableWindow(FALSE);
			GetDlgItem(IDC_PDTYPE7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_PDTYPE7)->EnableWindow(FALSE);
			GetDlgItem(IDC_STATIC_IMPED7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_PHASE7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_POWER7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_TLINEPHASE7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_TOWER7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_Z7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_W7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D7)->ShowWindow(SW_HIDE);
			if(towers<6)
			{
				GetDlgItem(IDC_LINE1_6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_LINE2_6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_LINE3_6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_LINE4_6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_DOWN6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_EDIT_ACU6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_EDIT_ACU6)->EnableWindow(FALSE);
				GetDlgItem(IDC_EDIT_PDPHASE6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_EDIT_PDPHASE6)->EnableWindow(FALSE);
				GetDlgItem(IDC_EDIT_PSHIFTER6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_EDIT_PSHIFTER6)->EnableWindow(FALSE);
				GetDlgItem(IDC_PDTYPE6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_PDTYPE6)->EnableWindow(FALSE);
				GetDlgItem(IDC_STATIC_IMPED6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_STATIC_PHASE6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_STATIC_POWER6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_STATIC_TLINEPHASE6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_STATIC_TOWER6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_STATIC_Z6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_W6)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_D6)->ShowWindow(SW_HIDE);
				if(towers<5)
				{
					GetDlgItem(IDC_LINE1_5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_LINE2_5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_LINE3_5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_LINE4_5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_DOWN5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_EDIT_ACU5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_EDIT_ACU5)->EnableWindow(FALSE);
					GetDlgItem(IDC_EDIT_PDPHASE5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_EDIT_PDPHASE5)->EnableWindow(FALSE);
					GetDlgItem(IDC_EDIT_PSHIFTER5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_EDIT_PSHIFTER5)->EnableWindow(FALSE);
					GetDlgItem(IDC_PDTYPE5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_PDTYPE5)->EnableWindow(FALSE);
					GetDlgItem(IDC_STATIC_IMPED5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_STATIC_PHASE5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_STATIC_POWER5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_STATIC_TLINEPHASE5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_STATIC_TOWER5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_STATIC_Z5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_W5)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_D5)->ShowWindow(SW_HIDE);
					if(towers<4)
					{
						GetDlgItem(IDC_LINE1_4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_LINE2_4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_LINE3_4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_LINE4_4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_DOWN4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_EDIT_ACU4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_EDIT_ACU4)->EnableWindow(FALSE);
						GetDlgItem(IDC_EDIT_PDPHASE4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_EDIT_PDPHASE4)->EnableWindow(FALSE);
						GetDlgItem(IDC_EDIT_PSHIFTER4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_EDIT_PSHIFTER4)->EnableWindow(FALSE);
						GetDlgItem(IDC_PDTYPE4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_PDTYPE4)->EnableWindow(FALSE);
						GetDlgItem(IDC_STATIC_IMPED4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_STATIC_PHASE4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_STATIC_POWER4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_STATIC_TLINEPHASE4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_STATIC_TOWER4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_STATIC_Z4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_W4)->ShowWindow(SW_HIDE);
						GetDlgItem(IDC_D4)->ShowWindow(SW_HIDE);
						if(towers<3)
						{
							GetDlgItem(IDC_LINE1_3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_LINE2_3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_LINE3_3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_LINE4_3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_DOWN3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_EDIT_ACU3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_EDIT_ACU3)->EnableWindow(FALSE);
							GetDlgItem(IDC_EDIT_PDPHASE3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_EDIT_PDPHASE3)->EnableWindow(FALSE);
							GetDlgItem(IDC_EDIT_PSHIFTER3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_EDIT_PSHIFTER3)->EnableWindow(FALSE);
							GetDlgItem(IDC_PDTYPE3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_PDTYPE3)->EnableWindow(FALSE);
							GetDlgItem(IDC_STATIC_IMPED3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_STATIC_PHASE3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_STATIC_POWER3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_STATIC_TLINEPHASE3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_STATIC_TOWER3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_STATIC_Z3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_W3)->ShowWindow(SW_HIDE);
							GetDlgItem(IDC_D3)->ShowWindow(SW_HIDE);
							if(towers<2)
							{
								GetDlgItem(IDC_LINE1_2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_LINE2_2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_LINE3_2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_LINE4_2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_DOWN2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_EDIT_ACU2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_EDIT_ACU2)->EnableWindow(FALSE);
								GetDlgItem(IDC_EDIT_PDPHASE2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_EDIT_PDPHASE2)->EnableWindow(FALSE);
								GetDlgItem(IDC_EDIT_PSHIFTER2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_EDIT_PSHIFTER2)->EnableWindow(FALSE);
								GetDlgItem(IDC_PDTYPE2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_PDTYPE2)->EnableWindow(FALSE);
								GetDlgItem(IDC_STATIC_IMPED2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_STATIC_PHASE2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_STATIC_POWER2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_STATIC_TLINEPHASE2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_STATIC_TOWER2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_STATIC_Z2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_W2)->ShowWindow(SW_HIDE);
								GetDlgItem(IDC_D2)->ShowWindow(SW_HIDE);
							}
						}
					}
				}
			}
		}
	}
	Display();
}

void CDialogPhasing::OnPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

void CDialogPhasing::OnOK() 
{
	GetDlgItem(IDOK)->SetFocus();
	action=1;	
	CDialog::OnOK();
}

void CDialogPhasing::CalcInitialValues()
{
int type,twrtyp[9],divphs,ihold, l, i, phs;
double pi=4*atan(1.),twrphs[9],busres;
double shuntphase[9], phsscr,totscr,twrscr,subscr;
double pwdphs[9],atu,phshft[9],atuphs[9];
Cmplx PDImped[9],zsub[9],z1,ztotal;

	BusImped.Setcomplex(50,0);
	for(i=1;i<=8;i++)
	{
		pwdphs[i]=0;
		phshft[i]=0;
		atuphs[i]=0;
		twrtyp[i]=0;
	}
	for(i=1;i<=towers;i++)
		twrphs[i]=(atan2(DriveCurrent[i].getim(),DriveCurrent[i].getre()))*180/pi;
	hipower=1;
	for(i=2;i<=towers;i++)
		if (TowerPower[hipower]<TowerPower[i])
			hipower=i;

	PDImped[hipower]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));
	shuntphase[hipower]=0;
	for(i=1;i<=towers;i++)
	{
		if(i!=hipower)
			PwrDiv(Frequency, 50.0, uh, TowerPower[hipower], TowerPower[i], 
				shuntphase[i], uhtop[i], uhbottom[i], uhmutual[i], PDImped[i]); 
	
	}		
	phsscr=-999;
	for(ihold=0;ihold<356;ihold+=5)
	{
		totscr=0;
		for(i=1;i<=towers;i++)
		{
			if(FieldRatio[i]==0)
				continue;
			twrscr=-999;
			type=0;
			for(phs=0;phs<121;phs+=5)
			{
				if(phs>=50 || phs==0.)
				{
					subscr=0;
					if(phs==0) subscr+=10;
					if(phs==70) subscr+=.5;
					if(phs==75) subscr+=1.5;
					if(phs==80) subscr+=2.5;
					if(phs==85) subscr+=4;
					if(phs==90) subscr+=5;
					if(phs==95) subscr+=4;
					if(phs==100) subscr+=1.5;
					if(phs==105) subscr+=1;
					if(phs==110) subscr+=.5;
					atu=twrphs[i]-shuntphase[i]-phs-ihold-TlinePhase[i];
					if(TowerPower[i]<0)
						atu=-twrphs[i]-180-shuntphase[i]-phs+ihold-TlinePhase[i];
					while(atu>=180)
						atu-=360;
					while(atu<=-180)
						atu+=360;
					if(fabs(atu)<=60 && fabs(atu)>50) subscr+=4;
					if(fabs(atu)<=70 && fabs(atu)>60) subscr+=6;
					if(fabs(atu)<=90 && fabs(atu)>70) subscr+=8;
					if(fabs(atu)<=100 && fabs(atu)>90) subscr+=6;
					if(fabs(atu)<=110 && fabs(atu)>100) subscr+=4;
					if(fabs(atu)<=120 && fabs(atu)>110) subscr+=1;
					if(fabs(atu)<40 || fabs(atu)>120) subscr-=2000;
					if(fabs(atu)>50 && fabs(atu)<=120)
					{
						if(atu<0 && DriveImpedance[i].getim()>0) subscr+=5;
						if(atu>0 && DriveImpedance[i].getim()<0) subscr+=5;
					}
					subscr*=sqrt(fabs(TowerPower[i]));
					if(subscr>twrscr)
					{
						twrscr=subscr;
						twrtyp[i]=type;
						pwdphs[i]=shuntphase[i];
						atuphs[i]=atu;
						phshft[i]=phs;
						zsub[i]=PDImped[i];
					}
				}
			}//end loop 24
			for(phs=-50;phs>-121;phs-=5)//begin loop 124
			{
				subscr=0;
				if(phs==-70) subscr+=.5;
				if(phs==-75) subscr+=1.5;
				if(phs==-80) subscr+=2.5;
				if(phs==-85) subscr+=4;
				if(phs==-90) subscr+=5;
				if(phs==-95) subscr+=4;
				if(phs==-100) subscr+=1.5;
				if(phs==-105) subscr+=1;
				if(phs==-110) subscr+=.5;
				atu=twrphs[i]-shuntphase[i]-phs-ihold-TlinePhase[i];
				if(TowerPower[i]<0)
					atu=-twrphs[i]-180-shuntphase[i]-phs+ihold-TlinePhase[i];
				while(atu>=180)
					atu-=360;
				while(atu<=-180)
					atu+=360;
				if(fabs(atu)<=60 && fabs(atu)>50) subscr+=4;
				if(fabs(atu)<=70 && fabs(atu)>60) subscr+=6;
				if(fabs(atu)<=90 && fabs(atu)>70) subscr+=8;
				if(fabs(atu)<=100 && fabs(atu)>90) subscr+=6;
				if(fabs(atu)<=110 && fabs(atu)>100) subscr+=4;
				if(fabs(atu)<=120 && fabs(atu)>110) subscr+=1;
				if(fabs(atu)<40 || fabs(atu)>120) subscr-=2000;
				if(fabs(atu)>50 && fabs(atu)<=120)
				{
					if(atu<0 && DriveImpedance[i].getim()>0) subscr+=5;
					if(atu>0 && DriveImpedance[i].getim()<0) subscr+=5;
				}
				subscr*=sqrt(fabs(TowerPower[i]));
				if(subscr>twrscr)
				{
					twrscr=subscr;
					twrtyp[i]=type;
					pwdphs[i]=shuntphase[i];
					atuphs[i]=atu;
					phshft[i]=phs;
					zsub[i]=PDImped[i];
				}
			}//end loop 124
			//8 continue
			if(PwrDivider>1)
			{
				type=1;
				phs=0;
				for(divphs=0;divphs<111;divphs+=5)//begin loop 4
				{
					if(divphs>=70 || (i==hipower && divphs==0))
					{
						subscr=0;
						if(divphs==0) subscr+=15;
						if(divphs==70) subscr+=1;
						if(divphs==75) subscr+=3;
						if(divphs==80) subscr+=5;
						if(divphs==85) subscr+=8;
						if(divphs==90) subscr+=10;
						if(divphs==95) subscr+=8;
						if(divphs==100) subscr+=3;
						if(divphs==105) subscr+=2;
						if(divphs==110) subscr+=1;
						atu=twrphs[i]-ihold-divphs-TlinePhase[i];
						if(TowerPower[i]<0) atu=-twrphs[i]-180-divphs+ihold-TlinePhase[i];
						while(atu>=180) atu-=360;
						while(atu<=-180) atu+=360;
						if(fabs(atu)<=60 && fabs(atu)>50) subscr+=4;
						if(fabs(atu)<=70 && fabs(atu)>60) subscr+=6;
						if(fabs(atu)<=90 && fabs(atu)>70) subscr+=8;
						if(fabs(atu)<=100 && fabs(atu)>90) subscr+=6;
						if(fabs(atu)<=110 && fabs(atu)>100) subscr+=4;
						if(fabs(atu)<=120 && fabs(atu)>110) subscr+=1;
						if(fabs(atu)<40 || fabs(atu)>120) subscr-=2000;
						if(fabs(atu)>50 && fabs(atu)<=120)
						{
							if(atu<0 && DriveImpedance[i].getim()>0) subscr+=5;
							if(atu>0 && DriveImpedance[i].getim()<0) subscr+=5;
						}
						subscr*=sqrt(fabs(TowerPower[i]));
						if(subscr>twrscr)
						{
							twrscr=subscr;
							twrtyp[i]=type;
							if(divphs==0)
								twrtyp[i]=0;
							pwdphs[i]=divphs;
							atuphs[i]=atu;
							phshft[i]=phs;
							zsub[i]=50;
							if(i==hipower && divphs==0)
								zsub[i]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));
							if(divphs!=0)
							{
								busres=TowerPower[hipower]*50/TowerPower[i];//FIND OUT WHAT 'R' IS
								z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(divphs*pi/180));
								if(divphs!=90) 
									z1=z1+Cmplx(0,1/fabs(busres)/tan(divphs*pi/180));
								z1=-1/z1;
								zsub[i]=busres*z1/(busres+z1);
								if(PwrDivider==2)
								{
									twrtyp[i]=2;
									zsub[i]=Cmplx(busres,0);
								}
							}
						}
					}
				}//end loop 4
				for(divphs=-70;divphs>-110;divphs-=5)
				{
					subscr=0;
					if(divphs==-70) subscr+=1;
					if(divphs==-75) subscr+=3;
					if(divphs==-80) subscr+=5;
					if(divphs==-85) subscr+=8;
					if(divphs==-90) subscr+=10;
					if(divphs==-95) subscr+=8;
					if(divphs==-100) subscr+=3;
					if(divphs==-105) subscr+=2;
					if(divphs==-110) subscr+=1;
					atu=twrphs[i]-ihold-divphs-TlinePhase[i];
					if(TowerPower[i]<0)
						atu=-twrphs[i]-180-divphs+ihold-TlinePhase[i];
					while(atu>=180) atu-=360;
					while(atu<=-180) atu+=360;
					if(fabs(atu)<=60 && fabs(atu)>50) subscr+=4;
					if(fabs(atu)<=70 && fabs(atu)>60) subscr+=6;
					if(fabs(atu)<=90 && fabs(atu)>70) subscr+=8;
					if(fabs(atu)<=100 && fabs(atu)>90) subscr+=6;
					if(fabs(atu)<=110 && fabs(atu)>100) subscr+=4;
					if(fabs(atu)<=120 && fabs(atu)>110) subscr+=1;
					if(fabs(atu)<40 || fabs(atu)>120) subscr-=2000;
					if(fabs(atu)>50 && fabs(atu)<=120)
					{
						if(atu<0 && DriveImpedance[i].getim()>0) subscr+=5;
						if(atu>0 && DriveImpedance[i].getim()<0) subscr+=5;
					}
					subscr*=sqrt(fabs(TowerPower[i]));
					if(subscr>twrscr)
					{
						twrscr=subscr;
						twrtyp[i]=type;
						pwdphs[i]=divphs;
						atuphs[i]=atu;
						phshft[i]=phs;
						busres=TowerPower[hipower]*50/TowerPower[i];
						z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(divphs*pi/180));
						if(divphs!=-90)
							z1=z1+Cmplx(0,1/fabs(busres)/tan(divphs*pi/180));
						z1=-1/z1;
						zsub[i]=busres*z1/(busres+z1);
						if(PwrDivider==2)
						{
							twrtyp[i]=2;
							zsub[i]=busres;
						}
					}
				}//do 14
			}//end if statement to goto 97	
			totscr+=twrscr;
		}//end loop 3
		for (l=1;l<=towers;l++)
			if(FieldRatio[l]!=0)
			{
				ztotal=zsub[l];
				break;
			}
		for(l=l+1;l<=towers;l++)
			if(FieldRatio[l]!=0)
			{
				ztotal=ztotal*zsub[l]/(ztotal+zsub[l]);
			}
		totscr*=sqrt(ztotal.getre());
		if(totscr>phsscr)
		{
			phsscr=totscr;
			for(l=1;l<=towers;l++)
				finpdz[l]=zsub[l];

			if(twrtyp[1]==0)m_PDType1="Shunt";
			else if(twrtyp[1]==1)m_PDType1="PI";
				else m_PDType1="Tee";
			if(twrtyp[2]==0)m_PDType2="Shunt";
			else if(twrtyp[2]==1)m_PDType2="PI";
				else m_PDType2="Tee";
			if(twrtyp[3]==0)m_PDType3="Shunt";
			else if(twrtyp[3]==1)m_PDType3="PI";
				else m_PDType3="Tee";
			if(twrtyp[4]==0)m_PDType4="Shunt";
			else if(twrtyp[4]==1)m_PDType4="PI";
				else m_PDType4="Tee";
			if(twrtyp[5]==0)m_PDType5="Shunt";
			else if(twrtyp[5]==1)m_PDType5="PI";
				else m_PDType5="Tee";
			if(twrtyp[6]==0)m_PDType6="Shunt";
			else if(twrtyp[6]==1)m_PDType6="PI";
				else m_PDType6="Tee";
			if(twrtyp[7]==0)m_PDType7="Shunt";
			else if(twrtyp[7]==1)m_PDType7="PI";
				else m_PDType7="Tee";
			if(twrtyp[8]==0)m_PDType8="Shunt";
			else if(twrtyp[8]==1)m_PDType8="PI";
				else m_PDType8="Tee";
			m_PDPhase1=pwdphs[1];
			m_PDPhase2=pwdphs[2];
			m_PDPhase3=pwdphs[3];
			m_PDPhase4=pwdphs[4];
			m_PDPhase5=pwdphs[5];
			m_PDPhase6=pwdphs[6];
			m_PDPhase7=pwdphs[7];
			m_PDPhase8=pwdphs[8];
			m_ACU1=atuphs[1];
			m_ACU2=atuphs[2];
			m_ACU3=atuphs[3];
			m_ACU4=atuphs[4];
			m_ACU5=atuphs[5];
			m_ACU6=atuphs[6];
			m_ACU7=atuphs[7];
			m_ACU8=atuphs[8];
			m_PShifter1=phshft[1];
			m_PShifter2=phshft[2];
			m_PShifter3=phshft[3];
			m_PShifter4=phshft[4];
			m_PShifter5=phshft[5];
			m_PShifter6=phshft[6];
			m_PShifter7=phshft[7];
			m_PShifter8=phshft[8];
			
			m_BusPhase=ihold;
			BusImped=ztotal;//BusImped needs to come out eventually
		}
	}//end loop 2
	BeenCalculated=TRUE;
}//end CalcInitialValues

void CDialogPhasing::PwrDiv(double Frequency, double PDImpedhi, int uh, double TowerPowerhi, 
							double TowerPower, double& shuntphase, double& uhtop, double& uhbottom, 
							double& uhmutual, Cmplx& PDImped)

{
double pi=4*atan(1.),g1=0.,r1,r2;
double w,xl1,xl2,top,bot,g,xl,ll,ul,c=0,xx,c5,v;
double xi1,xi2,g7;
Cmplx zl,zb,zt;

BOOL Negative=FALSE;

	w=2*pi*Frequency;
	if(TowerPower<0.)
	{
		TowerPower=-TowerPower;
		Negative=TRUE;
	}
	r1=TowerPowerhi*PDImpedhi/TowerPower;
	
	ll=0.;
	ul=uh;
	do 
	{
		xl1=(ll+ul)/2;
		uhmutual=sqrt(pow((.0625*xl1),2)-.0625*xl1*(xl1-uh))-.0625*xl1;
		xl2=uhmutual*uhmutual/.0625/xl1;
		top=xl1+uhmutual;
		bot=xl2+uhmutual;
		xl=(w*w*PDImpedhi*bot*uhmutual+w*w*PDImpedhi*bot*(bot-uhmutual))/(PDImpedhi*PDImpedhi+w*w*pow(bot-uhmutual,2));
		g=(w*PDImpedhi*PDImpedhi*bot-pow(w,3)*bot*uhmutual*(bot-uhmutual))/(PDImpedhi*PDImpedhi+w*w*pow(bot-uhmutual,2))+w*top;
		if(xl==0.)
			xl=1*10^-25;
		r2=(xl*xl+g*g)/xl;
		if((r2-r1)<.00001 && (r2-r1)>-.00001)
			break;
		if(r2<r1)
			ll=xl1;
		else
			ul=xl1;
	} while((r2-r1)>.00001 || (r2-r1)<-.00001);
	if(c==0.)
		c=PDImpedhi;
	if(Negative)
		xl=-xl;
	xx=pow(c+xl,2)+pow(g+g1,2);
	c5=c;
	c=((c+xl)*(c*xl-g1*g)+(g+g1)*(xl*g1+c*g))/xx;
	g1=((c5+xl)*(xl*g1+c5*g)-(g+g1)*(c5*xl-g1*g))/xx;
	if(Negative)
		xl=-xl;
	xi1=sqrt(TowerPower/xl);
	v=(pow(-w*uhmutual,2)+pow(PDImpedhi,2))/PDImpedhi;
	v=sqrt(TowerPower*v);
	xi2=v/(w*(xl2+uhmutual));
	g7=g-w*top;
	shuntphase=-atan(g/xl);
	shuntphase=shuntphase+atan(g7/xl);
	shuntphase=shuntphase-atan(-w*uhmutual/PDImpedhi);
	shuntphase=shuntphase*180/pi;
	zl=Cmplx(PDImpedhi,-uhmutual*w);
	zb=Cmplx(0.,(xl2+uhmutual)*w);
	zt=Cmplx(0.,(xl1+uhmutual)*w);
	PDImped=zl*zb/(zl+zb);
	PDImped=PDImped+zt;
	if(Negative)
		PDImped=Cmplx(-PDImped.getre(),PDImped.getim());
	uhtop=xl1+uhmutual;
	uhbottom=xl2+uhmutual;
}


BOOL CDialogPhasing::OnInitDialog() 
{
int t=0;
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI
	
	for(int i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
			t++;
	}
	if(t==1)
		singletower=TRUE;
	else
		singletower=FALSE;

	SetWindowText(title);
	if(CoilDBase==1)//lba
	{
		m_uh.AddString("20");
		m_uh.AddString("35");
		m_uh.AddString("50");
	}
	else if(CoilDBase==2)//kintronics/harris
	{
		if(HARRIS)
		{
			m_uh.AddString("17");
			m_uh.AddString("26");
			m_uh.AddString("42");
		}
		else
		{
			m_uh.AddString("20");
			m_uh.AddString("25");
			m_uh.AddString("35");
			m_uh.AddString("40");
			m_uh.AddString("50");
		}
	}
	else//phasetek
	{
		m_uh.AddString("22");
		m_uh.AddString("28");
		m_uh.AddString("35");
		m_uh.AddString("40");
		m_uh.AddString("50");
	}
	char s[5];
	sprintf_s(s,5,"%d",uh);
	if(BeenCalculated==FALSE || m_uh.FindString(-1,s)==CB_ERR)
	{
		if(HARRIS)
		{
			if(CoilDBase==2)
			{
				uh=42;
				m_uh.SetCurSel(2);
			}
			else if(CoilDBase==1)
			{
				uh=35;
				m_uh.SetCurSel(1);
			}
			else
			{
				uh=35;
				m_uh.SetCurSel(2);
			}
		}
		else
		{
			uh=35;
		}
		CalcInitialValues();	
	}
	
	if(HARRIS)
	{
		switch(hipower)
		{
		case 1:
			m_PDControl1.AddString("None");
			break;
		case 2:
			m_PDControl2.AddString("None");
			break;
		case 3:
			m_PDControl3.AddString("None");
			break;
		case 4:
			m_PDControl4.AddString("None");
			break;
		case 5:
			m_PDControl5.AddString("None");
			break;
		case 6:
			m_PDControl6.AddString("None");
			break;
		case 7:
			m_PDControl7.AddString("None");
			break;
		case 8:
			m_PDControl8.AddString("None");
			break;
		}
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void CDialogPhasing::Display()
{
double pi=4*atan(1.0);
char str[50];
	//fix power divider phases if towers have same power
	if(m_PDPhase1>-.0000001 && m_PDPhase1<.0000001)
		m_PDPhase1=0;
	if(m_PDPhase2>-.0000001 && m_PDPhase2<.0000001)
		m_PDPhase2=0;
	if(m_PDPhase3>-.0000001 && m_PDPhase3<.0000001)
		m_PDPhase3=0;
	if(m_PDPhase4>-.0000001 && m_PDPhase4<.0000001)
		m_PDPhase4=0;
	if(m_PDPhase5>-.0000001 && m_PDPhase5<.0000001)
		m_PDPhase5=0;
	if(m_PDPhase6>-.0000001 && m_PDPhase6<.0000001)
		m_PDPhase6=0;
	if(m_PDPhase7>-.0000001 && m_PDPhase7<.0000001)
		m_PDPhase7=0;
	if(m_PDPhase8>-.0000001 && m_PDPhase8<.0000001)
		m_PDPhase8=0;

	sprintf_s(str,50,"%1.2f",m_CPTee);
	SetDlgItemText(IDC_EDIT_CPTEE, str);
	SetDlgItemText(IDC_STATIC_BUSIMPED, BusImped.getstring(str, 50));
	SetDlgItemInt(IDC_EDIT_BUSPHASE, m_BusPhase);
	if(CoilDBase==1)//lba
	{
		switch(uh)
		{
		case 20:
			m_uh.SetCurSel(0);
		break;
		case 35:
			m_uh.SetCurSel(1);
		break;
		case 50:
			m_uh.SetCurSel(2);
		break;
		}
	}
	else if(CoilDBase==2)//kintronic
	{
		switch(uh)
		{
		//harris
		case 17:
			m_uh.SetCurSel(0);
		break;
		case 26:
			m_uh.SetCurSel(1);
		break;
		case 42:
			m_uh.SetCurSel(2);
		break;

		//kintronic
		case 20:
			m_uh.SetCurSel(0);
		break;
		case 25:
			m_uh.SetCurSel(1);
		break;
		case 35:
			m_uh.SetCurSel(2);
		break;
		case 40:
			m_uh.SetCurSel(3);
		break;
		case 50:
			m_uh.SetCurSel(4);
		break;
		}
	}
	else//phasetek
	{
		switch(uh)
		{
		case 22:
			m_uh.SetCurSel(0);
		break;
		case 28:
			m_uh.SetCurSel(1);
		break;
		case 35:
			m_uh.SetCurSel(2);
		break;
		case 40:
			m_uh.SetCurSel(3);
		break;
		case 50:
			m_uh.SetCurSel(4);
		break;
		}
	}

	//do tower 1
	if(m_PDType1=="Shunt")
		m_PDControl1.SetCurSel(0);
	else if(m_PDType1=="Tee")
		m_PDControl1.SetCurSel(1);
	else if(m_PDType1=="PI")
		m_PDControl1.SetCurSel(2);
	else
		m_PDControl1.SetCurSel(3);
	sprintf_s(str,50,"%1.2f",m_PDPhase1);
	SetDlgItemText(IDC_EDIT_PDPHASE1, str);
	sprintf_s(str,50,"%1.2f",m_PShifter1);
	SetDlgItemText(IDC_EDIT_PSHIFTER1, str);
	sprintf_s(str,50,"%1.2f",TlinePhase[1]);
	SetDlgItemText(IDC_STATIC_TLINEPHASE1, str);
	SetDlgItemText(IDC_STATIC_Z1, "50.000");
	sprintf_s(str,50,"%1.2f",m_ACU1);
	SetDlgItemText(IDC_EDIT_ACU1, str);
	SetDlgItemText(IDC_STATIC_IMPED1, DriveImpedance[1].getstring(str, 50));
	sprintf_s(str,50,"%1.1f",TowerPower[1]);
	SetDlgItemText(IDC_STATIC_POWER1, str);
	sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[1].getim(),DriveCurrent[1].getre())*180/pi);
	SetDlgItemText(IDC_STATIC_PHASE1, str);
	if(m_PDType1=="Shunt" || m_PDType1=="None")
	{
		GetDlgItem(IDC_EDIT_PDPHASE1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER1)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_EDIT_PDPHASE1)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_PSHIFTER1)->EnableWindow(FALSE);
	}
	if(FieldRatio[1]==0)
	{
		SetDlgItemText(IDC_PDTYPE1,"");
		GetDlgItem(IDC_PDTYPE1)->EnableWindow(FALSE);
		SetDlgItemText(IDC_EDIT_PDPHASE1,"0.000");
		GetDlgItem(IDC_EDIT_PDPHASE1)->EnableWindow(FALSE);
		SetDlgItemText(IDC_EDIT_PSHIFTER1,"0.000");
		GetDlgItem(IDC_EDIT_PSHIFTER1)->EnableWindow(FALSE);
		SetDlgItemText(IDC_STATIC_TLINEPHASE1,"");
		SetDlgItemText(IDC_STATIC_Z1,"");
		SetDlgItemText(IDC_EDIT_ACU1,"0.000");
		GetDlgItem(IDC_EDIT_ACU1)->EnableWindow(FALSE);
		SetDlgItemText(IDC_STATIC_IMPED1,"");
		SetDlgItemText(IDC_STATIC_POWER1,"");
		SetDlgItemText(IDC_STATIC_PHASE1,"");
		SetDlgItemText(IDC_STATIC_TOWER1,"");
		GetDlgItem(IDC_W1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_D1)->ShowWindow(SW_HIDE);
	}

	if(towers>1)
	{
		//do tower 2
		if(m_PDType2=="Shunt")
			m_PDControl2.SetCurSel(0);
		else if(m_PDType2=="Tee")
			m_PDControl2.SetCurSel(1);
		else if(m_PDType2=="PI")
			m_PDControl2.SetCurSel(2);
		else
			m_PDControl2.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase2);
		SetDlgItemText(IDC_EDIT_PDPHASE2, str);
		sprintf_s(str,50,"%1.2f",m_PShifter2);
		SetDlgItemText(IDC_EDIT_PSHIFTER2, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[2]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE2, str);
		SetDlgItemText(IDC_STATIC_Z2, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU2);
		SetDlgItemText(IDC_EDIT_ACU2, str);
		SetDlgItemText(IDC_STATIC_IMPED2, DriveImpedance[2].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[2]);
		SetDlgItemText(IDC_STATIC_POWER2, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[2].getim(),DriveCurrent[2].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE2, str);
		if(m_PDType2=="Shunt" || m_PDType2=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE2)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER2)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE2)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER2)->EnableWindow(FALSE);
		}
		if(FieldRatio[2]==0)
		{
			SetDlgItemText(IDC_PDTYPE2,"");
			GetDlgItem(IDC_PDTYPE2)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE2,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE2)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER2,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER2)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE2,"");
			SetDlgItemText(IDC_STATIC_Z2,"");
			SetDlgItemText(IDC_EDIT_ACU2,"0.000");
			GetDlgItem(IDC_EDIT_ACU2)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED2,"");
			SetDlgItemText(IDC_STATIC_POWER2,"");
			SetDlgItemText(IDC_STATIC_PHASE2,"");
			SetDlgItemText(IDC_STATIC_TOWER2,"");
			GetDlgItem(IDC_W2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D2)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>2)
	{
		//do tower 3
		if(m_PDType3=="Shunt")
			m_PDControl3.SetCurSel(0);
		else if(m_PDType3=="Tee")
			m_PDControl3.SetCurSel(1);
		else if(m_PDType3=="PI")
			m_PDControl3.SetCurSel(2);
		else
			m_PDControl3.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase3);
		SetDlgItemText(IDC_EDIT_PDPHASE3, str);
		sprintf_s(str,50,"%1.2f",m_PShifter3);
		SetDlgItemText(IDC_EDIT_PSHIFTER3, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[3]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE3, str);
		SetDlgItemText(IDC_STATIC_Z3, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU3);
		SetDlgItemText(IDC_EDIT_ACU3, str);
		SetDlgItemText(IDC_STATIC_IMPED3, DriveImpedance[3].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[3]);
		SetDlgItemText(IDC_STATIC_POWER3, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[3].getim(),DriveCurrent[3].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE3, str);
		if(m_PDType3=="Shunt" || m_PDType3=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE3)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER3)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE3)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER3)->EnableWindow(FALSE);
		}
		if(FieldRatio[3]==0)
		{
			SetDlgItemText(IDC_PDTYPE3,"");
			GetDlgItem(IDC_PDTYPE3)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE3,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE3)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER3,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER3)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE3,"");
			SetDlgItemText(IDC_STATIC_Z3,"");
			SetDlgItemText(IDC_EDIT_ACU3,"0.000");
			GetDlgItem(IDC_EDIT_ACU3)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED3,"");
			SetDlgItemText(IDC_STATIC_POWER3,"");
			SetDlgItemText(IDC_STATIC_PHASE3,"");
			SetDlgItemText(IDC_STATIC_TOWER3,"");
			GetDlgItem(IDC_W3)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D3)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>3)
	{
		//do tower 4
		if(m_PDType4=="Shunt")
			m_PDControl4.SetCurSel(0);
		else if(m_PDType4=="Tee")
			m_PDControl4.SetCurSel(1);
		else if(m_PDType4=="PI")
			m_PDControl4.SetCurSel(2);
		else
			m_PDControl4.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase4);
		SetDlgItemText(IDC_EDIT_PDPHASE4, str);
		sprintf_s(str,50,"%1.2f",m_PShifter4);
		SetDlgItemText(IDC_EDIT_PSHIFTER4, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[4]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE4, str);
		SetDlgItemText(IDC_STATIC_Z4, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU4);
		SetDlgItemText(IDC_EDIT_ACU4, str);
		SetDlgItemText(IDC_STATIC_IMPED4, DriveImpedance[4].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[4]);
		SetDlgItemText(IDC_STATIC_POWER4, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[4].getim(),DriveCurrent[4].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE4, str);
		if(m_PDType4=="Shunt" || m_PDType4=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE4)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER4)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE4)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER4)->EnableWindow(FALSE);
		}
		if(FieldRatio[4]==0)
		{
			SetDlgItemText(IDC_PDTYPE4,"");
			GetDlgItem(IDC_PDTYPE4)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE4,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE4)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER4,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER4)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE4,"");
			SetDlgItemText(IDC_STATIC_Z4,"");
			SetDlgItemText(IDC_EDIT_ACU4,"0.000");
			GetDlgItem(IDC_EDIT_ACU4)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED4,"");
			SetDlgItemText(IDC_STATIC_POWER4,"");
			SetDlgItemText(IDC_STATIC_PHASE4,"");
			SetDlgItemText(IDC_STATIC_TOWER4,"");
			GetDlgItem(IDC_W4)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D4)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>4)
	{
		//do tower 5
		if(m_PDType5=="Shunt")
			m_PDControl5.SetCurSel(0);
		else if(m_PDType5=="Tee")
			m_PDControl5.SetCurSel(1);
		else if(m_PDType5=="PI")
			m_PDControl5.SetCurSel(2);
		else
			m_PDControl5.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase5);
		SetDlgItemText(IDC_EDIT_PDPHASE5, str);
		sprintf_s(str,50,"%1.2f",m_PShifter5);
		SetDlgItemText(IDC_EDIT_PSHIFTER5, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[5]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE5, str);
		SetDlgItemText(IDC_STATIC_Z5, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU5);
		SetDlgItemText(IDC_EDIT_ACU5, str);
		SetDlgItemText(IDC_STATIC_IMPED5, DriveImpedance[5].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[5]);
		SetDlgItemText(IDC_STATIC_POWER5, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[5].getim(),DriveCurrent[5].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE5, str);
		if(m_PDType5=="Shunt" || m_PDType5=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE5)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER5)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE5)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER5)->EnableWindow(FALSE);
		}
		if(FieldRatio[5]==0)
		{
			SetDlgItemText(IDC_PDTYPE5,"");
			GetDlgItem(IDC_PDTYPE5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE5,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER5,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE5,"");
			SetDlgItemText(IDC_STATIC_Z5,"");
			SetDlgItemText(IDC_EDIT_ACU5,"0.000");
			GetDlgItem(IDC_EDIT_ACU5)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED5,"");
			SetDlgItemText(IDC_STATIC_POWER5,"");
			SetDlgItemText(IDC_STATIC_PHASE5,"");
			SetDlgItemText(IDC_STATIC_TOWER5,"");
			GetDlgItem(IDC_W5)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D5)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>5)
	{
		//do tower 6
		if(m_PDType6=="Shunt")
			m_PDControl6.SetCurSel(0);
		else if(m_PDType6=="Tee")
			m_PDControl6.SetCurSel(1);
		else if(m_PDType6=="PI")
			m_PDControl6.SetCurSel(2);
		else
			m_PDControl6.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase6);
		SetDlgItemText(IDC_EDIT_PDPHASE6, str);
		sprintf_s(str,50,"%1.2f",m_PShifter6);
		SetDlgItemText(IDC_EDIT_PSHIFTER6, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[6]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE6, str);
		SetDlgItemText(IDC_STATIC_Z6, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU6);
		SetDlgItemText(IDC_EDIT_ACU6, str);
		SetDlgItemText(IDC_STATIC_IMPED6, DriveImpedance[6].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[6]);
		SetDlgItemText(IDC_STATIC_POWER6, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[6].getim(),DriveCurrent[6].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE6, str);
		if(m_PDType6=="Shunt" || m_PDType6=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE6)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER6)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE6)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER6)->EnableWindow(FALSE);
		}
		if(FieldRatio[6]==0)
		{
			SetDlgItemText(IDC_PDTYPE6,"");
			GetDlgItem(IDC_PDTYPE6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE6,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER6,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE6,"");
			SetDlgItemText(IDC_STATIC_Z6,"");
			SetDlgItemText(IDC_EDIT_ACU6,"0.000");
			GetDlgItem(IDC_EDIT_ACU6)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED6,"");
			SetDlgItemText(IDC_STATIC_POWER6,"");
			SetDlgItemText(IDC_STATIC_PHASE6,"");
			SetDlgItemText(IDC_STATIC_TOWER6,"");
			GetDlgItem(IDC_W6)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D6)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>6)
	{
		//do tower 7
		if(m_PDType7=="Shunt")
			m_PDControl7.SetCurSel(0);
		else if(m_PDType7=="Tee")
			m_PDControl7.SetCurSel(1);
		else if(m_PDType7=="PI")
			m_PDControl7.SetCurSel(2);
		else
			m_PDControl7.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase7);
		SetDlgItemText(IDC_EDIT_PDPHASE7, str);
		sprintf_s(str,50,"%1.2f",m_PShifter7);
		SetDlgItemText(IDC_EDIT_PSHIFTER7, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[7]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE7, str);
		SetDlgItemText(IDC_STATIC_Z7, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU7);
		SetDlgItemText(IDC_EDIT_ACU7, str);
		SetDlgItemText(IDC_STATIC_IMPED7, DriveImpedance[7].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[7]);
		SetDlgItemText(IDC_STATIC_POWER7, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[7].getim(),DriveCurrent[7].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE7, str);
		if(m_PDType7=="Shunt" || m_PDType7=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE7)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER7)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE7)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER7)->EnableWindow(FALSE);
		}
		if(FieldRatio[7]==0)
		{
			SetDlgItemText(IDC_PDTYPE7,"");
			GetDlgItem(IDC_PDTYPE7)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE7,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE7)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER7,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER7)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE7,"");
			SetDlgItemText(IDC_STATIC_Z7,"");
			SetDlgItemText(IDC_EDIT_ACU7,"0.000");
			GetDlgItem(IDC_EDIT_ACU7)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED7,"");
			SetDlgItemText(IDC_STATIC_POWER7,"");
			SetDlgItemText(IDC_STATIC_PHASE7,"");
			SetDlgItemText(IDC_STATIC_TOWER7,"");
			GetDlgItem(IDC_W7)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D7)->ShowWindow(SW_HIDE);
		}
	}
	if(towers>7)
	{
		//do tower 8
		if(m_PDType8=="Shunt")
			m_PDControl8.SetCurSel(0);
		else if(m_PDType8=="Tee")
			m_PDControl8.SetCurSel(1);
		else if(m_PDType8=="PI")
			m_PDControl8.SetCurSel(2);
		else
			m_PDControl8.SetCurSel(3);
		sprintf_s(str,50,"%1.2f",m_PDPhase8);
		SetDlgItemText(IDC_EDIT_PDPHASE8, str);
		sprintf_s(str,50,"%1.2f",m_PShifter8);
		SetDlgItemText(IDC_EDIT_PSHIFTER8, str);
		sprintf_s(str,50,"%1.2f",TlinePhase[8]);
		SetDlgItemText(IDC_STATIC_TLINEPHASE8, str);
		SetDlgItemText(IDC_STATIC_Z8, "50.000");
		sprintf_s(str,50,"%1.2f",m_ACU8);
		SetDlgItemText(IDC_EDIT_ACU8, str);
		SetDlgItemText(IDC_STATIC_IMPED8, DriveImpedance[8].getstring(str, 50));
		sprintf_s(str,50,"%1.1f",TowerPower[8]);
		SetDlgItemText(IDC_STATIC_POWER8, str);
		sprintf_s(str,50,"%1.1f",atan2(DriveCurrent[8].getim(),DriveCurrent[8].getre())*180/pi);
		SetDlgItemText(IDC_STATIC_PHASE8, str);
		if(m_PDType8=="Shunt" || m_PDType8=="None")
		{
			GetDlgItem(IDC_EDIT_PDPHASE8)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_PSHIFTER8)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_EDIT_PDPHASE8)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_PSHIFTER8)->EnableWindow(FALSE);
		}
		if(FieldRatio[8]==0)
		{
			SetDlgItemText(IDC_PDTYPE8,"");
			GetDlgItem(IDC_PDTYPE8)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PDPHASE8,"0.000");
			GetDlgItem(IDC_EDIT_PDPHASE8)->EnableWindow(FALSE);
			SetDlgItemText(IDC_EDIT_PSHIFTER8,"0.000");
			GetDlgItem(IDC_EDIT_PSHIFTER8)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_TLINEPHASE8,"");
			SetDlgItemText(IDC_STATIC_Z8,"");
			SetDlgItemText(IDC_EDIT_ACU8,"0.000");
			GetDlgItem(IDC_EDIT_ACU8)->EnableWindow(FALSE);
			SetDlgItemText(IDC_STATIC_IMPED8,"");
			SetDlgItemText(IDC_STATIC_POWER8,"");
			SetDlgItemText(IDC_STATIC_PHASE8,"");
			SetDlgItemText(IDC_STATIC_TOWER8,"");
			GetDlgItem(IDC_W8)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_D8)->ShowWindow(SW_HIDE);
		}
	}
	if(PwrDivider==1)
		SetDlgItemText(IDC_DIV_TYPES,"Shunt");
	else if(PwrDivider==2)
		SetDlgItemText(IDC_DIV_TYPES,"Shunt + Tee");
	else if(PwrDivider==3)
		SetDlgItemText(IDC_DIV_TYPES,"Shunt + PI");

	if(singletower)
	{
//		GetDlgItem(IDC_DIV_TYPES)->EnableWindow(FALSE);
//		GetDlgItem(IDC_INITIALVALUES)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE1)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE2)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE3)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE4)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE5)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE6)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE7)->EnableWindow(FALSE);
		GetDlgItem(IDC_PDTYPE8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_CPTEE)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_BUSPHASE)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PSHIFTER8)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE1)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE3)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE4)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE5)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE6)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE7)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_PDPHASE8)->EnableWindow(FALSE);
		SetDlgItemText(IDC_EDIT_CPTEE,"0.00");
		SetDlgItemText(IDC_STATIC_BUSIMPED,"");
		SetDlgItemText(IDC_EDIT_BUSPHASE,"0");
		GetDlgItem(IDOK)->SetFocus();
	}
}


void CDialogPhasing::OnKillfocusEditPshifter1() 
{
double prevshifter=m_PShifter1;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter1*100)!=int(f*100))
{
	m_PShifter1=f;
	m_ACU1+=prevshifter-m_PShifter1;
	while(m_ACU1>180) m_ACU1-=360;
	while(m_ACU1<-180) m_ACU1+=360;
	while(m_PShifter1>180) m_PShifter1-=360;
	while(m_PShifter1<-180) m_PShifter1+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter2() 
{
double prevshifter=m_PShifter2;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter2*100)!=int(f*100))
{
	m_PShifter2=f;
	m_ACU2+=prevshifter-m_PShifter2;
	while(m_ACU2>180) m_ACU2-=360;
	while(m_ACU2<-180) m_ACU2+=360;
	while(m_PShifter2>180) m_PShifter2-=360;
	while(m_PShifter2<-180) m_PShifter2+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter3() 
{
double prevshifter=m_PShifter3;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER3,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter3*100)!=int(f*100))
{
	m_PShifter3=f;
	m_ACU3+=prevshifter-m_PShifter3;
	while(m_ACU3>180) m_ACU3-=360;
	while(m_ACU3<-180) m_ACU3+=360;
	while(m_PShifter3>180) m_PShifter3-=360;
	while(m_PShifter3<-180) m_PShifter3+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter4() 
{
double prevshifter=m_PShifter4;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER4,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter4*100)!=int(f*100))
{
	m_PShifter4=f;
	m_ACU4+=prevshifter-m_PShifter4;
	while(m_ACU4>180) m_ACU4-=360;
	while(m_ACU4<-180) m_ACU4+=360;
	while(m_PShifter4>180) m_PShifter4-=360;
	while(m_PShifter4<-180) m_PShifter4+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter5() 
{
double prevshifter=m_PShifter5;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER5,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter5*100)!=int(f*100))
{
	m_PShifter5=f;
	m_ACU5+=prevshifter-m_PShifter5;
	while(m_ACU5>180) m_ACU5-=360;
	while(m_ACU5<-180) m_ACU5+=360;
	while(m_PShifter5>180) m_PShifter5-=360;
	while(m_PShifter5<-180) m_PShifter5+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter6() 
{
double prevshifter=m_PShifter6;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER6,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter6*100)!=int(f*100))
{
	m_PShifter6=f;
	m_ACU6+=prevshifter-m_PShifter6;
	while(m_ACU6>180) m_ACU6-=360;
	while(m_ACU6<-180) m_ACU6+=360;
	while(m_PShifter6>180) m_PShifter6-=360;
	while(m_PShifter6<-180) m_PShifter6+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter7() 
{
double prevshifter=m_PShifter7;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER7,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter7*100)!=int(f*100))
{
	m_PShifter7=f;
	m_ACU7+=prevshifter-m_PShifter7;
	while(m_ACU7>180) m_ACU7-=360;
	while(m_ACU7<-180) m_ACU7+=360;
	while(m_PShifter7>180) m_PShifter7-=360;
	while(m_PShifter7<-180) m_PShifter7+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditPshifter8() 
{
double prevshifter=m_PShifter8;
CString str;
float f;

	GetDlgItemText(IDC_EDIT_PSHIFTER8,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PShifter8*100)!=int(f*100))
{
	m_PShifter8=f;
	m_ACU8+=prevshifter-m_PShifter8;
	while(m_ACU8>180) m_ACU8-=360;
	while(m_ACU8<-180) m_ACU8+=360;
	while(m_PShifter8>180) m_PShifter8-=360;
	while(m_PShifter8<-180) m_PShifter8+=360;
}
	Display();	
}

void CDialogPhasing::OnKillfocusEditAcu1() 
{
double prevacu=m_ACU1;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU1*100)!=int(f*100))
{
	m_ACU1=f;
	if(m_PShifter1!=0 || m_PDType1=="Shunt")
		m_PShifter1+=prevacu-m_ACU1;
	else 
		m_PDPhase1+=prevacu-m_ACU1;
	while(m_ACU1>180) m_ACU1-=360;
	while(m_ACU1<-180) m_ACU1+=360;
	while(m_PShifter1>180) m_PShifter1-=360;
	while(m_PShifter1<-180) m_PShifter1+=360;
	while(m_PDPhase1>180) m_PDPhase1-=360;
	while(m_PDPhase1<-180) m_PDPhase1+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu2() 
{
double prevacu=m_ACU2;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU2*100)!=int(f*100))
{
	m_ACU2=f;
	if(m_PShifter2!=0 || m_PDType2=="Shunt")
		m_PShifter2+=prevacu-m_ACU2;
	else 
		m_PDPhase2+=prevacu-m_ACU2;
	while(m_ACU2>180) m_ACU2-=360;
	while(m_ACU2<-180) m_ACU2+=360;
	while(m_PShifter2>180) m_PShifter2-=360;
	while(m_PShifter2<-180) m_PShifter2+=360;
	while(m_PDPhase2>180) m_PDPhase2-=360;
	while(m_PDPhase2<-180) m_PDPhase2+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu3() 
{
double prevacu=m_ACU3;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU3,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU3*100)!=int(f*100))
{
	m_ACU3=f;
	if(m_PShifter3!=0 || m_PDType3=="Shunt")
		m_PShifter3+=prevacu-m_ACU3;
	else 
		m_PDPhase3+=prevacu-m_ACU3;
	while(m_ACU3>180) m_ACU3-=360;
	while(m_ACU3<-180) m_ACU3+=360;
	while(m_PShifter3>180) m_PShifter3-=360;
	while(m_PShifter3<-180) m_PShifter3+=360;
	while(m_PDPhase3>180) m_PDPhase3-=360;
	while(m_PDPhase3<-180) m_PDPhase3+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu4() 
{
double prevacu=m_ACU4;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU4,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU4*100)!=int(f*100))
{
	m_ACU4=f;
	if(m_PShifter4!=0 || m_PDType4=="Shunt")
		m_PShifter4+=prevacu-m_ACU4;
	else 
		m_PDPhase4+=prevacu-m_ACU4;
	while(m_ACU4>180) m_ACU4-=360;
	while(m_ACU4<-180) m_ACU4+=360;
	while(m_PShifter4>180) m_PShifter4-=360;
	while(m_PShifter4<-180) m_PShifter4+=360;
	while(m_PDPhase4>180) m_PDPhase4-=360;
	while(m_PDPhase4<-180) m_PDPhase4+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu5() 
{
double prevacu=m_ACU5;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU5,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU5*100)!=int(f*100))
{
	m_ACU5=f;
	if(m_PShifter5!=0 || m_PDType5=="Shunt")
		m_PShifter5+=prevacu-m_ACU5;
	else 
		m_PDPhase5+=prevacu-m_ACU5;
	while(m_ACU5>180) m_ACU5-=360;
	while(m_ACU5<-180) m_ACU5+=360;
	while(m_PShifter5>180) m_PShifter5-=360;
	while(m_PShifter5<-180) m_PShifter5+=360;
	while(m_PDPhase5>180) m_PDPhase5-=360;
	while(m_PDPhase5<-180) m_PDPhase5+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu6() 
{
double prevacu=m_ACU6;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU6,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU6*100)!=int(f*100))
{
	m_ACU6=f;
	if(m_PShifter6!=0 || m_PDType6=="Shunt")
		m_PShifter6+=prevacu-m_ACU6;
	else 
		m_PDPhase6+=prevacu-m_ACU6;
	while(m_ACU6>180) m_ACU6-=360;
	while(m_ACU6<-180) m_ACU6+=360;
	while(m_PShifter6>180) m_PShifter6-=360;
	while(m_PShifter6<-180) m_PShifter6+=360;
	while(m_PDPhase6>180) m_PDPhase6-=360;
	while(m_PDPhase6<-180) m_PDPhase6+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu7() 
{
double prevacu=m_ACU7;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU7,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU7*100)!=int(f*100))
{
	m_ACU7=f;
	if(m_PShifter7!=0 || m_PDType7=="Shunt")
		m_PShifter7+=prevacu-m_ACU7;
	else 
		m_PDPhase7+=prevacu-m_ACU7;
	while(m_ACU7>180) m_ACU7-=360;
	while(m_ACU7<-180) m_ACU7+=360;
	while(m_PShifter7>180) m_PShifter7-=360;
	while(m_PShifter7<-180) m_PShifter7+=360;
	while(m_PDPhase7>180) m_PDPhase7-=360;
	while(m_PDPhase7<-180) m_PDPhase7+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditAcu8() 
{
double prevacu=m_ACU8;
CString str;
float f;
	GetDlgItemText(IDC_EDIT_ACU8,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_ACU8*100)!=int(f*100))
{
	m_ACU8=f;
	if(m_PShifter8!=0 || m_PDType8=="Shunt")
		m_PShifter8+=prevacu-m_ACU8;
	else 
		m_PDPhase8+=prevacu-m_ACU8;
	while(m_ACU8>180) m_ACU8-=360;
	while(m_ACU8<-180) m_ACU8+=360;
	while(m_PShifter8>180) m_PShifter8-=360;
	while(m_PShifter8<-180) m_PShifter8+=360;
	while(m_PDPhase8>180) m_PDPhase8-=360;
	while(m_PDPhase8<-180) m_PDPhase8+=360;
}
	Display();
}

void CDialogPhasing::OnKillfocusEditBusphase() 
{
double prevbus=m_BusPhase;
CString str;
int f;
	GetDlgItemText(IDC_EDIT_BUSPHASE,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%d",&f);
	delete(lpsz);
	if(int(m_BusPhase*100)!=int(f*100))
	{
		m_BusPhase=f;
		if(FieldRatio[1]!=0)
		{
			if(TowerPower[1]>0)
				m_ACU1-=m_BusPhase-prevbus;
			else
				m_ACU1+=m_BusPhase-prevbus;
			while(m_ACU1>180) m_ACU1-=360;
			while(m_ACU1<-180) m_ACU1+=360;
		}
		if(FieldRatio[2]!=0)
		{
			if(TowerPower[2]>0)
				m_ACU2-=m_BusPhase-prevbus;
			else
				m_ACU2+=m_BusPhase-prevbus;
			while(m_ACU2>180) m_ACU2-=360;
			while(m_ACU2<-180) m_ACU2+=360;
		}
		if(FieldRatio[3]!=0)
		{
			if(TowerPower[3]>0)
				m_ACU3-=m_BusPhase-prevbus;
			else
				m_ACU3+=m_BusPhase-prevbus;
			while(m_ACU3>180) m_ACU3-=360;
			while(m_ACU3<-180) m_ACU3+=360;
		}
		if(FieldRatio[4]!=0)
		{
			if(TowerPower[4]>0)
				m_ACU4-=m_BusPhase-prevbus;
			else
				m_ACU4+=m_BusPhase-prevbus;
			while(m_ACU4>180) m_ACU4-=360;
			while(m_ACU4<-180) m_ACU4+=360;
		}
		if(FieldRatio[5]!=0)
		{
			if(TowerPower[5]>0)
				m_ACU5-=m_BusPhase-prevbus;
			else
				m_ACU5+=m_BusPhase-prevbus;
			while(m_ACU5>180) m_ACU5-=360;
			while(m_ACU5<-180) m_ACU5+=360;
		}
		if(FieldRatio[6]!=0)
		{
			if(TowerPower[6]>0)
				m_ACU6-=m_BusPhase-prevbus;
			else
				m_ACU6+=m_BusPhase-prevbus;
			while(m_ACU6>180) m_ACU6-=360;
			while(m_ACU6<-180) m_ACU6+=360;
		}
		if(FieldRatio[7]!=0)
		{
			if(TowerPower[7]>0)
				m_ACU7-=m_BusPhase-prevbus;
			else
				m_ACU7+=m_BusPhase-prevbus;
			while(m_ACU7>180) m_ACU7-=360;
			while(m_ACU7<-180) m_ACU7+=360;
		}
		if(FieldRatio[8]!=0)
		{
			if(TowerPower[8]>0)
				m_ACU8-=m_BusPhase-prevbus;
			else
				m_ACU8+=m_BusPhase-prevbus;
			while(m_ACU8>180) m_ACU8-=360;
			while(m_ACU8<-180) m_ACU8+=360;
		}
		while(m_BusPhase>=360) m_BusPhase-=360;
		while(m_BusPhase<0) m_BusPhase+=360;
	}
	Display();
}

void CDialogPhasing::OnKillfocusEditPdphase1() 
{
int l;
double prevpd=m_PDPhase1;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase1*100)!=int(f*100))
{
	m_PDPhase1=f;
if(m_PDPhase1==0 && hipower==1)
	m_PDType1="Shunt";
if(m_PDPhase1!=0 || hipower==1)
{
	if(m_PDType1=="PI")
	{
		finpdz[1]=50.;
		if(m_PDPhase1!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[1];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase1*pi/180));
			if(fabs(m_PDPhase1)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase1*pi/180));
			z1=-1/z1;
			finpdz[1]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase1=prevpd;
m_ACU1+=prevpd-m_PDPhase1;
while(m_ACU1>180) m_ACU1-=360;
while(m_ACU1<-180)m_ACU1+=360;
while(m_PDPhase1>180) m_PDPhase1-=360;
while(m_PDPhase1<-180) m_PDPhase1+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase2() 
{
int l;
double prevpd=m_PDPhase2;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase2*100)!=int(f*100))
{
	m_PDPhase2=f;
if(m_PDPhase2==0 && hipower==2)
	m_PDType2="Shunt";
if(m_PDPhase2!=0 || hipower==2)
{
	if(m_PDType2=="PI")
	{
		finpdz[2]=50.;
		if(m_PDPhase2!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[2];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase2*pi/180));
			if(fabs(m_PDPhase2)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase2*pi/180));
			z1=-1/z1;
			finpdz[2]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase2=prevpd;
m_ACU2+=prevpd-m_PDPhase2;
while(m_ACU2>180) m_ACU2-=360;
while(m_ACU2<-180)m_ACU2+=360;
while(m_PDPhase2>180) m_PDPhase2-=360;
while(m_PDPhase2<-180) m_PDPhase2+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase3() 
{
int l;
double prevpd=m_PDPhase3;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE3,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase3*100)!=int(f*100))
{
	m_PDPhase3=f;
if(m_PDPhase3==0 && hipower==3)
	m_PDType3="Shunt";
if(m_PDPhase3!=0 || hipower==3)
{
	if(m_PDType3=="PI")
	{
		finpdz[3]=50.;
		if(m_PDPhase3!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[3];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase3*pi/180));
			if(fabs(m_PDPhase3)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase3*pi/180));
			z1=-1/z1;
			finpdz[3]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase3=prevpd;
m_ACU3+=prevpd-m_PDPhase3;
while(m_ACU3>180) m_ACU3-=360;
while(m_ACU3<-180)m_ACU3+=360;
while(m_PDPhase3>180) m_PDPhase3-=360;
while(m_PDPhase3<-180) m_PDPhase3+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase4() 
{
int l;
double prevpd=m_PDPhase4;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE4,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase4*100)!=int(f*100))
{
	m_PDPhase4=f;
if(m_PDPhase4==0 && hipower==4)
	m_PDType4="Shunt";
if(m_PDPhase4!=0 || hipower==4)
{
	if(m_PDType4=="PI")
	{
		finpdz[4]=50.;
		if(m_PDPhase4!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[4];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase4*pi/180));
			if(fabs(m_PDPhase4)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase4*pi/180));
			z1=-1/z1;
			finpdz[4]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase4=prevpd;
m_ACU4+=prevpd-m_PDPhase4;
while(m_ACU4>180) m_ACU4-=360;
while(m_ACU4<-180)m_ACU4+=360;
while(m_PDPhase4>180) m_PDPhase4-=360;
while(m_PDPhase4<-180) m_PDPhase4+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase5() 
{
int l;
double prevpd=m_PDPhase5;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE5,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase5*100)!=int(f*100))
{
	m_PDPhase5=f;
if(m_PDPhase5==0 && hipower==5)
	m_PDType5="Shunt";
if(m_PDPhase5!=0 || hipower==5)
{
	if(m_PDType5=="PI")
	{
		finpdz[5]=50.;
		if(m_PDPhase5!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[5];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase5*pi/180));
			if(fabs(m_PDPhase5)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase5*pi/180));
			z1=-1/z1;
			finpdz[5]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase5=prevpd;
m_ACU5+=prevpd-m_PDPhase5;
while(m_ACU5>180) m_ACU5-=360;
while(m_ACU5<-180)m_ACU5+=360;
while(m_PDPhase5>180) m_PDPhase5-=360;
while(m_PDPhase5<-180) m_PDPhase5+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase6() 
{
int l;
double prevpd=m_PDPhase6;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE6,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase6*100)!=int(f*100))
{
	m_PDPhase6=f;
if(m_PDPhase6==0 && hipower==6)
	m_PDType6="Shunt";
if(m_PDPhase6!=0 || hipower==6)
{
	if(m_PDType6=="PI")
	{
		finpdz[6]=50.;
		if(m_PDPhase6!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[6];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase6*pi/180));
			if(fabs(m_PDPhase6)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase6*pi/180));
			z1=-1/z1;
			finpdz[6]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase6=prevpd;
m_ACU6+=prevpd-m_PDPhase6;
while(m_ACU6>180) m_ACU6-=360;
while(m_ACU6<-180)m_ACU6+=360;
while(m_PDPhase6>180) m_PDPhase6-=360;
while(m_PDPhase6<-180) m_PDPhase6+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase7() 
{
int l;
double prevpd=m_PDPhase7;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE7,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase7*100)!=int(f*100))
{
	m_PDPhase7=f;
if(m_PDPhase7==0 && hipower==7)
	m_PDType7="Shunt";
if(m_PDPhase7!=0 || hipower==7)
{
	if(m_PDType7=="PI")
	{
		finpdz[7]=50.;
		if(m_PDPhase7!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[7];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase7*pi/180));
			if(fabs(m_PDPhase7)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase7*pi/180));
			z1=-1/z1;
			finpdz[7]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase7=prevpd;
m_ACU7+=prevpd-m_PDPhase7;
while(m_ACU7>180) m_ACU7-=360;
while(m_ACU7<-180)m_ACU7+=360;
while(m_PDPhase7>180) m_PDPhase7-=360;
while(m_PDPhase7<-180) m_PDPhase7+=360;
}
Display();
}

void CDialogPhasing::OnKillfocusEditPdphase8() 
{
int l;
double prevpd=m_PDPhase8;
CString str;
float f;
Cmplx zsub,z1;
double busres;
double pi=4*atan(1.);
	GetDlgItemText(IDC_EDIT_PDPHASE8,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
if(int(m_PDPhase8*100)!=int(f*100))
{
	m_PDPhase8=f;
if(m_PDPhase8==0 && hipower==8)
	m_PDType8="Shunt";
if(m_PDPhase8!=0 || hipower==8)
{
	if(m_PDType8=="PI")
	{
		finpdz[8]=50.;
		if(m_PDPhase8!=0)
		{
			busres=TowerPower[hipower]*50/TowerPower[8];
			z1=Cmplx(0,-sqrt(1/fabs(busres)/50)/sin(m_PDPhase8*pi/180));
			if(fabs(m_PDPhase8)!=90) 
				z1=z1+Cmplx(0,1/fabs(busres)/tan(m_PDPhase8*pi/180));
			z1=-1/z1;
			finpdz[8]=busres*z1/(busres+z1);
		}
	}
	for (l=1;l<=towers;l++)
		if(FieldRatio[l]!=0)
		{
			BusImped=finpdz[l];
			break;
		}
	for(l=l+1;l<=towers;l++)
		if(FieldRatio[l]!=0)
			BusImped=BusImped*finpdz[l]/(BusImped+finpdz[l]);
}
else
	m_PDPhase8=prevpd;
m_ACU8+=prevpd-m_PDPhase8;
while(m_ACU8>180) m_ACU8-=360;
while(m_ACU8<-180)m_ACU8+=360;
while(m_PDPhase8>180) m_PDPhase8-=360;
while(m_PDPhase8<-180) m_PDPhase8+=360;
}
Display();
}

void CDialogPhasing::OnInitialvalues() 
{
CString str;
	GetDlgItemText(IDC_DIV_TYPES,str);
	if(str=="Shunt")
		PwrDivider=1;
	else if(str=="Shunt + Tee")
		PwrDivider=2;
	else if(str=="Shunt + PI")
		PwrDivider=3;
	CalcInitialValues();
	Display();
}

void CDialogPhasing::OnChangeEditCptee() 
{
CString str;
float f;
	
	GetDlgItemText(IDC_EDIT_CPTEE,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	delete(lpsz);
	if(int(m_CPTee*100)!=int(f*100))
	{
		m_CPTee=f;
	}
}

void CDialogPhasing::OnCloseupPdtype2() 
{
int i;
CString str, prevtype=m_PDType2;
double prevphase=m_PDPhase2,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE2, str);

	m_PDType2=str;
	//shunt
	if(m_PDType2=="Shunt")
	{
		if(hipower==2)
		{
			m_PDPhase2=0;
			m_ACU2+=prevphase;
			finpdz[2]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[2], m_PDPhase2,
				uhtop[2], uhbottom[2], uhmutual[2], finpdz[2]);
			m_ACU2+=prevphase-m_PDPhase2;
		}//not hipower
	}//end shunt
	else if(m_PDType2=="PI")
	{
		m_PDPhase2=prevphase+m_PShifter2;
		m_PShifter2=0;
		if(m_PDPhase2==0)
		{
			m_ACU2 /= 2;
			m_PDPhase2=m_ACU2;
		}
		finpdz[2]=TowerPower[hipower]*50/(TowerPower[2]);
		hold=sqrt(0.02/fabs(finpdz[2].getre()))/sin(m_PDPhase2*Pi/180);
		if(fabs(m_PDPhase2)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[2].getre())/tan(m_PDPhase2*Pi/180);
		finpdz[2]=finpdz[2]*Cmplx(0,1/hold)/(finpdz[2]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType2=="Tee")
	{
		m_PDPhase2=prevphase+m_PShifter2;
		m_PShifter2=0;
		if(m_PDPhase2==0)
		{
			m_ACU2 /= 2;
			m_PDPhase2=m_ACU2;
		}
		finpdz[2]=TowerPower[hipower]*50/TowerPower[2];
	}//end tee
	else if(m_PDType2=="None")
	{
		m_PDPhase2=0;
		m_ACU2 = m_ACU2+prevphase;
		finpdz[2]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype1() 
{
int i;
CString str, prevtype=m_PDType1;
double prevphase=m_PDPhase1,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE1, str);

	m_PDType1=str;
	//shunt
	if(m_PDType1=="Shunt")
	{
		if(hipower==1)
		{
			m_PDPhase1=0;
			m_ACU1+=prevphase;
			finpdz[1]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[1], m_PDPhase1,
				uhtop[1], uhbottom[1], uhmutual[1], finpdz[1]);
			m_ACU1+=prevphase-m_PDPhase1;
		}//not hipower
	}//end shunt
	else if(m_PDType1=="PI")
	{
		m_PDPhase1=prevphase+m_PShifter1;
		m_PShifter1=0;
		if(m_PDPhase1==0)
		{
			m_ACU1 /= 2;
			m_PDPhase1=m_ACU1;
		}
		finpdz[1]=TowerPower[hipower]*50/(TowerPower[1]);
		hold=sqrt(0.02/fabs(finpdz[1].getre()))/sin(m_PDPhase1*Pi/180);
		if(fabs(m_PDPhase1)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[1].getre())/tan(m_PDPhase1*Pi/180);
		finpdz[1]=finpdz[1]*Cmplx(0,1/hold)/(finpdz[1]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType1=="Tee")
	{
		m_PDPhase1=prevphase+m_PShifter1;
		m_PShifter1=0;
		if(m_PDPhase1==0)
		{
			m_ACU1 /= 2;
			m_PDPhase1=m_ACU1;
		}
		finpdz[1]=TowerPower[hipower]*50/TowerPower[1];
	}//end tee
	else if(m_PDType1=="None")
	{
		m_PDPhase1=0;
		m_ACU1 = m_ACU1+prevphase;
		finpdz[1]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype3() 
{
int i;
CString str, prevtype=m_PDType3;
double prevphase=m_PDPhase3,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE3, str);

	m_PDType3=str;
	//shunt
	if(m_PDType3=="Shunt")
	{
		if(hipower==3)
		{
			m_PDPhase3=0;
			m_ACU3+=prevphase;
			finpdz[3]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[3], m_PDPhase3,
				uhtop[3], uhbottom[3], uhmutual[3], finpdz[3]);
			m_ACU3+=prevphase-m_PDPhase3;
		}//not hipower
	}//end shunt
	else if(m_PDType3=="PI")
	{
		m_PDPhase3=prevphase+m_PShifter3;
		m_PShifter3=0;
		if(m_PDPhase3==0)
		{
			m_ACU3 /= 2;
			m_PDPhase3=m_ACU3;
		}
		finpdz[3]=TowerPower[hipower]*50/(TowerPower[3]);
		hold=sqrt(0.02/fabs(finpdz[3].getre()))/sin(m_PDPhase3*Pi/180);
		if(fabs(m_PDPhase3)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[3].getre())/tan(m_PDPhase3*Pi/180);
		finpdz[3]=finpdz[3]*Cmplx(0,1/hold)/(finpdz[3]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType3=="Tee")
	{
		m_PDPhase3=prevphase+m_PShifter3;
		m_PShifter3=0;
		if(m_PDPhase3==0)
		{
			m_ACU3 /= 2;
			m_PDPhase3=m_ACU3;
		}
		finpdz[3]=TowerPower[hipower]*50/TowerPower[3];
	}//end tee
	else if(m_PDType3=="None")
	{
		m_PDPhase3=0;
		m_ACU3 = m_ACU3+prevphase;
		finpdz[3]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype4() 
{
int i;
CString str, prevtype=m_PDType4;
double prevphase=m_PDPhase4,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE4, str);
		
	m_PDType4=str;
	//shunt
	if(m_PDType4=="Shunt")
	{
		if(hipower==4)
		{
			m_PDPhase4=0;
			m_ACU4+=prevphase;
			finpdz[4]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[4], m_PDPhase4,
				uhtop[4], uhbottom[4], uhmutual[4], finpdz[4]);
			m_ACU4+=prevphase-m_PDPhase4;
		}//not hipower
	}//end shunt
	else if(m_PDType4=="PI")
	{
		m_PDPhase4=prevphase+m_PShifter4;
		m_PShifter4=0;
		if(m_PDPhase4==0)
		{
			m_ACU4 /= 2;
			m_PDPhase4=m_ACU4;
		}
		finpdz[4]=TowerPower[hipower]*50/(TowerPower[4]);
		hold=sqrt(0.02/fabs(finpdz[4].getre()))/sin(m_PDPhase4*Pi/180);
		if(fabs(m_PDPhase4)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[4].getre())/tan(m_PDPhase4*Pi/180);
		finpdz[4]=finpdz[4]*Cmplx(0,1/hold)/(finpdz[4]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType4=="Tee")
	{
		m_PDPhase4=prevphase+m_PShifter4;
		m_PShifter4=0;
		if(m_PDPhase4==0)
		{
			m_ACU4 /= 2;
			m_PDPhase4=m_ACU4;
		}
		finpdz[4]=TowerPower[hipower]*50/TowerPower[4];
	}//end tee
	else if(m_PDType4=="None")
	{
		m_PDPhase4=0;
		m_ACU4 = m_ACU4+prevphase;
		finpdz[4]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype5() 
{
int i;
CString str, prevtype=m_PDType5;
double prevphase=m_PDPhase5,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE5, str);

	m_PDType5=str;
	//shunt
	if(m_PDType5=="Shunt")
	{
		if(hipower==5)
		{
			m_PDPhase5=0;
			m_ACU5+=prevphase;
			finpdz[5]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[5], m_PDPhase5,
				uhtop[5], uhbottom[5], uhmutual[5], finpdz[5]);
			m_ACU5+=prevphase-m_PDPhase5;
		}//not hipower
	}//end shunt
	else if(m_PDType5=="PI")
	{
		m_PDPhase5=prevphase+m_PShifter5;
		m_PShifter5=0;
		if(m_PDPhase5==0)
		{
			m_ACU5 /= 2;
			m_PDPhase5=m_ACU5;
		}
		finpdz[5]=TowerPower[hipower]*50/(TowerPower[5]);
		hold=sqrt(0.02/fabs(finpdz[5].getre()))/sin(m_PDPhase5*Pi/180);
		if(fabs(m_PDPhase5)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[5].getre())/tan(m_PDPhase5*Pi/180);
		finpdz[5]=finpdz[5]*Cmplx(0,1/hold)/(finpdz[5]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType5=="Tee")
	{
		m_PDPhase5=prevphase+m_PShifter5;
		m_PShifter5=0;
		if(m_PDPhase5==0)
		{
			m_ACU5 /= 2;
			m_PDPhase5=m_ACU5;
		}
		finpdz[5]=TowerPower[hipower]*50/TowerPower[5];
	}//end tee
	else if(m_PDType5=="None")
	{
		m_PDPhase5=0;
		m_ACU5 = m_ACU5+prevphase;
		finpdz[5]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype6() 
{
int i;
CString str, prevtype=m_PDType6;
double prevphase=m_PDPhase6,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE6, str);

	m_PDType6=str;
	//shunt
	if(m_PDType6=="Shunt")
	{
		if(hipower==6)
		{
			m_PDPhase6=0;
			m_ACU6+=prevphase;
			finpdz[6]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[6], m_PDPhase6,
				uhtop[6], uhbottom[6], uhmutual[6], finpdz[6]);
			m_ACU6+=prevphase-m_PDPhase6;
		}//not hipower
	}//end shunt
	else if(m_PDType6=="PI")
	{
		m_PDPhase6=prevphase+m_PShifter6;
		m_PShifter6=0;
		if(m_PDPhase6==0)
		{
			m_ACU6 /= 2;
			m_PDPhase6=m_ACU6;
		}
		finpdz[6]=TowerPower[hipower]*50/(TowerPower[6]);
		hold=sqrt(0.02/fabs(finpdz[6].getre()))/sin(m_PDPhase6*Pi/180);
		if(fabs(m_PDPhase6)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[6].getre())/tan(m_PDPhase6*Pi/180);
		finpdz[6]=finpdz[6]*Cmplx(0,1/hold)/(finpdz[6]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType6=="Tee")
	{
		m_PDPhase6=prevphase+m_PShifter6;
		m_PShifter6=0;
		if(m_PDPhase6==0)
		{
			m_ACU6 /= 2;
			m_PDPhase6=m_ACU6;
		}
		finpdz[6]=TowerPower[hipower]*50/TowerPower[6];
	}//end tee
	else if(m_PDType6=="None")
	{
		m_PDPhase6=0;
		m_ACU6 = m_ACU6+prevphase;
		finpdz[6]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype7() 
{
int i;
CString str, prevtype=m_PDType7;
double prevphase=m_PDPhase7,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE7, str);

	m_PDType7=str;
	//shunt
	if(m_PDType7=="Shunt")
	{
		if(hipower==7)
		{
			m_PDPhase7=0;
			m_ACU7+=prevphase;
			finpdz[7]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[7], m_PDPhase7,
				uhtop[7], uhbottom[7], uhmutual[7], finpdz[7]);
			m_ACU7+=prevphase-m_PDPhase7;
		}//not hipower
	}//end shunt
	else if(m_PDType7=="PI")
	{
		m_PDPhase7=prevphase+m_PShifter7;
		m_PShifter7=0;
		if(m_PDPhase7==0)
		{
			m_ACU7 /= 2;
			m_PDPhase7=m_ACU7;
		}
		finpdz[7]=TowerPower[hipower]*50/(TowerPower[7]);
		hold=sqrt(0.02/fabs(finpdz[7].getre()))/sin(m_PDPhase7*Pi/180);
		if(fabs(m_PDPhase7)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[7].getre())/tan(m_PDPhase7*Pi/180);
		finpdz[7]=finpdz[7]*Cmplx(0,1/hold)/(finpdz[7]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType7=="Tee")
	{
		m_PDPhase7=prevphase+m_PShifter7;
		m_PShifter7=0;
		if(m_PDPhase7==0)
		{
			m_ACU7 /= 2;
			m_PDPhase7=m_ACU7;
		}
		finpdz[7]=TowerPower[hipower]*50/TowerPower[7];
	}//end tee
	else if(m_PDType7=="None")
	{
		m_PDPhase7=0;
		m_ACU7 = m_ACU7+prevphase;
		finpdz[7]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupPdtype8() 
{
int i;
CString str, prevtype=m_PDType8;
double prevphase=m_PDPhase8,hold,Pi=4*atan(1.0);
	GetDlgItemText(IDC_PDTYPE8, str);

	m_PDType8=str;
	//shunt
	if(m_PDType8=="Shunt")
	{
		if(hipower==8)
		{
			m_PDPhase8=0;
			m_ACU8+=prevphase;
			finpdz[8]=50.*Cmplx(0,2*4*atan(1.0)*Frequency*uh)/(50.+Cmplx(0,2*4*atan(1.0)*Frequency*uh));	
		}//end hipower
		else//not hipower
		{
			PwrDiv(Frequency, 50, uh, TowerPower[hipower], TowerPower[8], m_PDPhase8,
				uhtop[8], uhbottom[8], uhmutual[8], finpdz[8]);
			m_ACU8+=prevphase-m_PDPhase8;
		}//not hipower
	}//end shunt
	else if(m_PDType8=="PI")
	{
		m_PDPhase8=prevphase+m_PShifter8;
		m_PShifter8=0;
		if(m_PDPhase8==0)
		{
			m_ACU8 /= 2;
			m_PDPhase8=m_ACU8;
		}
		finpdz[8]=TowerPower[hipower]*50/(TowerPower[8]);
		hold=sqrt(0.02/fabs(finpdz[8].getre()))/sin(m_PDPhase8*Pi/180);
		if(fabs(m_PDPhase8)==90)
			hold=-hold;
		else
			hold=-hold+1/fabs(finpdz[8].getre())/tan(m_PDPhase8*Pi/180);
		finpdz[8]=finpdz[8]*Cmplx(0,1/hold)/(finpdz[8]+Cmplx(0,1/hold));
	}//end pi network calculations
	else if(m_PDType8=="Tee")
	{
		m_PDPhase8=prevphase+m_PShifter8;
		m_PShifter8=0;
		if(m_PDPhase8==0)
		{
			m_ACU8 /= 2;
			m_PDPhase8=m_ACU8;
		}
		finpdz[8]=TowerPower[hipower]*50/TowerPower[8];
	}//end tee
	else if(m_PDType8=="None")
	{
		m_PDPhase8=0;
		m_ACU8 = m_ACU8+prevphase;
		finpdz[8]=50;
	}
	for (i=1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=finpdz[i];
			break;
		}
	}
	for(i=i+1;i<=towers;i++)
	{
		if(FieldRatio[i]!=0)
		{
			BusImped=BusImped*finpdz[i]/(BusImped+finpdz[i]);
		}
	}
	Display();
}

void CDialogPhasing::OnCloseupUh() 
{
	if(CoilDBase==1)//lba
	{
		switch(m_uh.GetCurSel())
		{
		case 0:
			uh=20;
		break;
		case 1:
			uh=35;
		break;
		case 2:
			uh=50;
		break;
		}
	}
	else if(CoilDBase==2 && HARRIS)
	{
		switch(m_uh.GetCurSel())
		{
		case 0:
			uh=17;
		break;
		case 1:
			uh=26;
		break;
		case 2:
			uh=42;
		break;
		}
	}
	else if(CoilDBase==2)//kintronics
	{
		switch(m_uh.GetCurSel())
		{
		case 0:
			uh=20;
		break;
		case 1:
			uh=25;
		break;
		case 2:
			uh=35;
		break;
		case 3:
			uh=40;
		break;
		case 4:
			uh=50;
		break;
		}
	}
	else//phasetek
	{
		switch(m_uh.GetCurSel())
		{
		case 0:
			uh=22;
		break;
		case 1:
			uh=28;
		break;
		case 2:
			uh=35;
		break;
		case 3:
			uh=40;
		break;
		case 4:
			uh=50;
		break;
		}
	}
	if(FieldRatio[1]!=0)
		OnCloseupPdtype1();
	if(FieldRatio[2]!=0 && towers>=2)
		OnCloseupPdtype2();
	if(FieldRatio[3]!=0 && towers>=3)
		OnCloseupPdtype3();
	if(FieldRatio[4]!=0 && towers>=4)
		OnCloseupPdtype4();
	if(FieldRatio[5]!=0 && towers>=5)
		OnCloseupPdtype5();
	if(FieldRatio[6]!=0 && towers>=6)
		OnCloseupPdtype6();
	if(FieldRatio[7]!=0 && towers>=7)
		OnCloseupPdtype7();
	if(FieldRatio[8]!=0 && towers==8)
		OnCloseupPdtype8();
}

void CDialogPhasing::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas3y9a.htm", HH_DISPLAY_TOPIC, 0);
}
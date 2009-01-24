// Pages.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Pages.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

IMPLEMENT_DYNCREATE(CPropAccessories, CPropertyPage)
IMPLEMENT_DYNCREATE(CPropDesign, CPropertyPage)
IMPLEMENT_DYNCREATE(CPropPwrDivTypes, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// CPropAccessories property page

CPropAccessories::CPropAccessories() : CPropertyPage(CPropAccessories::IDD)
{
	//{{AFX_DATA_INIT(CPropAccessories)
	m_CheckCommonPoint = FALSE;
	m_CheckCommonPointBridge = FALSE;
	m_CheckCommonPointTee = FALSE;
	m_CheckMainAux = FALSE;
	m_CheckPShifter = FALSE;
	m_CheckTline = FALSE;
	m_CoilDatabase = _T("");
	//}}AFX_DATA_INIT
}

CPropAccessories::~CPropAccessories()
{
}

void CPropAccessories::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropAccessories)
	DDX_Control(pDX, IDC_COIL_DATABASE, m_ComboCoilDBase);
	DDX_Check(pDX, IDC_CHECK_CP, m_CheckCommonPoint);
	DDX_Check(pDX, IDC_CHECK_CPB, m_CheckCommonPointBridge);
	DDX_Check(pDX, IDC_CHECK_CPTEE, m_CheckCommonPointTee);
	DDX_Check(pDX, IDC_CHECK_MAINAUX, m_CheckMainAux);
	DDX_Check(pDX, IDC_CHECK_PSHIFTER, m_CheckPShifter);
	DDX_Check(pDX, IDC_CHECK_TLINE, m_CheckTline);
	DDX_CBString(pDX, IDC_COIL_DATABASE, m_CoilDatabase);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropAccessories, CPropertyPage)
	//{{AFX_MSG_MAP(CPropAccessories)
	ON_BN_CLICKED(IDC_RADIO_DELTA, OnRadioDelta)
	ON_BN_CLICKED(IDC_RADIO_NOCHOKE, OnRadioNochoke)
	ON_BN_CLICKED(IDC_RADIO_NOMETERING, OnRadioNometering)
	ON_BN_CLICKED(IDC_RADIO_SDC, OnRadioSdc)
	ON_BN_CLICKED(IDC_RADIO_THERMOCOUPLE, OnRadioThermocouple)
	ON_BN_CLICKED(IDC_RADIO_TLC, OnRadioTlc)
	ON_BN_CLICKED(IDC_RADIO_TCT, OnRadioTCT)
	ON_BN_CLICKED(IDC_RADIO_LOOPS, OnRadioLoops)
	ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPropDesign property page

CPropDesign::CPropDesign() : CPropertyPage(CPropDesign::IDD)
{
	//{{AFX_DATA_INIT(CPropDesign)
	m_Modulation = 0;
	m_Safety = 0;
	m_Variation = 0;
	m_SFactor1 = 0.0;
	m_SFactor2 = 0.0;
	//}}AFX_DATA_INIT
	check=FALSE;
}

CPropDesign::~CPropDesign()
{
}

void CPropDesign::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropDesign)
	DDX_Control(pDX, IDC_SPIN_VARIATION, m_SpinVariation);
	DDX_Control(pDX, IDC_SPIN_SAFETY, m_SpinSafety);
	DDX_Control(pDX, IDC_SPIN_MODULATION, m_SpinModulation);
	DDX_Text(pDX, IDC_EDIT_MODULATION, m_Modulation);
	DDV_MinMaxInt(pDX, m_Modulation, 0, 200);
	DDX_Text(pDX, IDC_EDIT_SAFETY, m_Safety);
	DDV_MinMaxInt(pDX, m_Safety, 0, 100);
	DDX_Text(pDX, IDC_EDIT_VARIATION, m_Variation);
	DDV_MinMaxInt(pDX, m_Variation, 0, 99);
	DDX_Text(pDX, IDC_EDIT_SFACTOR1, m_SFactor1);
	DDX_Text(pDX, IDC_EDIT_SFACTOR2, m_SFactor2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropDesign, CPropertyPage)
	//{{AFX_MSG_MAP(CPropDesign)
	ON_EN_CHANGE(IDC_EDIT_MODULATION, OnChangeEditVoltage)
	ON_EN_CHANGE(IDC_EDIT_VARIATION, OnChangeEditVariation)
	ON_EN_CHANGE(IDC_EDIT_SAFETY, OnChangeEditVoltage)
	ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPropPwrDivTypes property page

CPropPwrDivTypes::CPropPwrDivTypes() : CPropertyPage(CPropPwrDivTypes::IDD)
{
	//{{AFX_DATA_INIT(CPropPwrDivTypes)
	m_DivTypes = _T("");
	//}}AFX_DATA_INIT
}

CPropPwrDivTypes::~CPropPwrDivTypes()
{
}

void CPropPwrDivTypes::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropPwrDivTypes)
	DDX_Control(pDX, IDC_DIV_TYPES, m_ComboDivTypes);
	DDX_CBString(pDX, IDC_DIV_TYPES, m_DivTypes);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropPwrDivTypes, CPropertyPage)
	//{{AFX_MSG_MAP(CPropPwrDivTypes)
	ON_BN_CLICKED(IDC_DEFAULTS, OnDefaults)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



void CPropDesign::OnChangeEditVoltage() 
{
double s2,m,dc,safety;
char str[10];
	
	if (check)
		UpdateData();
	else
	{
		m_Modulation=GetDlgItemInt(IDC_EDIT_MODULATION);
		m_Safety=GetDlgItemInt(IDC_EDIT_SAFETY);
	}
	if(m_Modulation>=0&&m_Modulation<=200&&m_Safety>=0&&m_Safety<=100)
	{
		m=1.+m_Modulation/100.;
		dc=1./.6;
		safety=1.+m_Safety/100.;
		s2=sqrt(2.)*m*dc*safety;
		sprintf_s(str,"%1.3f",m);
		SetDlgItemText(IDC_STATIC_MODULATION, str);
		sprintf_s(str,"%1.3f",safety);
		SetDlgItemText(IDC_STATIC_SAFETY, str);
		sprintf_s(str,"%1.3f",s2);
		SetDlgItemText(IDC_EDIT_SFACTOR2,str);
	}
}

void CPropDesign::OnChangeEditVariation() 
{
//Calculate & display sfactor1
double s1,v;
char str[10];

	if (check)
		UpdateData();	
	else
		m_Variation=GetDlgItemInt(IDC_EDIT_VARIATION);
	if(m_Variation <= 99 && m_Variation >= 0)
	{
		v=sqrt(1./(1-m_Variation/100.));
		s1 = sqrt(1.5)*v;
		sprintf_s(str, "%1.3f",v);
		SetDlgItemText(IDC_STATIC_VARIATION, str);
		sprintf_s(str, "%1.3f",s1);
		SetDlgItemText(IDC_EDIT_SFACTOR1, str);
	}
}

BOOL CPropDesign::OnInitDialog() 
{
CPropertyPage::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

double s1,v,s2,m,safety,dc;
char str[10];
	
	m_SpinVariation.SetRange(0,99);
	m_SpinModulation.SetRange(0,200);
	m_SpinSafety.SetRange(0,99);
	
	//set initial values in static text locations
	UpdateData();
	m_Variation=var;
	m_Modulation=mod;
	m_Safety=saf;
	v=sqrt(1./(1-m_Variation/100.));
	s1 = sqrt(1.5)*v;
	sprintf_s(str, "%1.3f",v);
	SetDlgItemText(IDC_STATIC_VARIATION, str);
	sprintf_s(str, "%1.3f",s1);
	SetDlgItemText(IDC_EDIT_SFACTOR1, str);
	
	m=1.+m_Modulation/100.;
	dc=1./.6;
	safety=1.+m_Safety/100.;
	dc=1./.6;
	s2=sqrt(2.)*m*dc*safety;
	sprintf_s(str,"%1.3f",m);
	SetDlgItemText(IDC_STATIC_MODULATION, str);
	sprintf_s(str,"%1.3f",safety);
	SetDlgItemText(IDC_STATIC_SAFETY, str);
	sprintf_s(str,"%1.3f",s2);
	SetDlgItemText(IDC_EDIT_SFACTOR2,str);
	

	SetDlgItemInt(IDC_EDIT_VARIATION, var);
	SetDlgItemInt(IDC_EDIT_MODULATION, mod);
	SetDlgItemInt(IDC_EDIT_SAFETY, saf);
	m_Variation=var;
	m_Modulation=mod;
	m_Safety=saf;
	/*m_SpinVariation.SetPos(m_Variation);
	m_SpinModulation.SetPos(m_Modulation);
	m_SpinSafety.SetPos(m_Safety);*/
	check=TRUE;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPropAccessories::OnRadioDelta(){ Metering=1; }
void CPropAccessories::OnRadioNochoke(){ Choke=3; }
void CPropAccessories::OnRadioNometering(){ Metering=3; }
void CPropAccessories::OnRadioSdc(){ Choke=1; }
void CPropAccessories::OnRadioThermocouple(){ Metering=2; }
void CPropAccessories::OnRadioTlc(){ Choke=2; }
void CPropAccessories::OnRadioTCT() { Sampling = 1; }
void CPropAccessories::OnRadioLoops() { Sampling = 2; }

BOOL CPropAccessories::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	//add strings here instead of from rc file
	m_ComboCoilDBase.AddString("1 :  LBA");
	m_ComboCoilDBase.AddString(HARRIS?"2 :  Harris":"2 :  Kintronics");
	m_ComboCoilDBase.AddString("3 :  Phasetek");

	if (m_CoilDatabase=="1 :  LBA")
		m_ComboCoilDBase.SetCurSel(0);
	else if(m_CoilDatabase=="2 :  Kintronics" || m_CoilDatabase=="2 :  Harris")
		m_ComboCoilDBase.SetCurSel(1);
	else
		m_ComboCoilDBase.SetCurSel(2);

	if(Metering==3)
		CheckDlgButton(IDC_RADIO_NOMETERING,1);
	else
		if(Metering==2)
			CheckDlgButton(IDC_RADIO_THERMOCOUPLE,1);
		else
			CheckDlgButton(IDC_RADIO_DELTA,1);
	if(Choke==3)
		CheckDlgButton(IDC_RADIO_NOCHOKE,1);
	else
		if(Choke==2)
			CheckDlgButton(IDC_RADIO_TLC,1);
		else
			CheckDlgButton(IDC_RADIO_SDC,1);
	if(Sampling==1)
		CheckDlgButton(IDC_RADIO_TCT,1);
	else
		CheckDlgButton(IDC_RADIO_LOOPS,1);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPropDesign::OnDefaults() 
{
double s1,v,s2,m,safety,dc;
char str[10];

	m_Variation=50;
	m_Modulation=125;
	m_Safety=40;
	var=m_Variation;
	mod=m_Modulation;
	saf=m_Safety;

	v=sqrt(1./(1-m_Variation/100.));
	s1 = sqrt(1.5)*v;
	sprintf_s(str, "%1.3f",v);
	SetDlgItemText(IDC_STATIC_VARIATION, str);
	sprintf_s(str, "%1.3f",s1);
	SetDlgItemText(IDC_EDIT_SFACTOR1, str);
	
	m=1.+m_Modulation/100.;
	dc=1./.6;
	safety=1.+m_Safety/100.;
	dc=1./.6;
	s2=sqrt(2.)*m*dc*safety;
	sprintf_s(str,"%1.3f",m);
	SetDlgItemText(IDC_STATIC_MODULATION, str);
	sprintf_s(str,"%1.3f",safety);
	SetDlgItemText(IDC_STATIC_SAFETY, str);
	sprintf_s(str,"%1.3f",s2);
	SetDlgItemText(IDC_EDIT_SFACTOR2,str);
	
	SetDlgItemInt(IDC_EDIT_VARIATION, var);
	SetDlgItemInt(IDC_EDIT_MODULATION, mod);
	SetDlgItemInt(IDC_EDIT_SAFETY, saf);
	m_Variation=var;
	m_Modulation=mod;
	m_Safety=saf;

	check=TRUE;
}

void CPropAccessories::OnDefaults() 
{
	Metering=1;
	Choke=1;
	Sampling = 1;
	m_CheckCommonPoint=TRUE;
	m_CheckCommonPointBridge=FALSE;
	m_CheckCommonPointTee=FALSE;
	m_CheckMainAux=FALSE;
	m_CheckPShifter=FALSE;
	m_CheckTline=TRUE;
	m_ComboCoilDBase.SetCurSel(1);
	
	CheckDlgButton(IDC_CHECK_CP, m_CheckCommonPoint);
	CheckDlgButton(IDC_CHECK_CPB, m_CheckCommonPointBridge);
	CheckDlgButton(IDC_CHECK_CPTEE, m_CheckCommonPointTee);
	CheckDlgButton(IDC_CHECK_MAINAUX, m_CheckMainAux);
	CheckDlgButton(IDC_CHECK_PSHIFTER, m_CheckPShifter);
	CheckDlgButton(IDC_CHECK_TLINE, m_CheckTline);
	CheckDlgButton(IDC_RADIO_NOMETERING,0);
	CheckDlgButton(IDC_RADIO_THERMOCOUPLE,0);
	CheckDlgButton(IDC_RADIO_DELTA,0);
	CheckDlgButton(IDC_RADIO_NOCHOKE,0);
	CheckDlgButton(IDC_RADIO_TLC,0);
	CheckDlgButton(IDC_RADIO_SDC,0);
	CheckDlgButton(IDC_RADIO_TCT,0);
	CheckDlgButton(IDC_RADIO_LOOPS,0);

	if(Metering==3)
		CheckDlgButton(IDC_RADIO_NOMETERING,1);
	else
		if(Metering==2)
			CheckDlgButton(IDC_RADIO_THERMOCOUPLE,1);
		else
			CheckDlgButton(IDC_RADIO_DELTA,1);
	if(Choke==3)
		CheckDlgButton(IDC_RADIO_NOCHOKE,1);
	else
		if(Choke==2)
			CheckDlgButton(IDC_RADIO_TLC,1);
		else
			CheckDlgButton(IDC_RADIO_SDC,1);
	if(Sampling==2)
		CheckDlgButton(IDC_RADIO_LOOPS,1);
	else
		CheckDlgButton(IDC_RADIO_TCT,1);
}

void CPropPwrDivTypes::OnDefaults() 
{
	m_DivTypes="1 :  Shunt";
	m_ComboDivTypes.SetCurSel(0);
}

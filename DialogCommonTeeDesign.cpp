// DialogCommonTeeDesign.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
//#include "cmplx.h"
#include "DialogCommonTeeDesign.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CDialogCommonTeeDesign dialog


CDialogCommonTeeDesign::CDialogCommonTeeDesign(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogCommonTeeDesign::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogCommonTeeDesign)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDialogCommonTeeDesign::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogCommonTeeDesign)
	DDX_Control(pDX, IDC_SHUNT_CAP2, m_ACUCap5);
	DDX_Control(pDX, IDC_SHUNT_CAP1, m_ACUCap2);
	DDX_Control(pDX, IDC_OUT_CAP2, m_ACUCap6);
	DDX_Control(pDX, IDC_OUT_CAP1, m_ACUCap3);
	DDX_Control(pDX, IDC_IN_CAP2, m_ACUCap4);
	DDX_Control(pDX, IDC_IN_CAP1, m_ACUCap1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogCommonTeeDesign, CDialog)
	//{{AFX_MSG_MAP(CDialogCommonTeeDesign)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_DEFAULTS, CalcInitialValues)
	ON_CBN_CLOSEUP(IDC_IN_CAP1, OnCap1)
	ON_CBN_CLOSEUP(IDC_IN_CAP2, OnCap4)
	ON_CBN_CLOSEUP(IDC_OUT_CAP1, OnCap3)
	ON_CBN_CLOSEUP(IDC_OUT_CAP2, OnCap6)
	ON_CBN_CLOSEUP(IDC_SHUNT_CAP1, OnCap2)
	ON_CBN_CLOSEUP(IDC_SHUNT_CAP2, OnCap5)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogCommonTeeDesign message handlers

/*void CDialogCommonTeeDesign::Cap(CPaintDC & dc)
{ // width == 25
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x, y);
	dc.LineTo(x+10,y);
	dc.MoveTo(x+10,y-10);
	dc.LineTo(x+10,y+10);
	dc.MoveTo(x+15,y);
	dc.LineTo(x+25,y);
	dc.Arc(x+15,y-30,x+75,y+30,x+17,y-10,x+17,y+10);
}*/

void CDialogCommonTeeDesign::Ind(CPaintDC & dc)
{ //width == 60
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x, y);
	dc.LineTo(x+10,y);
	dc.Arc(x+10,y-5,x+20,y+5,x+20,y,x+10,y+1);
	dc.Arc(x+20,y-5,x+30,y+5,x+30,y,x+20,y+1);
	dc.Arc(x+30,y-5,x+40,y+5,x+40,y,x+30,y+1);
	dc.Arc(x+40,y-5,x+50,y+5,x+50,y,x+40,y+1);
	dc.MoveTo(x+50,y);
	dc.LineTo(x+60,y);
}

void CDialogCommonTeeDesign::Ground(CPaintDC & dc)
{ // height == 20
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x,y+10);
	dc.MoveTo(x-10,y+10);
	dc.LineTo(x+10,y+10);
	dc.MoveTo(x-5,y+15);
	dc.LineTo(x+5,y+15);
	dc.MoveTo(x-2,y+20);
	dc.LineTo(x+2,y+20);
	dc.MoveTo(x,y);
}

void CDialogCommonTeeDesign::VertCap(CPaintDC & dc)
{ //height == 25 pixels
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x,y-10);
	dc.MoveTo(x-10,y-15);
	dc.LineTo(x+10,y-15);
	dc.MoveTo(x,y-15);
	dc.LineTo(x,y-25);
	dc.Arc(x-30,y-10,x+30,y+50,x+10,y-8,x-10,y-8);
}

void CDialogCommonTeeDesign::VertInd(CPaintDC & dc)
{
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x,y-11);
	dc.Arc(x-5,y-20,x+5,y-10,x,y-10,x,y-20);
	dc.Arc(x-5,y-30,x+5,y-20,x,y-20,x,y-30);
	dc.Arc(x-5,y-40,x+5,y-30,x,y-30,x,y-40);
	dc.Arc(x-5,y-50,x+5,y-40,x,y-40,x,y-50);
	dc.MoveTo(x,y-50);
	dc.LineTo(x,y-60);
}

void CDialogCommonTeeDesign::OnPaint() 
{
CPen pen, *pOldPen;
	CPaintDC dc(this); // device context for painting
	
	dc.SetBkColor(RGB(0,0,0));
	dc.SetBkMode(TRANSPARENT);
//do shunt leg
	dc.MoveTo(430,270);
	Ground(dc);
	VertInd(dc);
	dc.MoveTo(440,240);
	LeftArrow(dc);
	dc.MoveTo(420,240);
	RightArrow(dc);
	dc.MoveTo(440,240);
	dc.LineTo(460,240);
	dc.LineTo(460,210);
	VertCap(dc);
	dc.MoveTo(420,240);
	dc.LineTo(400,240);
	dc.LineTo(400,210);
	VertCap(dc);
	dc.MoveTo(460,185);
	dc.LineTo(460,125);
	Node(dc);
	dc.MoveTo(400,185);
	dc.LineTo(400,155);
	Node(dc);
//do in leg
	dc.MoveTo(120,240);
	Ind(dc);
	dc.MoveTo(135,230);
	DownArrow(dc);
	dc.LineTo(135,210);
	VertCap(dc);
	dc.MoveTo(135,185);
	dc.LineTo(135,125);
	dc.LineTo(295,125);
	Node(dc);
	dc.MoveTo(165,230);
	DownArrow(dc);
	dc.LineTo(165,210);
	VertCap(dc);
	dc.MoveTo(165,185);
	dc.LineTo(165,155);
	dc.LineTo(295,155);
	Node(dc);
//do out leg
	dc.MoveTo(680,240);
	Ind(dc);
	dc.MoveTo(695,230);
	DownArrow(dc);
	dc.LineTo(695,210);
	VertCap(dc);
	dc.MoveTo(695,185);
	dc.LineTo(695,155);
	dc.LineTo(565,155);
	Node(dc);
	dc.MoveTo(725,230);
	DownArrow(dc);
	dc.LineTo(725,210);
	VertCap(dc);
	dc.MoveTo(725,185);
	dc.LineTo(725,125);
	dc.LineTo(565,125);
	Node(dc);
	dc.MoveTo(355,155);
	Node(dc);
	dc.LineTo(505,155);
	Node(dc);
	dc.MoveTo(355,125);
	Node(dc);
	dc.LineTo(505,125);
	Node(dc);
//draw switch	
	dc.MoveTo(285,129);
	dc.LineTo(365,129);
	dc.MoveTo(495,129);
	dc.LineTo(575,129);

	//switch to dotted line here
	pen.CreatePen(PS_DASH,1,RGB(0,0,0));
	pOldPen = dc.SelectObject(&pen);
	dc.SetBkMode(TRANSPARENT);
	dc.MoveTo(325,129);
	dc.LineTo(365,80);
	dc.LineTo(565,80);
	dc.LineTo(535,129);
	dc.SelectObject(pOldPen);

	// Do not call CDialog::OnPaint() for painting messages
}

void CDialogCommonTeeDesign::RightArrow(CPaintDC & dc)
{
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x-5,y-5);
	dc.MoveTo(x,y);
	dc.LineTo(x-5,y+5);
	dc.MoveTo(x,y);
}

void CDialogCommonTeeDesign::LeftArrow(CPaintDC & dc)
{
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x+5,y-5);
	dc.MoveTo(x,y);
	dc.LineTo(x+5,y+5);
	dc.MoveTo(x,y);
}

void CDialogCommonTeeDesign::DownArrow(CPaintDC & dc)
{
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.LineTo(x+5,y-5);
	dc.MoveTo(x,y);
	dc.LineTo(x-5,y-5);
	dc.MoveTo(x,y);
}

void CDialogCommonTeeDesign::Node(CPaintDC & dc)
{
CPoint p;
int x,y;
	p=dc.GetCurrentPosition();
	x=p.x;y=p.y;
	dc.MoveTo(x,y);
	dc.Ellipse(x-4,y-4,x+4,y+4);
	dc.MoveTo(x,y);
}

void CDialogCommonTeeDesign::OnPrev() 
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

void CDialogCommonTeeDesign::display()
{
char buf[50];
	
	sprintf_s(buf,50,"Mode %c",title[46]);
	SetDlgItemText(IDC_M1,buf);
	SetDlgItemText(IDC_M4,buf);
	SetDlgItemText(IDC_M6,buf);
	SetDlgItemText(IDC_MODEA,buf);
	sprintf_s(buf,50,"Mode %c",title[52]);
	SetDlgItemText(IDC_M2,buf);
	SetDlgItemText(IDC_M3,buf);
	SetDlgItemText(IDC_M5,buf);
	SetDlgItemText(IDC_MODEB,buf);
	//display Reactances
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[1]); //ones are first
	SetDlgItemText(IDC_IN_REACTANCE1,buf);
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[2]);
	SetDlgItemText(IDC_SHUNT_REACTANCE1,buf);
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[3]);
	SetDlgItemText(IDC_OUT_REACTANCE1,buf);
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[4]);
	SetDlgItemText(IDC_IN_REACTANCE2,buf);
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[5]);
	SetDlgItemText(IDC_SHUNT_REACTANCE2,buf);
	sprintf_s(buf,50,"%1.2f Ohms",ACUReactance[6]);
	SetDlgItemText(IDC_OUT_REACTANCE2,buf);

	//display Inductances
	sprintf_s(buf,50,"%1.2f µH",ACUInd[1]); 
	SetDlgItemText(IDC_IN_INDUCTANCE1,buf);
	sprintf_s(buf,50,"%1.2f µH",ACUInd[2]);
	SetDlgItemText(IDC_SHUNT_INDUCTANCE1,buf);
	sprintf_s(buf,50,"%1.2f µH",ACUInd[3]);
	SetDlgItemText(IDC_OUT_INDUCTANCE1,buf);
	sprintf_s(buf,50,"%1.2f µH",ACUInd[4]);
	SetDlgItemText(IDC_IN_INDUCTANCE2,buf);
	sprintf_s(buf,50,"%1.2f µH",ACUInd[5]);
	SetDlgItemText(IDC_SHUNT_INDUCTANCE2,buf);
	sprintf_s(buf,50,"%1.2f µH",ACUInd[6]);
	SetDlgItemText(IDC_OUT_INDUCTANCE2,buf);

	//display Currents
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[1]); 
	SetDlgItemText(IDC_IN_CURRENT1,buf);
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[2]);
	SetDlgItemText(IDC_SHUNT_CURRENT1,buf);
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[3]);
	SetDlgItemText(IDC_OUT_CURRENT1,buf);
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[4]);
	SetDlgItemText(IDC_IN_CURRENT2,buf);
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[5]);
	SetDlgItemText(IDC_SHUNT_CURRENT2,buf);
	sprintf_s(buf,50,"%1.2f Amps",ACUCurrent[6]);
	SetDlgItemText(IDC_OUT_CURRENT2,buf);

	//display Voltages
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[1]); 
	SetDlgItemText(IDC_IN_VOLTAGE1,buf);
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[2]);
	SetDlgItemText(IDC_SHUNT_VOLTAGE1,buf);
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[3]);
	SetDlgItemText(IDC_OUT_VOLTAGE1,buf);
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[4]);
	SetDlgItemText(IDC_IN_VOLTAGE2,buf);
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[5]);
	SetDlgItemText(IDC_SHUNT_VOLTAGE2,buf);
	sprintf_s(buf,50,"%1.2f V",ACUVoltage[6]);
	SetDlgItemText(IDC_OUT_VOLTAGE2,buf);
	
	//display Capacitances
	m_ACUCap1.SetCurSel(index[1]);
	m_ACUCap2.SetCurSel(index[2]);
	m_ACUCap3.SetCurSel(index[3]);
	m_ACUCap4.SetCurSel(index[4]);
	m_ACUCap5.SetCurSel(index[5]);
	m_ACUCap6.SetCurSel(index[6]);

	//display relized capacitances
	sprintf_s(buf,50,"%1.6f µF",ACUCap[1]); 
	SetDlgItemText(IDC_IN_CAP_R1,buf);
	sprintf_s(buf,50,"%1.6f µF",ACUCap[2]);
	SetDlgItemText(IDC_SHUNT_CAP_R1,buf);
	sprintf_s(buf,50,"%1.6f µF",ACUCap[3]);
	SetDlgItemText(IDC_OUT_CAP_R1,buf);
	sprintf_s(buf,50,"%1.6f µF",ACUCap[4]);
	SetDlgItemText(IDC_IN_CAP_R2,buf);
	sprintf_s(buf,50,"%1.6f µF",ACUCap[5]);
	SetDlgItemText(IDC_SHUNT_CAP_R2,buf);
	sprintf_s(buf,50,"%1.6f µF",ACUCap[6]);
	SetDlgItemText(IDC_OUT_CAP_R2,buf);

	//display static properties
	sprintf_s(buf,50,"50.0 Ohms");
	SetDlgItemText(IDC_RIN1,buf);
	SetDlgItemText(IDC_RIN2,buf);
	sprintf_s(buf,50,"%1.1f°",ACU[1]);
	SetDlgItemText(IDC_PHASE1,buf);
	sprintf_s(buf,50,"%1.1f°",ACU[2]);
	SetDlgItemText(IDC_PHASE2,buf);
	sprintf_s(buf,50,"%s Ohms",DriveImpedance[1].getstring(buf, 50));
	SetDlgItemText(IDC_ZOUT1,buf);
	sprintf_s(buf,50,"%s Ohms",DriveImpedance[2].getstring(buf, 50));
	SetDlgItemText(IDC_ZOUT2,buf);
	sprintf_s(buf,50,"%1.1f W",TowerPower[1]);
	SetDlgItemText(IDC_POWER1,buf);
	sprintf_s(buf,50,"%1.1f W",TowerPower[2]);
	SetDlgItemText(IDC_POWER2,buf);

	if(CapIndex[1]==999)
		GetDlgItem(IDC_INFLAG1)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_INFLAG1)->ShowWindow(SW_HIDE);

	if(CapIndex[2]==999)
		GetDlgItem(IDC_SHUNTFLAG1)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_SHUNTFLAG1)->ShowWindow(SW_HIDE);

	if(CapIndex[3]==999)
		GetDlgItem(IDC_OUTFLAG1)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_OUTFLAG1)->ShowWindow(SW_HIDE);

	if(CapIndex[4]==999)
		GetDlgItem(IDC_INFLAG2)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_INFLAG2)->ShowWindow(SW_HIDE);

	if(CapIndex[5]==999)
		GetDlgItem(IDC_SHUNTFLAG2)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_SHUNTFLAG2)->ShowWindow(SW_HIDE);

	if(CapIndex[6]==999)
		GetDlgItem(IDC_OUTFLAG2)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_OUTFLAG2)->ShowWindow(SW_HIDE);
}

BOOL CDialogCommonTeeDesign::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
double omega = 8*atan(1.)*Frequency;
//char str[20];
int j;	
	if(!done)
	{
		CalcInitialValues();
	}
	else
	{
		for(int i=3;i>1;i--)
		{
			p_Phasor->Pop();//pop off inductor
/*			c = -1/(omega*ACUReactance[i]);
//			sprintf_s(str,20,"%1.6f",c);
			switch(i)
			{
			case 2:
				if(ACUReactance[i]<0) m_ACUCap2.AddString(str);
				break;
			case 3:
				if(ACUReactance[i]<0) m_ACUCap3.AddString(str);
				break;
			}
			c = -1/(omega*ACUReactance[i+3]);
			sprintf_s(str,20,"%1.6f",c);
			switch(i+3)
			{
			case 5:
				if(ACUReactance[i+3]<0) m_ACUCap5.AddString(str);
				break;
			case 6:
				if(ACUReactance[i+3]<0) m_ACUCap6.AddString(str);
				break;
			}*/
			index[i]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
			if(index[i]==0 && p_Phasor->Top()!=0)
				index[i]=15;
			if(p_Phasor->Top()==999)
			{
				j=0;
				while(abs(int(test[j]*100000)-int(ACUCap[i]*100000))>=2)
					j++;
				index[i]=j+1;
			}
/*			else if(p_Phasor->Top() == -1)
			{
				index[i]=16;
				ACUCap[i]=c;
			}*/
			p_Phasor->Pop();
			index[i+3]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
			if(index[i+3]==0 && p_Phasor->Top()!=0)
				index[i+3]=15;
			if(p_Phasor->Top()==999)
			{
				j=0;
				while(abs(int(test[j]*100000)-int(ACUCap[i+3]*100000))>=2)
					j++;
				index[i+3]=j+1;
			}
/*			else if(p_Phasor->Top() == -1)
			{
				index[i+3]=16;
				ACUCap[i+3]=c;
			}*/
			p_Phasor->Pop();
		}
		p_Phasor->Pop();//pop off inductor
/*		c = -1/(omega*ACUReactance[4]);
		sprintf_s(str,20,"%1.6f",c);
		if(ACUReactance[4]<0) m_ACUCap4.AddString(str);
*/		index[4]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
		if(index[4]==0 && p_Phasor->Top()!=0)
			index[4]=15;
		if(p_Phasor->Top()==999)
		{
			j=0;
			while(abs(int(test[j]*100000)-int(ACUCap[4]*100000))>=2)
				j++;
			index[4]=j+1;
		}
/*		else if(p_Phasor->Top() == -1)
		{
			index[4]=16;
			ACUCap[4]=c;
		}*/
		p_Phasor->Pop();
/*		c = -1/(omega*ACUReactance[1]);
		sprintf_s(str,20,"%1.6f",c);
		if(ACUReactance[1]<0) m_ACUCap4.AddString(str);
*/		index[1]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
		if(index[1]==0 && p_Phasor->Top()!=0)
			index[1]=15;
		if(p_Phasor->Top()==999)
		{
			j=0;
			while(abs(int(test[j]*100000)-int(ACUCap[1]*100000))>=2)
				j++;
			index[1]=j+1;
		}
/*		else if(p_Phasor->Top() == -1)
		{
			index[1]=16;
			ACUCap[1]=c;
		}*/
		p_Phasor->Pop();

		RealizeCapacitors();
		display();
	}
	
	SetWindowText(title);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogCommonTeeDesign::CalcInitialValues()
{
double rin = 50;
double rout = DriveImpedance[1].getre();
double xout = DriveImpedance[1].getim();
double Pi = 4*atan(1.);
double omega = 2*Pi*Frequency;
double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
double testcase;
int i;

	//Calculate the Reactance for each leg
	ACUReactance[2] = sqrt(rin*rout)/sin(ACU[1]*Pi/180);
	
	if(ACU[1]==90 || ACU[1]==-90)
	{
		ACUReactance[1]=-ACUReactance[2];
		ACUReactance[3]=-ACUReactance[2]-xout;
	}
	else
	{
		ACUReactance[1]=-ACUReactance[2]+rin/tan(ACU[1]*Pi/180);
		ACUReactance[3]=-ACUReactance[2]+rout/tan(ACU[1]*Pi/180)-xout;
	}

	//Calculate Capacitance
	for(i=1;i<=3;i++)
		if(ACUReactance[i]>=0)
			ACUCap[i]=0;
		else
			ACUCap[i]=-1/(ACUReactance[i]*omega);
	
	//Calculate Current
	ACUCurrent[1] = sqrt(TowerPower[1]/rin);
	ACUCurrent[3] = sqrt(TowerPower[1]/rout);
	ACUCurrent[2] = sqrt(ACUCurrent[1]*ACUCurrent[1]+ACUCurrent[3]*ACUCurrent[3]
					-2*ACUCurrent[1]*ACUCurrent[3]*cos(ACU[1]*Pi/180));

	//pick capacitors
//	CalcStress();
	for(i=1;i<=3;i++)
	{
		if(ACUReactance[i]>=0)
		{
			ACUInd[i]=ACUReactance[i]/omega;
			ACUCap[i]=0;
		}
		else
		{
			ACUCap[i]=-1/(omega*ACUReactance[i]);
			ACUInd[i]=0;
		}
		
		if(i!=3)
			testcase=MinCoilReactance;
		else
		{
			testcase=50;
			if(fabs(DriveImpedance[1].getre())/2>testcase)
				testcase=fabs(DriveImpedance[1].getre())/2;
			if(fabs(DriveImpedance[1].getim())/3>testcase)
				testcase=fabs(DriveImpedance[1].getim())/3;
		}
		int j=0;
		while(ACUInd[i]<testcase/omega && j!=15)
		{
			ACUCap[i]=test[j];
			ACUInd[i]=(1/(ACUCap[i]*omega)+ACUReactance[i])/omega;
			j++;
		}//while
		
		if(ACUInd[i]>=testcase/omega)
			index[i]=j; //set up the index of the selected capacitor
		else
			index[i]=15;

		if(ACUCap[i]==0)
			ACUVoltage[i]=0;
		else
			ACUVoltage[i]=ACUCurrent[i]*(1/(ACUCap[i]*omega));
	}//end for

	//do calculations for variable capacitors
/*	if(ACUReactance[1]<0)
	{
		c = -1/(omega*ACUReactance[1]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap1.GetCount()==16) m_ACUCap1.AddString(str);
		if(index[1]==16) ACUCap[1]=c;
	}
	if(ACUReactance[2]<0)
	{
		c = -1/(omega*ACUReactance[2]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap2.GetCount()==16) m_ACUCap2.AddString(str);
		if(index[2]==16) ACUCap[2]=c;
	}
	if(ACUReactance[3]<0)
	{
		c = -1/(omega*ACUReactance[3]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap3.GetCount()==16) m_ACUCap3.AddString(str);
		if(index[3]==16) ACUCap[3]=c;
	}*/

/****************************************************/
//do second tee network
/****************************************************/
	rout = DriveImpedance[2].getre();
	xout = DriveImpedance[2].getim();
	
	//Calculate the Reactance for each leg
	
	ACUReactance[5] = sqrt(rin*rout)/sin(ACU[2]*Pi/180);
	
	if(ACU[2]==90 || ACU[2]==-90)
	{
		ACUReactance[4]=-ACUReactance[5];
		ACUReactance[6]=-ACUReactance[5]-xout;
	}
	else
	{
		ACUReactance[4]=-ACUReactance[5]+rin/tan(ACU[2]*Pi/180);
		ACUReactance[6]=-ACUReactance[5]+rout/tan(ACU[2]*Pi/180)-xout;
	}

	//Calculate Capacitance
	for(i=4;i<=6;i++)
		if(ACUReactance[i]>=0)
			ACUCap[i]=0;
		else
			ACUCap[i]=-1/(ACUReactance[i]*omega);
	
	//Calculate Current
	ACUCurrent[4] = sqrt(TowerPower[2]/rin);
	ACUCurrent[6] = sqrt(TowerPower[2]/rout);
	ACUCurrent[5] = sqrt(ACUCurrent[4]*ACUCurrent[4]+ACUCurrent[6]*ACUCurrent[6]
					-2*ACUCurrent[4]*ACUCurrent[6]*cos(ACU[2]*Pi/180));

	//pick capacitors
//	CalcStress();
	for(i=4;i<=6;i++)
	{
		if(ACUReactance[i]>=0)
		{
			ACUInd[i]=ACUReactance[i]/omega;
			ACUCap[i]=0;
		}
		else
		{
			ACUCap[i]=-1/(omega*ACUReactance[i]);
			ACUInd[i]=0;
		}
		if(i!=6)
			testcase=MinCoilReactance;
		else
		{
			testcase=50;
			if(fabs(DriveImpedance[2].getre())/2>testcase)
				testcase=fabs(DriveImpedance[2].getre())/2;
			if(fabs(DriveImpedance[2].getim())/3>testcase)
				testcase=fabs(DriveImpedance[2].getim())/3;
		}
		
		int j=0;
		while(ACUInd[i]<testcase/omega && j!=15)
		{
			ACUCap[i]=test[j];
			ACUInd[i]=(1/(ACUCap[i]*omega)+ACUReactance[i])/omega;
			j++;
		}//while

		if(ACUInd[i]>=testcase/omega)
			index[i]=j; //set up the index of the selected capacitor
		else
			index[i]=15;

		if(ACUCap[i]==0)
			ACUVoltage[i]=0;
		else
			ACUVoltage[i]=ACUCurrent[i]*(1/(ACUCap[i]*omega));
	}//end for

	//do calculations for variable capacitors
/*	if(ACUReactance[4]<0)
	{
		c = -1/(omega*ACUReactance[4]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap4.GetCount()==16) m_ACUCap4.AddString(str);
		if(index[4]==16) ACUCap[4]=c;
	}
	if(ACUReactance[5]<0)
	{
		c = -1/(omega*ACUReactance[5]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap5.GetCount()==16) m_ACUCap5.AddString(str);
		if(index[5]==16) ACUCap[5]=c;
	}
	if(ACUReactance[6]<0)
	{
		c = -1/(omega*ACUReactance[6]);
		sprintf_s(str,"%1.6f",c);
		if(m_ACUCap6.GetCount()==16) m_ACUCap6.AddString(str);
		if(index[6]==16) ACUCap[6]=c;
	}*/

	RealizeCapacitors();
	display();
}

void CDialogCommonTeeDesign::OnCap1() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_IN_CAP1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[1]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[1] = f;
	}
	delete(lpsz);
	if(ACUCap[1]==0)
	{
		ACUInd[1] = ACUReactance[1]/(2*Pi*Frequency);
		ACUVoltage[1] = 0;
	}
	else if(m_ACUCap1.GetCurSel()==16)
	{
		ACUCap[1] = -1/(omega*ACUReactance[1]);
		ACUInd[1] = 0.0;
		ACUVoltage[1] = 1/(omega*ACUCap[1]) * ACUCurrent[1];
	}
	else
	{
		ACUInd[1] = (1/(2*Pi*Frequency*ACUCap[1]) + ACUReactance[1])/(2*Pi*Frequency);
		ACUVoltage[1] = ACUCurrent[1]/(2*Pi*Frequency*ACUCap[1]);
	}
	if(ACUInd[1] < 0)
	{
		m_ACUCap1.SetCurSel(index[1]);
		OnCap1();
	}
	else
	{
		index[1]=m_ACUCap1.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogCommonTeeDesign::OnCap2() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_SHUNT_CAP1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[2]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[2] = f;
	}
	delete(lpsz);
	if(ACUCap[2]==0)
	{
		ACUInd[2] = ACUReactance[2]/(2*Pi*Frequency);
		ACUVoltage[2] = 0;
	}
	else if(m_ACUCap2.GetCurSel()==16)
	{
		ACUCap[2] = -1/(omega*ACUReactance[2]);
		ACUInd[2] = 0.0;
		ACUVoltage[2] = 1/(omega*ACUCap[2]) * ACUCurrent[2];
	}
	else
	{
		ACUInd[2] = (1/(2*Pi*Frequency*ACUCap[2]) + ACUReactance[2])/(2*Pi*Frequency);
		ACUVoltage[2] = ACUCurrent[2]/(2*Pi*Frequency*ACUCap[2]);
	}
	if(ACUInd[2] < 0)
	{
		m_ACUCap2.SetCurSel(index[2]);
		OnCap2();
	}
	else
	{
		index[2]=m_ACUCap2.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogCommonTeeDesign::OnCap3() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_OUT_CAP1,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[3]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[3] = f;
	}
	delete(lpsz);
	if(ACUCap[3]==0)
	{
		ACUInd[3] = ACUReactance[3]/(2*Pi*Frequency);
		ACUVoltage[3] = 0;
	}
	else if(m_ACUCap3.GetCurSel()==16)
	{
		ACUCap[3] = -1/(omega*ACUReactance[3]);
		ACUInd[3] = 0.0;
		ACUVoltage[3] = 1/(omega*ACUCap[3]) * ACUCurrent[3];
	}
	else
	{
		ACUInd[3] = (1/(2*Pi*Frequency*ACUCap[3]) + ACUReactance[3])/(2*Pi*Frequency);
		ACUVoltage[3] = ACUCurrent[3]/(2*Pi*Frequency*ACUCap[3]);
	}
	if(ACUInd[3] < 0)
	{
		m_ACUCap3.SetCurSel(index[3]);
		OnCap3();
	}
	else
	{
		index[3]=m_ACUCap3.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogCommonTeeDesign::OnCap4() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_IN_CAP2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[4]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[4] = f;
	}
	delete(lpsz);
	if(ACUCap[4]==0)
	{
		ACUInd[4] = ACUReactance[4]/(2*Pi*Frequency);
		ACUVoltage[4] = 0;
	}
	else if(m_ACUCap4.GetCurSel()==16)
	{
		ACUCap[4] = -1/(omega*ACUReactance[4]);
		ACUInd[4] = 0.0;
		ACUVoltage[4] = 1/(omega*ACUCap[4]) * ACUCurrent[4];
	}
	else
	{
		ACUInd[4] = (1/(2*Pi*Frequency*ACUCap[4]) + ACUReactance[4])/(2*Pi*Frequency);
		ACUVoltage[4] = ACUCurrent[4]/(2*Pi*Frequency*ACUCap[4]);
	}
	if(ACUInd[4] < 0)
	{
		m_ACUCap4.SetCurSel(index[4]);
		OnCap4();
	}
	else
	{
		index[4]=m_ACUCap4.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogCommonTeeDesign::OnCap5() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_SHUNT_CAP2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[5]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[5] = f;
	}
	delete(lpsz);
	if(ACUCap[5]==0)
	{
		ACUInd[5] = ACUReactance[5]/(2*Pi*Frequency);
		ACUVoltage[5] = 0;
	}
	else if(m_ACUCap5.GetCurSel()==16)
	{
		ACUCap[5] = -1/(omega*ACUReactance[5]);
		ACUInd[5] = 0.0;
		ACUVoltage[5] = 1/(omega*ACUCap[5]) * ACUCurrent[5];
	}
	else
	{
		ACUInd[5] = (1/(2*Pi*Frequency*ACUCap[5]) + ACUReactance[5])/(2*Pi*Frequency);
		ACUVoltage[5] = ACUCurrent[5]/(2*Pi*Frequency*ACUCap[5]);
	}
	if(ACUInd[5] < 0)
	{
		m_ACUCap5.SetCurSel(index[5]);
		OnCap5();
	}
	else
	{
		index[5]=m_ACUCap5.GetCurSel();
		RealizeCapacitors();
		display();
	}
}
void CDialogCommonTeeDesign::OnCap6() 
{
CString str;
float f;
double Pi = 4*atan(1.);
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_OUT_CAP2,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str=="NO Cap")
		ACUCap[6]=0;
	else
	{
		sscanf_s(lpsz,"%f",&f);
		ACUCap[6] = f;
	}
	delete(lpsz);
	if(ACUCap[6]==0)
	{
		ACUInd[6] = ACUReactance[6]/(2*Pi*Frequency);
		ACUVoltage[6] = 0;
	}
	else if(m_ACUCap6.GetCurSel()==16)
	{
		ACUCap[6] = -1/(omega*ACUReactance[6]);
		ACUInd[6] = 0.0;
		ACUVoltage[6] = 1/(omega*ACUCap[6]) * ACUCurrent[6];
	}
	else
	{
		ACUInd[6] = (1/(2*Pi*Frequency*ACUCap[6]) + ACUReactance[6])/(2*Pi*Frequency);
		ACUVoltage[6] = ACUCurrent[6]/(2*Pi*Frequency*ACUCap[6]);
	}
	if(ACUInd[6] < 0)
	{
		m_ACUCap6.SetCurSel(index[6]);
		OnCap6();
	}
	else
	{
		index[6]=m_ACUCap6.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogCommonTeeDesign::RealizeCapacitors()
{
double omega = 8*atan(1.)*Frequency;
int i,j;
double cur[7];
	for (j=1;j<=3;j++)
	{
		if(index[j]==index[j+3])
		{
			cur[j]=ACUCurrent[j];
			cur[j+3]=ACUCurrent[j];
			if(ACUCurrent[j]<ACUCurrent[j+3])
			{
				cur[j]=ACUCurrent[j+3];
				cur[j+3]=ACUCurrent[j+3];
			}
		}
		else
		{
			cur[j]=ACUCurrent[j];
			cur[j+3]=ACUCurrent[j+3];
		}
	}
	for(j=1;j<=6;j++)
	{
		if(index[j]==16)
			CapIndex[j]=-1;
		else if(ACUCap[j]!=0)
		{
			for(i=index[j];i<=120;i+=15) // this is mica caps for inleg
			{
				if(cur[j]*p_Phasor->getSafetyCurrent()<p_Phasor->m_ComponentList[i].getCurrent(Frequency))
				{
					ACUCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
					CapIndex[j]=i;
					break;
				}
			}
			if(i>120)
			{
				for(i=120+index[j];i<=210;i+=15) //vacuum caps
				{
					if((1/(omega*p_Phasor->m_ComponentList[i].getCapacitance()) * cur[j])*p_Phasor->getSafetyVoltage()<p_Phasor->m_ComponentList[i].getVoltage())
					{
						ACUCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
						CapIndex[j]=i;
						break;
					}
				}
			}
			if(i>210)//if we couldn't find a cap
			{
				CapIndex[j]=999;
			}
		}
		else
			CapIndex[j]=0;

		if(ACUCap[j] == 0)
		{
			ACUInd[j] = ACUReactance[j]/omega;
			ACUVoltage[j] = 0;
		}
		else if(index[j]==16)
		{
			ACUInd[j] = 0.0;
			ACUVoltage[j] = 1/(omega*ACUCap[j]) * ACUCurrent[j];
		}
		else
		{
			ACUInd[j] = (1/(omega*ACUCap[j]) + ACUReactance[j])/omega;
			ACUVoltage[j] = 1/(omega*ACUCap[j]) * ACUCurrent[j];
		}
	}
}

void CDialogCommonTeeDesign::RealizeInductors()
{
int i,j;
double ind[4];
double cur[4];
	for(i=1;i<=3;i++)
	{
		if(ACUInd[i]>ACUInd[i+3])
			ind[i]=ACUInd[i];
		else
			ind[i]=ACUInd[i+3];
		if(ACUCurrent[i]>ACUCurrent[i+3])
			cur[i]=ACUCurrent[i];
		else
			cur[i]=ACUCurrent[i+3];
		IndIndex[i]=-1;
	}

	if(p_Phasor->getDatabase()==2) //pick one from Kintronics or Harris
	{
		for(j=1;j<=3;j++)
		{
			if(index[j]==16 && index[j+3]==16)
				IndIndex[j]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick fixed inductors
				{
					if(p_Phasor->m_ComponentList[i].Inductance>ind[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>cur[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
	}
	else if(p_Phasor->getDatabase()==3) //pick one from phasetek
	{
		for(j=1;j<=3;j++)
		{
			if(index[j]==16 && index[j+3]==16)
				IndIndex[j]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick fixed inductors
				{
					if(p_Phasor->m_ComponentList[i].Inductance>ind[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>cur[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
	}
	else //pick from LBA
	{
		for(j=1;j<=3;j++)
		{
			if(index[j]==16 && index[j+3]==16)
				IndIndex[j]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick fixed inductors
				{
					if(p_Phasor->m_ComponentList[i].Inductance>ind[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>cur[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
	}
	for(i=1;i<=3;i++)
		if(IndIndex[i]==-1)
			IndIndex[i]=999; //we couldn't find an inductor that works.
}

void CDialogCommonTeeDesign::OnOK() 
{
	// TODO: Add extra validation here
	OnCap1();
	OnCap2();
	OnCap3();
	OnCap4();
	OnCap5();
	OnCap6();
	RealizeInductors();
	
    if(CapIndex[1]==999)
		p_Phasor->PushUnrealized(ACUCap[1],-1,ACUCurrent[1],ACUVoltage[1]);
	p_Phasor->Push(CapIndex[1]);
    if(CapIndex[4]==999)
        p_Phasor->PushUnrealized(ACUCap[4],-1,ACUCurrent[4],ACUVoltage[4]);
	if(CapIndex[1]==CapIndex[4])
		p_Phasor->Push(CapIndex[4],FALSE,TRUE/*exclude*/);
	else
		p_Phasor->Push(CapIndex[4]);
    if(IndIndex[1]==999)
        p_Phasor->PushUnrealized(-1,ACUInd[1],ACUCurrent[1],-1);
	p_Phasor->Push(IndIndex[1]);
	for(int i=2;i<=3;i++)
	{
        if(CapIndex[i+3]==999)
            p_Phasor->PushUnrealized(ACUCap[i+3],-1,ACUCurrent[i+3],ACUVoltage[i+3]);
		if(CapIndex[i]==CapIndex[i+3])
			p_Phasor->Push(CapIndex[i+3],FALSE,TRUE/*exclude*/);
		else
			p_Phasor->Push(CapIndex[i+3]);
        if(CapIndex[i]==999)
            p_Phasor->PushUnrealized(ACUCap[i],-1,ACUCurrent[i],ACUVoltage[i]);
		p_Phasor->Push(CapIndex[i]);
        if(IndIndex[i]==999)
            p_Phasor->PushUnrealized(-1,ACUInd[i],ACUCurrent[i],-1);
		p_Phasor->Push(IndIndex[i]);
	}
	CDialog::OnOK();
}

void CDialogCommonTeeDesign::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas8bvy.htm", HH_DISPLAY_TOPIC, 0);
}

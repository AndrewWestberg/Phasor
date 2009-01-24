// DialogZeroDegPhaseDesign.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "math.h"
#include "DialogZeroDegPhaseDesign.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CDialogZeroDegPhaseDesign dialog


CDialogZeroDegPhaseDesign::CDialogZeroDegPhaseDesign(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogZeroDegPhaseDesign::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogZeroDegPhaseDesign)
	//}}AFX_DATA_INIT
}


void CDialogZeroDegPhaseDesign::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogZeroDegPhaseDesign)
	DDX_Control(pDX, IDC_IN_CAP, m_Cap);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogZeroDegPhaseDesign, CDialog)
	//{{AFX_MSG_MAP(CDialogZeroDegPhaseDesign)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_DEFAULTS, CalcInitialValues)
	ON_CBN_CLOSEUP(IDC_IN_CAP, OnInCap)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogZeroDegPhaseDesign message handlers

void CDialogZeroDegPhaseDesign::CalcInitialValues()
{
double Pi = 4*atan(1.);
double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .001, .00082, .0006, .0005, .0004, .0003, .0002, .00015, .000001};
double temp;
int i=15;

	temp = 1 / (2*Pi*Frequency*50);
	while(temp > test[i] || i<0)
		i--;
	Cap = test[i];
	index=i+1;
	Ind = 1/(pow(2*Pi*Frequency,2) * Cap);
	Current = sqrt(TowerPower/50);
	Voltage = Current/(2*Pi*Frequency*Cap);
	RealizeCapacitors();
	display();
}

void CDialogZeroDegPhaseDesign::Capacitor(CPaintDC &dc)//draws a horizontal capacitor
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
}

void CDialogZeroDegPhaseDesign::Inductor(CPaintDC &dc)//draws a horizontal inductor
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

void CDialogZeroDegPhaseDesign::display()
{
char buf[50];
	SetWindowText(title);
	//display Inductances
	sprintf_s(buf,"%1.2f",Ind);
	SetDlgItemText(IDC_IN_INDUCTANCE,buf);

	//display Currents
	sprintf_s(buf,"%1.2f",Current);
	SetDlgItemText(IDC_IN_CURRENT,buf);

	//display Voltages
	sprintf_s(buf,"%1.2f",Voltage);
	SetDlgItemText(IDC_IN_VOLTAGE,buf);
	
	//display Capacitances
	sprintf_s(buf,"%1.6f",Cap);
	SetDlgItemText(IDC_IN_CAP_R,buf);

	//display static properties
	sprintf_s(buf,"50.0 Ohms");
	SetDlgItemText(IDC_RIN,buf);
	sprintf_s(buf,"0.0°");
	SetDlgItemText(IDC_PHASE,buf);
	sprintf_s(buf,"50.0 + j0.0 Ohms");
	SetDlgItemText(IDC_ZOUT,buf);
	sprintf_s(buf,"%1.1f W",TowerPower);
	SetDlgItemText(IDC_POWER,buf);

	m_Cap.SetCurSel(index);
	if(CapIndex==999)
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_HIDE);
}

void CDialogZeroDegPhaseDesign::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
int MidX, MidY;
	MidX=270;
	MidY=40;
	
	dc.MoveTo(MidX, MidY);
	dc.LineTo(MidX+20,MidY);
	Capacitor(dc);
	
	dc.MoveTo(MidX-80, MidY);
	Inductor(dc);
	dc.LineTo(MidX, MidY);

	dc.MoveTo(MidX-70, MidY+20);
	dc.LineTo(MidX-30, MidY-20);
	dc.LineTo(MidX-30, MidY-15);
	dc.MoveTo(MidX-30, MidY-20);
	dc.LineTo(MidX-35, MidY-20);
	// Do not call CDialog::OnPaint() for painting messages}
}

void CDialogZeroDegPhaseDesign::OnPrev() 
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

BOOL CDialogZeroDegPhaseDesign::OnInitDialog() 
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
int j;	
	// TODO: Add extra initialization here
	if(!designed)
		CalcInitialValues();
	else
	{
		p_Phasor->Pop();//pop off inductor
		index=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
		if(index==0 && p_Phasor->Top()!=0)
			index=15;
		if(p_Phasor->Top()==999)
		{
			j=0;
			while(abs(int(test[j]*100000)-int(Cap*100000))>=2)
				j++;
			index=j+1;
		}
		p_Phasor->Pop(); //pop off capacitor
		p_Phasor->Pop(); //pop shunt coil
		RealizeCapacitors();
		display();
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogZeroDegPhaseDesign::RealizeCapacitors()
{
double omega = 8*atan(1.)*Frequency;
double Pi= 4*atan(1.);
int i;

	if(Cap!=0)
	{
		for(i=index;i<=120;i+=15) // this is mica caps for inleg
		{
			if(Current*p_Phasor->getSafetyCurrent()<p_Phasor->m_ComponentList[i].getCurrent(Frequency))
			{
				Cap=p_Phasor->m_ComponentList[i].getCapacitance();
				CapIndex=i;
				break;
			}
		}
		if(i>120)
		{
			for(i=120+index;i<=210;i+=15) //vacuum caps
			{
				if((1/(omega*p_Phasor->m_ComponentList[i].getCapacitance()) * Current)*p_Phasor->getSafetyVoltage()<p_Phasor->m_ComponentList[i].getVoltage())
				{
					Cap=p_Phasor->m_ComponentList[i].getCapacitance();
					CapIndex=i;
					break;
				}
			}
		}
		if(i>210)//we couldn't find a cap to match the specifications
		{
			CapIndex=999;
		}
	}
	else//if are not using a cap here
	{
		CapIndex=0;
	}

	if(Cap == 0)
	{
		Ind = 0;
		Voltage = 0;
	}
	else
	{
		Ind = 1/(pow(2*Pi*Frequency,2) * Cap);
		Current = sqrt(TowerPower/50);
		Voltage = Current/(2*Pi*Frequency*Cap);
	}
}

void CDialogZeroDegPhaseDesign::RealizeInductors()
{
int i;
IndIndex=0;
	if(p_Phasor->getDatabase()==2) //pick one from Kintronics
	{
		for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>Ind*1.7 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>Current*p_Phasor->getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	else if (p_Phasor->getDatabase()==3) //pick from Phasetek
	{
		for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>Ind*1.7 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>Current*p_Phasor->getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	else //pick from LBA
	{
		for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>Ind*1.7 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>Current*p_Phasor->getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	if(IndIndex==0)
		IndIndex=999;
}

void CDialogZeroDegPhaseDesign::OnInCap() 
{
float f;
CString str;
double Pi = 4*atan(1.);

	GetDlgItemText(IDC_IN_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	if(str == "NO Cap")
	{
		Cap=0;
		Voltage=0;
		Ind=0;
	}
	else
	{
		sscanf_s(lpsz,"%f",&f);
		Cap = f;
		Ind = 1/(pow(2*Pi*Frequency,2) * Cap);
		Current = sqrt(TowerPower/50);
		Voltage = Current/(2*Pi*Frequency*Cap);
	}
	delete(lpsz);
	if(Ind<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_Cap.SetCurSel(index);
		OnInCap();
	}
	else
	{
		index=m_Cap.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogZeroDegPhaseDesign::OnOK() 
{

    OnInCap();
	RealizeInductors();

	PushShuntCoil();
    if(CapIndex==999 || CapIndex==-1)
        p_Phasor->PushUnrealized(Cap,-1,Current,Voltage);
	p_Phasor->Push(CapIndex);
	if(CapIndex!=0)
    {
        if(IndIndex==999)
            p_Phasor->PushUnrealized(-1,Ind,Current,-1);
		p_Phasor->Push(IndIndex);
    }
	else
		p_Phasor->Push(0);

	CDialog::OnOK();
}

void CDialogZeroDegPhaseDesign::PushShuntCoil()
{
int i;
double uh1=uh-.1;
double cur;

	cur=sqrt(fabs(TowerPower)/50)*1.73;

	if(p_Phasor->getDatabase()==2) //pick one from Kintronics
	{
		for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>=uh1 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>cur)
			{
				p_Phasor->Push(i);
				break;
			}
		}
		if((HARRIS && i>240) || i>416)
		{
			p_Phasor->PushUnrealized(-1,uh1,cur,-1);
			p_Phasor->Push(999);
		}
	}
	else if (p_Phasor->getDatabase()==3) //pick from Phasetek
	{
		for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>=uh1 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>cur)
			{
				p_Phasor->Push(i);
				break;
			}
		}
		if((HARRIS && i>420) || i>596)
		{
			p_Phasor->PushUnrealized(-1,uh1,cur,-1);
			p_Phasor->Push(999);
		}
	}
	else //pick from LBA
	{
		for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inleg inductor
		{
			if(p_Phasor->m_ComponentList[i].Inductance>=uh1 &&
				p_Phasor->m_ComponentList[i].Current[1][1]>cur)
			{
				p_Phasor->Push(i);
				break;
			}
		}
		if((HARRIS && i>519) || i>695)
		{
			p_Phasor->PushUnrealized(-1,uh1,cur,-1);
			p_Phasor->Push(999);
		}
	}
}

void CDialogZeroDegPhaseDesign::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas67n2.htm", HH_DISPLAY_TOPIC, 0);
}

// DialogTeeDesign.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
//#include "cmplx.h"
#include "DialogTeeDesign.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CDialogTeeDesign dialog


CDialogTeeDesign::CDialogTeeDesign(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogTeeDesign::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogTeeDesign)
	//}}AFX_DATA_INIT

}


void CDialogTeeDesign::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogTeeDesign)
	DDX_Control(pDX, IDC_SHUNT_CAP, m_TeeCap2);
	DDX_Control(pDX, IDC_OUT_CAP, m_TeeCap3);
	DDX_Control(pDX, IDC_IN_CAP, m_TeeCap1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogTeeDesign, CDialog)
	//{{AFX_MSG_MAP(CDialogTeeDesign)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_DEFAULTS, CalcInitialValues)
	ON_CBN_CLOSEUP(IDC_IN_CAP, OnInCap)
	ON_CBN_CLOSEUP(IDC_OUT_CAP, OnOutCap)
	ON_CBN_CLOSEUP(IDC_SHUNT_CAP, OnShuntCap)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogTeeDesign message handlers

void CDialogTeeDesign::OnPaint() 
{
CPaintDC dc(this); // device context for painting

//LPRECT lpRect;
int MidX, MidY;
	//this->GetClientRect(lpRect);
	MidX=310;
	MidY=110;
	
	dc.MoveTo(MidX, MidY);
	dc.LineTo(MidX+20,MidY);
	Ind(dc);
	dc.LineTo(MidX+100,MidY);
	Cap(dc);
	
	dc.MoveTo(MidX-125, MidY);
	Cap(dc);
	dc.LineTo(MidX-80, MidY);
	Ind(dc);
	dc.LineTo(MidX, MidY);
	
	dc.MoveTo(MidX, MidY+145);
	Ground(dc);
	dc.MoveTo(MidX, MidY+145);
	dc.LineTo(MidX, MidY+125);
	VertCap(dc);
	dc.LineTo(MidX, MidY+80);
	VertInd(dc);
	dc.LineTo(MidX, MidY);

	if(title[1]!='C')//inleg inductor is variable
	{
		dc.MoveTo(MidX-70, MidY+20);
		dc.LineTo(MidX-30, MidY-20);
		dc.LineTo(MidX-30, MidY-15);
		dc.MoveTo(MidX-30, MidY-20);
		dc.LineTo(MidX-35, MidY-20);
	}
	if(title[1]=='o')//cptee or power divider
	{
		dc.MoveTo(MidX-20, MidY+70);
		dc.LineTo(MidX+20, MidY+30);
		dc.LineTo(MidX+20, MidY+35);
		dc.MoveTo(MidX+20, MidY+30);
		dc.LineTo(MidX+15, MidY+30);
	}

	// Do not call CDialog::OnPaint() for painting messages
}

void CDialogTeeDesign::Cap(CPaintDC &dc)//draws a horizontal capacitor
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

void CDialogTeeDesign::Ind(CPaintDC &dc)//draws a horizontal inductor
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

void CDialogTeeDesign::Ground(CPaintDC &dc)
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
}

void CDialogTeeDesign::VertCap(CPaintDC &dc)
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

void CDialogTeeDesign::VertInd(CPaintDC &dc)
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

void CDialogTeeDesign::OnPrev() 
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

BOOL CDialogTeeDesign::OnInitDialog() 
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

int j;
double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
double Pi = 4*atan(1.),c;
double omega = 2*Pi*Frequency;
char str[20];
	// TODO: Add extra initialization here
	if(!designed)
		CalcInitialValues(); // this function also calls display()
	else
	{
		for(int i=3;i!=0;i--)
		{
			c = -1/(omega*TeeReactance[i]);
			sprintf_s(str,"%1.6f",c);
			switch(i)
			{
			case 1:
				if(TeeReactance[1]<0) m_TeeCap1.AddString(str);
				break;
			case 2:
				if(TeeReactance[2]<0) m_TeeCap2.AddString(str);
				break;
			case 3:
				if(TeeReactance[3]<0) m_TeeCap3.AddString(str);
				break;
			}

			p_Phasor->Pop();
			index[i]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
			if(index[i]==0 && p_Phasor->Top()!=0)
				index[i]=15;
			if(p_Phasor->Top()==999)
			{
				j=0;
				while(abs(int(test[j]*100000)-int(TeeCap[i]*100000))>=2)
					j++;
				index[i]=j+1;
			}
			else if(p_Phasor->Top() == -1)
			{
				index[i]=16;
				TeeCap[i]=c;
			}
			p_Phasor->Pop();
		}
		if(title[1]=='h')
			p_Phasor->Pop();//pop shunt divider coil
		RealizeCapacitors();
		display();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogTeeDesign::CalcInitialValues()
{
int i;
double rin = fabs(rrin);
double rout = fabs(LoadImpedance.getre());
double xout = LoadImpedance.getim();
double c;
double Pi = 4*atan(1.);
double omega = 2*Pi*Frequency;
double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
double testcase;
char str[20];

	//Calculate the Reactance for each leg
	
	TeeReactance[2] = sqrt(rin*rout)/sin(TeePhase*Pi/180);
	
	if(TeePhase==90 || TeePhase==-90)
	{
		TeeReactance[1]=-TeeReactance[2];
		TeeReactance[3]=-TeeReactance[2]-xout;
	}
	else
	{
		TeeReactance[1]=-TeeReactance[2]+rin/tan(TeePhase*Pi/180);
		TeeReactance[3]=-TeeReactance[2]+rout/tan(TeePhase*Pi/180)-xout;
	}

	//Calculate Capacitance
	for(i=1;i<=3;i++)
	{
		if(TeeReactance[i]>=0)
			TeeCap[i]=0;
		else
			TeeCap[i]=-1/(TeeReactance[i]*omega);
	}
	
	//Calculate Current
	TeeCurrent[1] = sqrt(Power/rin);
	TeeCurrent[3] = sqrt(Power/rout);
	TeeCurrent[2] = sqrt(TeeCurrent[1]*TeeCurrent[1]+TeeCurrent[3]*TeeCurrent[3]
					-2*TeeCurrent[1]*TeeCurrent[3]*cos(TeePhase*Pi/180));

	//pick capacitors
//	CalcStress();
	for(i=1;i<=3;i++)
	{
		if(TeeReactance[i]>=0)
		{
			TeeInd[i]=TeeReactance[i]/omega;
			TeeCap[i]=0;
		}
		else
		{
			TeeCap[i]=-1/(omega*TeeReactance[i]);
			TeeInd[i]=0;
		}
		testcase=MinCoilReactance;
		if(title[0]=='P' && i==1)
			testcase=50;
		if(title[1]=='C' && i==3)
		{
			testcase=50;
			if(fabs(LoadImpedance.getre())/2>testcase)
				testcase=fabs(LoadImpedance.getre())/2;
			if(fabs(LoadImpedance.getim())/3>testcase)
				testcase=fabs(LoadImpedance.getim())/3;
		}

		int j=0;
		if((i==2 && TeeCap[2]!=0) || i!=2)
		{
			while(TeeInd[i]<testcase/omega && j!=15)
			{
				TeeCap[i]=test[j];
				TeeInd[i]=(1/(TeeCap[i]*omega)+TeeReactance[i])/omega;
				j++;
			}//while
		}
		if((TeeInd[i]>=testcase/omega) || (i==2 && TeeCap[2]==0))
			index[i]=j; //set up the index of the selected capacitor
		else
			index[i]=16;
					  
		if(TeeCap[i]==0)
			TeeVoltage[i]=0;
		else
			TeeVoltage[i]=TeeCurrent[i]*(1/(TeeCap[i]*omega));
	}//end for

	//do calculations for variable capacitors
	if(TeeReactance[1]<0)
	{
		c = -1/(omega*TeeReactance[1]);
		sprintf_s(str,"%1.6f",c);
		if(m_TeeCap1.GetCount()==16) m_TeeCap1.AddString(str);
		if(index[1]==16) TeeCap[1]=c;
	}
	if(TeeReactance[2]<0)
	{
		c = -1/(omega*TeeReactance[2]);
		sprintf_s(str,"%1.6f",c);
		if(m_TeeCap2.GetCount()==16) m_TeeCap2.AddString(str);
		if(index[2]==16) TeeCap[2]=c;
	}
	if(TeeReactance[3]<0)
	{
		c = -1/(omega*TeeReactance[3]);
		sprintf_s(str,"%1.6f",c);
		if(m_TeeCap3.GetCount()==16) m_TeeCap3.AddString(str);
		if(index[3]==16) TeeCap[3]=c;
	}

	RealizeCapacitors();//fix capacitances and recalculate values.
	display();
}

void CDialogTeeDesign::display()
{
char buf[50];
	SetWindowText(title);
	//display Reactances
	sprintf_s(buf,"%1.2f",TeeReactance[1]);
	SetDlgItemText(IDC_IN_REACTANCE,buf);
	sprintf_s(buf,"%1.2f",TeeReactance[2]);
	SetDlgItemText(IDC_SHUNT_REACTANCE,buf);
	sprintf_s(buf,"%1.2f",TeeReactance[3]);
	SetDlgItemText(IDC_OUT_REACTANCE,buf);

	//display Inductances
	sprintf_s(buf,"%1.2f",TeeInd[1]);
	SetDlgItemText(IDC_IN_INDUCTANCE,buf);
	sprintf_s(buf,"%1.2f",TeeInd[2]);
	SetDlgItemText(IDC_SHUNT_INDUCTANCE,buf);
	sprintf_s(buf,"%1.2f",TeeInd[3]);
	SetDlgItemText(IDC_OUT_INDUCTANCE,buf);

	//display Currents
	sprintf_s(buf,"%1.2f",TeeCurrent[1]);
	SetDlgItemText(IDC_IN_CURRENT,buf);
	sprintf_s(buf,"%1.2f",TeeCurrent[2]);
	SetDlgItemText(IDC_SHUNT_CURRENT,buf);
	sprintf_s(buf,"%1.2f",TeeCurrent[3]);
	SetDlgItemText(IDC_OUT_CURRENT,buf);

	//display Voltages
	sprintf_s(buf,"%1.2f",TeeVoltage[1]);
	SetDlgItemText(IDC_IN_VOLTAGE,buf);
	sprintf_s(buf,"%1.2f",TeeVoltage[2]);
	SetDlgItemText(IDC_SHUNT_VOLTAGE,buf);
	sprintf_s(buf,"%1.2f",TeeVoltage[3]);
	SetDlgItemText(IDC_OUT_VOLTAGE,buf);
	
	//display Capacitances
	sprintf_s(buf,"%1.6f",TeeCap[1]);
	SetDlgItemText(IDC_IN_CAP_R,buf);
	sprintf_s(buf,"%1.6f",TeeCap[2]);
	SetDlgItemText(IDC_SHUNT_CAP_R,buf);
	sprintf_s(buf,"%1.6f",TeeCap[3]);
	SetDlgItemText(IDC_OUT_CAP_R,buf);
	
	//display picklist item
	m_TeeCap1.SetCurSel(index[1]);
	m_TeeCap2.SetCurSel(index[2]);
	m_TeeCap3.SetCurSel(index[3]);

	//display static properties
	sprintf_s(buf,"%1.1f Ohms",fabs(rrin));
	SetDlgItemText(IDC_RIN,buf);
	sprintf_s(buf,"%1.1f°",TeePhase);
	SetDlgItemText(IDC_PHASE,buf);
	sprintf_s(buf,"%s Ohms",LoadImpedance.getstring(buf, 50));
	SetDlgItemText(IDC_ZOUT,buf);
	sprintf_s(buf,"%1.1f W",Power);
	SetDlgItemText(IDC_POWER,buf);

	if(CapIndex[1]==999)
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_HIDE);

	if(CapIndex[2]==999)
		GetDlgItem(IDC_SHUNTFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_SHUNTFLAG)->ShowWindow(SW_HIDE);
	
	if(CapIndex[3]==999)
		GetDlgItem(IDC_OUTFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_OUTFLAG)->ShowWindow(SW_HIDE);
}

void CDialogTeeDesign::CalcStress()
{
double Pi = 4*atan(1.);
double omega = 2*Pi*Frequency;
double xcap;

	for(int i=1;i<=3;i++)
	{
		if(TeeCap[i]==0)
		{
			TeeInd[i]=TeeReactance[i]/omega;
			TeeVoltage[i]=0;
		}
		else
		{
			xcap = 1/(TeeCap[i]*omega);		
			TeeInd[i]=(TeeReactance[i]+xcap)/omega;
			TeeVoltage[i]=TeeCurrent[i]*xcap;
		}
	}
}

void CDialogTeeDesign::OnInCap() 
{
CString str;
float f;
double omega = 8*atan(1.)*Frequency;
	
	GetDlgItemText(IDC_IN_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	TeeCap[1] = f;
	delete(lpsz);
	
	if(str=="NO Cap")
		TeeCap[1]=0;

	if(TeeCap[1] < 0.0000008)
		TeeCap[1] = 0;
	if(TeeCap[1] == 0)
	{
		TeeInd[1] = TeeReactance[1]/omega;
		TeeVoltage[1] = 0;
	}
	else if(m_TeeCap1.GetCurSel()==16)
	{
		TeeCap[1] = -1/(omega*TeeReactance[1]);
		TeeInd[1] = 0.0;
		TeeVoltage[1] = 1/(omega*TeeCap[1]) * TeeCurrent[1];
	}
	else
	{
		TeeInd[1] = (1/(omega*TeeCap[1]) + TeeReactance[1])/omega;
		TeeVoltage[1] = 1/(omega*TeeCap[1]) * TeeCurrent[1];
	}
	if(TeeInd[1]<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_TeeCap1.SetCurSel(index[1]);
		OnInCap();
	}
	else
	{
		index[1] = m_TeeCap1.GetCurSel();
		RealizeCapacitors();//this realizes the capacitors, and recalculates according to them.
		display();
	}
}

void CDialogTeeDesign::OnShuntCap() 
{
CString str;
float f;
double omega = 8*atan(1.)*Frequency;
	
	GetDlgItemText(IDC_SHUNT_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	TeeCap[2] = f;
	delete(lpsz);
	
	if(str=="NO Cap")
		TeeCap[2]=0;

	if(TeeCap[2] < 0.0000008)
		TeeCap[2] = 0;
	if(TeeCap[2] == 0)
	{
		TeeInd[2] = TeeReactance[2]/omega;
		TeeVoltage[2] = 0;
	}
	else if(m_TeeCap2.GetCurSel()==16)
	{
		TeeCap[2] = -1/(omega*TeeReactance[2]);
		TeeInd[2] = 0.0;
		TeeVoltage[2] = 1/(omega*TeeCap[2]) * TeeCurrent[2];
	}
	else
	{
		TeeInd[2] = (1/(omega*TeeCap[2]) + TeeReactance[2])/omega;
		TeeVoltage[2] = 1/(omega*TeeCap[2]) * TeeCurrent[2];
	}
	if(TeeInd[2]<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_TeeCap2.SetCurSel(index[2]);
		OnShuntCap();
	}
	else
	{
		index[2] = m_TeeCap2.GetCurSel();
		RealizeCapacitors();//this realizes the capacitors, and recalculates according to them.
		display();
	}
}

void CDialogTeeDesign::OnOutCap() 
{
CString str;
float f;
double omega = 8*atan(1.)*Frequency;
	
	GetDlgItemText(IDC_OUT_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	TeeCap[3] = f;
	delete(lpsz);
	
	if(str=="NO Cap")
		TeeCap[3]=0;

	if(TeeCap[3] < 0.0000008)
		TeeCap[3] = 0;
	if(TeeCap[3] == 0)
	{
		TeeInd[3] = TeeReactance[3]/omega;
		TeeVoltage[3] = 0;
	}
	else if(m_TeeCap3.GetCurSel()==16)
	{
		TeeCap[3] = -1/(omega*TeeReactance[3]);
		TeeInd[3] = 0.0;
		TeeVoltage[3] = 1/(omega*TeeCap[3]) * TeeCurrent[3];
	}
	else
	{
		TeeInd[3] = (1/(omega*TeeCap[3]) + TeeReactance[3])/omega;
		TeeVoltage[3] = 1/(omega*TeeCap[3]) * TeeCurrent[3];
	}
	if(TeeInd[3]<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_TeeCap3.SetCurSel(index[3]);
		OnOutCap();
	}
	else
	{
		index[3] = m_TeeCap3.GetCurSel();
		RealizeCapacitors();//this realizes the capacitors, and recalculates according to them.
		display();
	}
}

void CDialogTeeDesign::RealizeCapacitors()
{
double omega = 8*atan(1.)*Frequency;
int i,j;
	for (j=1;j<=3;j++)
	{
		if(index[j]==16)
			CapIndex[j]=-1;
		else if(TeeCap[j]!=0)
		{
			for(i=index[j];i<=120;i+=15) // this is mica caps for inleg
			{
				if(TeeCurrent[j]*p_Phasor->getSafetyCurrent()<p_Phasor->m_ComponentList[i].getCurrent(Frequency))
				{
					TeeCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
					CapIndex[j]=i;
					break;
				}
			}
			if(i>120)
			{
				for(i=120+index[j];i<=210;i+=15) //vacuum caps
				{
					if((1/(omega*p_Phasor->m_ComponentList[i].getCapacitance()) * TeeCurrent[j])*p_Phasor->getSafetyVoltage()<p_Phasor->m_ComponentList[i].getVoltage())
					{
						TeeCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
						CapIndex[j]=i;
						break;
					}
				}
			}
			if(i>210)//we couldn't find a cap to match the specifications
			{
				CapIndex[j]=999;
			}
		}
		else//if are not using a cap here
		{
			CapIndex[j]=0;
		}

		if(TeeCap[j] == 0)
		{
			TeeInd[j] = TeeReactance[j]/omega;
			TeeVoltage[j] = 0;
		}
		else if(index[j]==16)
		{
			TeeInd[j] = 0.0;
			TeeVoltage[j] = 1/(omega*TeeCap[j]) * TeeCurrent[j];
		}
		else
		{
			TeeInd[j] = (1/(omega*TeeCap[j]) + TeeReactance[j])/omega;
			TeeVoltage[j] = 1/(omega*TeeCap[j]) * TeeCurrent[j];
		}
	}
}

void CDialogTeeDesign::OnOK() 
{
	OnInCap();
	OnShuntCap(); //this makes sure everything has been realized to correct values.
	OnOutCap();
	RealizeInductors();
	if(title[1]=='h')
	{
		int tower=title[24]-48; //get tower # from title
		int mode=title[31]-48;
		if(p_Phasor->PDType[mode][tower] != "None")
			PushShuntCoil();
	}
	for(int i=1;i<=3;i++)
	{
        if(CapIndex[i]==999 || CapIndex[i]==-1)
            p_Phasor->PushUnrealized(TeeCap[i],-1,TeeCurrent[i],TeeVoltage[i]);
		p_Phasor->Push(CapIndex[i]);
        if(IndIndex[i]==999)
            p_Phasor->PushUnrealized(-1,TeeInd[i],TeeCurrent[i],-1);
		p_Phasor->Push(IndIndex[i]);
	}
	
	CDialog::OnOK();
}

void CDialogTeeDesign::RealizeInductors()
{
int i;
double omega=2*4*atan(1.)*Frequency;

	for(i=1;i<=3;i++)
		IndIndex[i]=-1;
	if(p_Phasor->getDatabase()==2) //pick one from Kintronics/Harris
	{
		switch(title[1])
		{
		case 'o'://common point or power divider
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'h'://phase shifter
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inlegleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'C'://ACU
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=211;i<=(HARRIS?234:355);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		}//end switch
	}
	else if(p_Phasor->getDatabase()==3) //pick one from phasetek
	{
		switch(title[1])
		{
		case 'o'://common point or power divider
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'h'://phase shifter
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inlegleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'C'://ACU
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		}//end switch
	}
	else //pick one from LBA
	{
		switch(title[1])
		{
		case 'o'://common point or power divider
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'h'://phase shifter
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inlegleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick outleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		case 'C'://ACU
			if(index[1]==16)
				IndIndex[1]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[1]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[1]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[1]=i;
						break;
					}
				}
			if(index[2]==16)
				IndIndex[2]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[2]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[2]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[2]=i;
						break;
					}
				}
			if(index[3]==16)
				IndIndex[3]=0;
			else
				for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)//pick shuntleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>TeeInd[3]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>TeeCurrent[3]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[3]=i;
						break;
					}
				}
			break;
		}//end switch
	}
	for(i=1;i<=3;i++)
		if(IndIndex[i]==-1)
			IndIndex[i]=999; //if we couldn't find a matching inductor
}

void CDialogTeeDesign::PushShuntCoil()
{
int i;
double uh1=uh-.1;
double cur;

	cur=sqrt(fabs(Power)/50)*1.73;

	if(p_Phasor->getDatabase()==2) //pick one from Kintronics/Harris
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

void CDialogTeeDesign::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas4o4u.htm", HH_DISPLAY_TOPIC, 0);
}

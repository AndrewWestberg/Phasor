// DialogPiDesign.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
//#include "Cmplx.h"
#include "DialogPiDesign.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CDialogPiDesign dialog


CDialogPiDesign::CDialogPiDesign(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogPiDesign::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogPiDesign)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDialogPiDesign::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogPiDesign)
	DDX_Control(pDX, IDC_OUT_CAP, m_PiCap2);
	DDX_Control(pDX, IDC_IN_CAP, m_PiCap1);
	DDX_Control(pDX, IDC_RADIO_PARALLEL, m_RadioParallel);
	DDX_Control(pDX, IDC_RADIO_SERIES, m_RadioSeries);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogPiDesign, CDialog)
	//{{AFX_MSG_MAP(CDialogPiDesign)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDPREV, OnPrev)
	ON_BN_CLICKED(IDC_RADIO_PARALLEL, OnRadioParallel)
	ON_BN_CLICKED(IDC_RADIO_SERIES, OnRadioSeries)
	ON_BN_CLICKED(IDC_DEFAULTS, CalcInitialValues)
	ON_CBN_CLOSEUP(IDC_IN_CAP, OnInCap)
	ON_CBN_CLOSEUP(IDC_OUT_CAP, OnOutCap)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogPiDesign message handlers

void CDialogPiDesign::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	int MidX, MidY;
	
	MidX=310;
	MidY=110;
	
	dc.MoveTo(MidX-125, MidY);
	Cap(dc);
	dc.LineTo(MidX-80, MidY);
	Ind(dc);
	dc.LineTo(MidX, MidY);
	//draw variable inleg inductor
	dc.MoveTo(MidX-70, MidY+20);
	dc.LineTo(MidX-30, MidY-20);
	dc.LineTo(MidX-30, MidY-15);
	dc.MoveTo(MidX-30, MidY-20);
	dc.LineTo(MidX-35, MidY-20);
	if(m_RadioSeries.GetCheck()==1)
	{
		//draw series outleg
		dc.MoveTo(MidX, MidY+145);
		Ground(dc);
		dc.MoveTo(MidX, MidY+145);
		dc.LineTo(MidX, MidY+125);
		VertCap(dc);
		dc.LineTo(MidX, MidY+80);
		VertInd(dc);
		dc.LineTo(MidX, MidY);
		//draw variable shuntleg inductor
		dc.MoveTo(MidX-20, MidY+70);
		dc.LineTo(MidX+20, MidY+30);
		dc.LineTo(MidX+20, MidY+35);
		dc.MoveTo(MidX+20, MidY+30);
		dc.LineTo(MidX+15, MidY+30);
	}
	else
	{
		//draw parallel outleg here
		dc.MoveTo(MidX, MidY);
		dc.LineTo(MidX, MidY+101);
		dc.MoveTo(MidX, MidY+145);
		Ground(dc);
		dc.MoveTo(MidX, MidY+145);
		dc.LineTo(MidX, MidY+125);
		VertCap(dc);
		dc.MoveTo(MidX+40, MidY+145);
		Ground(dc);
		dc.MoveTo(MidX+40, MidY+145);
		VertInd(dc);
		dc.LineTo(MidX, MidY+85);
		//draw variable shuntleg inductor
		dc.MoveTo(MidX+20, MidY+135);
		dc.LineTo(MidX+60, MidY+95);
		dc.LineTo(MidX+55, MidY+95);
		dc.MoveTo(MidX+60, MidY+95);
		dc.LineTo(MidX+60, MidY+100);
	}
	// Do not call CDialog::OnPaint() for painting messages
}

void CDialogPiDesign::Cap(CPaintDC &dc)//draws a horizontal capacitor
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

void CDialogPiDesign::Ind(CPaintDC &dc)//draws a horizontal inductor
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

void CDialogPiDesign::Ground(CPaintDC &dc)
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

void CDialogPiDesign::VertCap(CPaintDC &dc)//height == 25 pixels
{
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

void CDialogPiDesign::VertInd(CPaintDC &dc)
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
void CDialogPiDesign::OnPrev() 
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

BOOL CDialogPiDesign::OnInitDialog() 
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
	double c;
	double Pi = 4*atan(1.);
	double omega = 2*Pi*Frequency;
	char str[20];
	int i,j;

	rin = (BusImped.getre()*BusImped.getre()+BusImped.getim()*BusImped.getim())/BusImped.getre()*SystemPower/fabs(Power);
	if(!designed)
	{
		PiReactance[1] = -sin(PiPhase*Pi/180)/sqrt(1/rin*0.02);
		if(fabs(PiPhase) == 90)
			PiReactance[2] = -PiReactance[1];
		else
			PiReactance[2] = -1/(1/PiReactance[1]+0.02/tan(PiPhase*Pi/180));
		if(fabs(PiReactance[2]) > 100)
			m_RadioParallel.SetCheck(1);
		else
		{
			m_RadioSeries.SetCheck(1);
			m_RadioParallel.EnableWindow(FALSE);
		}
		CalcInitialValues();
	}
	else
	{
		for(i=2;i!=0;i--)
		{
			c = -1/(omega*PiReactance[i]);
			sprintf_s(str,"%1.6f",c);
			switch(i)
			{
			case 1:
				if(PiReactance[1]<0) m_PiCap1.AddString(str);
				break;
			case 2:
				if(PiReactance[2]<0) m_PiCap2.AddString(str);
				break;
			}
			p_Phasor->Pop();
			index[i]=p_Phasor->Top()-(int(p_Phasor->Top()/15)*15);
			if(index[i]==0 && p_Phasor->Top()!=0)
				index[i]=15;
			if(p_Phasor->Top()==999)
			{
				j=0;
				while(abs(int(test[j]*100000)-int(PiCap[i]*100000))>=2)
					j++;
				index[i]=j+1;
			}
			else if(p_Phasor->Top() == -1)
			{
				index[i]=16;
				PiCap[i]=c;
			}
			p_Phasor->Pop();
		}
		if(PiCurrent[3]!=0)
			m_RadioParallel.SetCheck(1);
		else
		{
			m_RadioSeries.SetCheck(1);
			if(fabs(PiReactance[2])<=100)
				m_RadioParallel.EnableWindow(FALSE);
		}
		RealizeCapacitors();
		display();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogPiDesign::OnRadioParallel() 
{
	CRect c;
	GetClientRect(c);
	InvalidateRect(c);
	CalcInitialValues();
	if( m_PiCap2.GetCount()==17 )
		m_PiCap2.DeleteString(16);
}

void CDialogPiDesign::OnRadioSeries() 
{
	PiCurrent[3] = 0;
	CRect c;
	GetClientRect(c);
	InvalidateRect(c);
	CalcInitialValues();
}

void CDialogPiDesign::CalcInitialValues()
{
double c;
double Pi = 4*atan(1.);
double omega = 2*Pi*Frequency;
double test[] = {.01, .005, .004, .003, .0025, .002, .0015, .00125, .001, .0008, .00065, .0005, .0004, .0003, .0002};
char str[20];
int j;
Cmplx imp=50*Cmplx(0,PiReactance[2])/Cmplx(50,PiReactance[2])+Cmplx(0,PiReactance[1]);

	//Calculate Capacitance
	if(PiReactance[1]>=0)
		PiCap[1]=0;
	else
		PiCap[1]=-1/(PiReactance[1]*omega);

	if(m_RadioSeries.GetCheck())
		if(PiReactance[2]>=0)
			PiCap[2] = 0;
		else
			PiCap[2]=-1/(PiReactance[2]*omega);
	else
		if(PiReactance[2]>=0)
			PiCap[2]=test[0];
	
//pick capacitors
//	CalcStress();
		if(PiReactance[1]>=0)
		{
			PiInd[1]=PiReactance[1]/omega;
			PiCap[1]=0;
		}
		else
		{
			PiCap[1]=-1/(omega*PiReactance[1]);
			PiInd[1]=0;
		}
		
		j=0;
		while(PiInd[1]<MinCoilReactance/omega && j!=15)
		{
			PiCap[1]=test[j];
			PiInd[1]=(1/(PiCap[1]*omega)+PiReactance[1])/omega;
			j++;
		}//while
		if(PiInd[1]>=MinCoilReactance/omega)
			index[1]=j; //set up the index of the selected capacitor
		else
			index[1]=16;

		//do current for input
		PiCurrent[1] = sqrt(fabs(Power)/imp.getre());
		if(PiCap[1]==0)
			PiVoltage[1]=0;
		else
			PiVoltage[1]=PiCurrent[1]*(1/(PiCap[1]*omega));

		
		if(m_RadioSeries.GetCheck())
		{
			if(PiReactance[2]>=0)
			{
				PiInd[2]=PiReactance[2]/omega;
				PiCap[2]=0;
			}
			else
			{
				PiCap[2]=-1/(omega*PiReactance[2]);
				PiInd[2]=0;
			}
			
			j=0;
			while(PiInd[2]<MinCoilReactance/omega && j!=15)
			{
				PiCap[2]=test[j];
				PiInd[2]=(1/(PiCap[2]*omega)+PiReactance[2])/omega;
				j++;
			}//while
			if(PiInd[2]>MinCoilReactance/omega)
				index[2]=j; //set up the index of the selected capacitor
			else
				index[2]=16;

			//do current for shunt
			PiCurrent[2] = sqrt(fabs(Power)*50)/fabs(PiReactance[2]);
			PiCurrent[3] = 0;
			if(PiCap[2]==0)
				PiVoltage[2]=0;
			else
				PiVoltage[2]=PiCurrent[2]*(1/(PiCap[2]*omega));
		}
		else //Parallel leg
		{
			j = 0;
			PiCap[2] = test[j];
			while(1/(omega*PiCap[2]) <= 50)
			{
				j++;
				PiCap[2] = test[j];
			}
			index[2]=j+1;
			PiInd[2] = (1/(1/PiReactance[2]+omega*PiCap[2]))/omega;
			PiCurrent[3] = sqrt(fabs(Power)*50)/(omega*PiInd[2]);
			PiCurrent[2] = sqrt(fabs(Power)*50)*omega*PiCap[2];
			PiVoltage[2]=PiCurrent[2]*(1/(PiCap[2]*omega));
		}

	//do calculations for variable capacitors
	if(PiReactance[1]<0)
	{
		c = -1/(omega*PiReactance[1]);
		sprintf_s(str,"%1.6f",c);
		if(m_PiCap1.GetCount()==16) m_PiCap1.AddString(str);
		if(index[1]==16) PiCap[1]=c;
	}
if(m_RadioSeries.GetCheck())
	if(PiReactance[2]<0)
	{
		c = -1/(omega*PiReactance[2]);
		sprintf_s(str,"%1.6f",c);
		if(m_PiCap2.GetCount()==16) m_PiCap2.AddString(str);
		if(index[2]==16) PiCap[2]=c;
	}

	RealizeCapacitors();
	display();

}

void CDialogPiDesign::display()
{
char buf[50];
	SetWindowText(title);
	//display Reactances
	sprintf_s(buf,"%1.2f",PiReactance[1]);
	SetDlgItemText(IDC_IN_REACTANCE,buf);
	sprintf_s(buf,"%1.2f",PiReactance[2]);
	SetDlgItemText(IDC_OUT_REACTANCE,buf);

	//display Inductances
	sprintf_s(buf,"%1.2f",PiInd[1]);
	SetDlgItemText(IDC_IN_INDUCTANCE,buf);
	sprintf_s(buf,"%1.2f",PiInd[2]);
	SetDlgItemText(IDC_OUT_INDUCTANCE,buf);

	//display Currents
	sprintf_s(buf,"%1.2f",PiCurrent[1]);
	SetDlgItemText(IDC_IN_CURRENT,buf);
	sprintf_s(buf,"%1.2f",PiCurrent[2]);
	SetDlgItemText(IDC_OUT_CURRENT,buf);
	
	if(m_RadioSeries.GetCheck()) //series case
	{
		SetDlgItemText(IDC_STATIC_CAP,"Current (Amps):");
		SetDlgItemText(IDC_STATIC_IND,"");
		SetDlgItemText(IDC_OUT_ICURRENT,"");
	}
	else //parallel case
	{
		SetDlgItemText(IDC_STATIC_CAP,"Capacitor Current (Amps):");
		SetDlgItemText(IDC_STATIC_IND,"Inductor Current (Amps):");
		sprintf_s(buf,"%1.2f",PiCurrent[3]);
		SetDlgItemText(IDC_OUT_ICURRENT,buf);
	}

	//display Voltages
	sprintf_s(buf,"%1.2f",PiVoltage[1]);
	SetDlgItemText(IDC_IN_VOLTAGE,buf);
	sprintf_s(buf,"%1.2f",PiVoltage[2]);
	SetDlgItemText(IDC_OUT_VOLTAGE,buf);
	
	//display Capacitances
	sprintf_s(buf,"%1.6f",PiCap[1]);
	SetDlgItemText(IDC_IN_CAP_R,buf);
	sprintf_s(buf,"%1.6f",PiCap[2]);
	SetDlgItemText(IDC_OUT_CAP_R,buf);

	//display static properties
	sprintf_s(buf,"%1.1f Ohms",fabs(rin));
	SetDlgItemText(IDC_RIN,buf);
	sprintf_s(buf,"%1.1f°",PiPhase);
	SetDlgItemText(IDC_PHASE,buf);
	sprintf_s(buf,"50.0 + j0.0 Ohms");
	SetDlgItemText(IDC_ZOUT,buf);
	sprintf_s(buf,"%1.1f W",Power);
	SetDlgItemText(IDC_POWER,buf);

	//set up list boxes
	m_PiCap1.SetCurSel(index[1]);
	m_PiCap2.SetCurSel(index[2]);

	if(CapIndex[1]==999)
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_INFLAG)->ShowWindow(SW_HIDE);

	if(CapIndex[2]==999)
		GetDlgItem(IDC_OUTFLAG)->ShowWindow(SW_SHOW);
	else
		GetDlgItem(IDC_OUTFLAG)->ShowWindow(SW_HIDE);
}

void CDialogPiDesign::OnInCap() 
{
CString str;
float f;
double omega = 8*atan(1.)*Frequency;
	//UpdateData(TRUE);
	
	GetDlgItemText(IDC_IN_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	PiCap[1] = f;
	delete(lpsz);

	if(str=="NO Cap")
		PiCap[1]=0;

	if(PiCap[1] == 0)
	{
		PiInd[1] = PiReactance[1]/omega;
		PiVoltage[1] = 0;
	}
	else if(m_PiCap1.GetCurSel()==16)
	{
		PiCap[1] = -1/(omega*PiReactance[1]);
		PiInd[1] = 0.0;
		PiVoltage[1] = 1/(omega*PiCap[1]) * PiCurrent[1];
	}
	else
	{
		PiInd[1] = (1/(omega*PiCap[1]) + PiReactance[1])/omega;
		PiVoltage[1] = 1/(omega*PiCap[1]) * PiCurrent[1];
	}
	if(PiInd[1]<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_PiCap1.SetCurSel(index[1]);
		OnInCap();
	}
	else
	{
		index[1]=m_PiCap1.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogPiDesign::OnOutCap() 
{
CString str;
float f;
double omega = 8*atan(1.)*Frequency;

	GetDlgItemText(IDC_OUT_CAP,str);
	LPTSTR lpsz = new TCHAR[str.GetLength()+1];
	strcpy_s(lpsz, str.GetLength()+1, str);
	sscanf_s(lpsz,"%f",&f);
	PiCap[2] = f;
	delete(lpsz);

	if(str=="NO Cap")
		PiCap[2]=0;

	if(m_RadioSeries.GetCheck())
	{
		if(PiCap[2] == 0)
		{
			PiInd[2] = PiReactance[2]/omega;
			PiVoltage[2] = 0;
		}
		else if(m_PiCap2.GetCurSel()==16)
		{
			PiCap[2] = -1/(omega*PiReactance[2]);
			PiInd[2] = 0.0;
			PiVoltage[2] = 1/(omega*PiCap[2]) * PiCurrent[2];
		}
		else
		{
			PiInd[2] = (1/(omega*PiCap[2]) + PiReactance[2])/omega;
			PiVoltage[2] = 1/(omega*PiCap[2]) * PiCurrent[2];
		}
	}
	else //parallel
	{
		if(PiCap[2] <= 0)
		{
			AfxMessageBox("Only Positive Capacitance allowed",MB_ICONWARNING);
			m_PiCap2.SetCurSel(index[2]);
			OnOutCap();
		}
		else
		{
			PiInd[2] = (1/(omega*PiCap[2] + 1/PiReactance[2]))/omega;
			PiCurrent[2] = sqrt(fabs(Power)*50)*omega*PiCap[2];
			PiCurrent[3] = sqrt(fabs(Power)*50)/(omega*PiInd[2]);
		}
	}//parallel

	if(PiInd[2]<-0.001)
	{
		AfxMessageBox("Negative Inductance not Allowed",MB_ICONWARNING);
		m_PiCap2.SetCurSel(index[2]);
		OnOutCap();
	}
	else
	{
		index[2]=m_PiCap2.GetCurSel();
		RealizeCapacitors();
		display();
	}
}

void CDialogPiDesign::RealizeCapacitors()
{
int i,j;
double omega = 8*atan(1.)*Frequency;
	for(j=1;j<=2;j++)
	{
		if(index[j]==16)
			CapIndex[j]=-1;
		else if(PiCap[j]!=0)
		{
			for(i=index[j];i<=120;i+=15) // this is mica caps for inleg
			{
				if(PiCurrent[j]*p_Phasor->getSafetyCurrent()<p_Phasor->m_ComponentList[i].getCurrent(Frequency))
				{
					PiCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
					CapIndex[j]=i;
					break;
				}
			}
			if(i>120)
			{
				for(i=120+index[j];i<=210;i+=15) //vacuum caps
				{
					if((1/(omega*p_Phasor->m_ComponentList[i].getCapacitance()) * PiCurrent[j])*p_Phasor->getSafetyVoltage()<p_Phasor->m_ComponentList[i].getVoltage())
					{
						PiCap[j]=p_Phasor->m_ComponentList[i].getCapacitance();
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

		if(m_RadioSeries.GetCheck() || j==1)
		{
			if(PiCap[j] == 0)
			{
				PiInd[j] = PiReactance[j]/omega;
				PiVoltage[j] = 0;
			}
			else if(index[j]==16)
			{
				PiInd[j] = 0.0;
				PiVoltage[j] = 1/(omega*PiCap[j]) * PiCurrent[j];
			}
			else
			{
				PiInd[j] = (1/(omega*PiCap[j]) + PiReactance[j])/omega;
				PiVoltage[j] = 1/(omega*PiCap[j]) * PiCurrent[j];
			}
		}
		else //do parallel case
		{
			PiInd[j] = (1/(omega*PiCap[j] + 1/PiReactance[j]))/omega;
			PiCurrent[j] = sqrt(fabs(Power)*50)*omega*PiCap[j];
			PiCurrent[3] = sqrt(fabs(Power)*50)/(omega*PiInd[2]);
		}
	}
}

void CDialogPiDesign::RealizeInductors()
{
int i,j;
double omega=2*4*atan(1.)*Frequency;

	for(i=1;i<=2;i++)
		IndIndex[i]=-1;
	for(j=1;j<=2;j++)
	{
		if(p_Phasor->getDatabase()==2) //pick one from Kintronics/Harris
		{
			if(index[j]==16)
				IndIndex[j]=0;
			else
				for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>PiInd[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>PiCurrent[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
		else if (p_Phasor->getDatabase()==3) //pick from Phasetek
		{
			if(index[j]==16)
				IndIndex[j]=0;
			else
				for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>PiInd[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>PiCurrent[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
		else //pick from LBA
		{
			if(index[j]==16)
				IndIndex[j]=0;
			else
				for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inleg inductor
				{
					if(p_Phasor->m_ComponentList[i].Inductance>PiInd[j]*1.7 &&
						p_Phasor->m_ComponentList[i].Current[1][1]>PiCurrent[j]*p_Phasor->getSafetyCurrent())
					{
						IndIndex[j]=i;
						break;
					}
				}
		}
		if(IndIndex[j]==-1)
			IndIndex[j]=999;
	}
}

void CDialogPiDesign::OnOK() 
{
	OnInCap();//this makes sure everything has been realized to correct values.
	OnOutCap();
	RealizeInductors();
	for(int i=1;i<=2;i++)
	{
        if(CapIndex[i]==999 || CapIndex[i]==-1)
            p_Phasor->PushUnrealized(PiCap[i],-1,PiCurrent[i],PiVoltage[i]);
		p_Phasor->Push(CapIndex[i]);
        if(IndIndex[i]==999)
            p_Phasor->PushUnrealized(-1,PiInd[i],PiCurrent[i],-1);
		p_Phasor->Push(IndIndex[i]);
	}
	
	CDialog::OnOK();
}

void CDialogPiDesign::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas9oha.htm", HH_DISPLAY_TOPIC, 0);
}

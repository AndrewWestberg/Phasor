// DialogCommonTeeDesign.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "cmplx.h"
#include "DialogCommonTeeDesign.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDialogCommonTeeDesign, CDialog)
	//{{AFX_MSG_MAP(CDialogCommonTeeDesign)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDPREV, OnPrev)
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
	//display Reactances
	sprintf(buf,"%1.2f |||||",TeeReactance[1]);
	SetDlgItemText(IDC_IN_REACTANCE,buf);
	sprintf(buf,"%1.2f",TeeReactance[2]);
	SetDlgItemText(IDC_SHUNT_REACTANCE,buf);
	sprintf(buf,"%1.2f",TeeReactance[3]);
	SetDlgItemText(IDC_OUT_REACTANCE,buf);

	//display Inductances
	sprintf(buf,"%1.2f",TeeInd[1]);
	SetDlgItemText(IDC_IN_INDUCTANCE,buf);
	sprintf(buf,"%1.2f",TeeInd[2]);
	SetDlgItemText(IDC_SHUNT_INDUCTANCE,buf);
	sprintf(buf,"%1.2f",TeeInd[3]);
	SetDlgItemText(IDC_OUT_INDUCTANCE,buf);

	//display Currents
	sprintf(buf,"%1.2f",TeeCurrent[1]);
	SetDlgItemText(IDC_IN_CURRENT,buf);
	sprintf(buf,"%1.2f",TeeCurrent[2]);
	SetDlgItemText(IDC_SHUNT_CURRENT,buf);
	sprintf(buf,"%1.2f",TeeCurrent[3]);
	SetDlgItemText(IDC_OUT_CURRENT,buf);

	//display Voltages
	sprintf(buf,"%1.2f",TeeVoltage[1]);
	SetDlgItemText(IDC_IN_VOLTAGE,buf);
	sprintf(buf,"%1.2f",TeeVoltage[2]);
	SetDlgItemText(IDC_SHUNT_VOLTAGE,buf);
	sprintf(buf,"%1.2f",TeeVoltage[3]);
	SetDlgItemText(IDC_OUT_VOLTAGE,buf);
	
	//display Capacitances
	sprintf(buf,"%1.6f",TeeCap[1]);
	SetDlgItemText(IDC_IN_CAP,buf);
	sprintf(buf,"%1.6f",TeeCap[2]);
	SetDlgItemText(IDC_SHUNT_CAP,buf);
	sprintf(buf,"%1.6f",TeeCap[3]);
	SetDlgItemText(IDC_OUT_CAP,buf);
}

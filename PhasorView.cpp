// PhasorView.cpp : implementation of the CPhasorView class
//

#include "stdafx.h"
#include "Phasor.h"
#include <afxdlgs.h>
#include "PhasorDoc.h"
#include "PhasorView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CPhasorView

IMPLEMENT_DYNCREATE(CPhasorView, CZoomView)

BEGIN_MESSAGE_MAP(CPhasorView, CZoomView)
	//{{AFX_MSG_MAP(CPhasorView)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_SAVE_METAFILE, OnSaveMetafile)
	ON_COMMAND(ID_VIEW_ZOOMIN, OnViewZoomin)
	ON_COMMAND(ID_VIEW_ZOOMOUT, OnViewZoomout)
	ON_UPDATE_COMMAND_UI(ID_VIEW_ZOOMIN, OnUpdateViewZoomin)
	ON_UPDATE_COMMAND_UI(ID_VIEW_ZOOMOUT, OnUpdateViewZoomout)
	ON_COMMAND(ID_VIEW_ZOOMFULL, OnViewZoomfull)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CZoomView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CZoomView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CZoomView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPhasorView construction/destruction

CPhasorView::CPhasorView()
{
	black=RGB(0,0,0);
	red=RGB(255,0,0);
	green=RGB(0,255,0);
	blue=RGB(0,0,255);
	grey=RGB(150,150,150);
	blackPen = new CPen;
	thinblackPen = new CPen;
	redPen = new CPen;
	greenPen= new CPen;
	bluePen=new CPen;
	greyPen=new CPen;
	blackdottedPen=new CPen;
	myFont=new CFont;
	labelFont=new CFont;
	blackBrush = new CBrush;
	whiteBrush = new CBrush;
	blackPen->CreatePen(PS_SOLID, 2, black);
	thinblackPen->CreatePen(PS_SOLID,0,black);
	redPen->CreatePen(PS_SOLID, 2, red);
	greenPen->CreatePen(PS_SOLID, 2, green);
	bluePen->CreatePen(PS_SOLID, 2, blue);
	greyPen->CreatePen(PS_SOLID, 2, grey);
	blackdottedPen->CreatePen(PS_DASH,0,black);
	myFont->CreatePointFont(100, "Courier New");
	labelFont->CreatePointFont(160, "Courier New");
	blackBrush->CreateSolidBrush(black);
	whiteBrush->CreateSolidBrush(RGB(255,255,255));
	height=0;
	maxpages=1000;
	maxX=900;
	xpages=1;
}

CPhasorView::~CPhasorView()
{
	delete(blackPen);
	delete(thinblackPen);
	delete(redPen);
	delete(greenPen);
	delete(bluePen);
	delete(greyPen);
	delete(myFont);
	delete(labelFont);
	delete(blackdottedPen);
	delete(blackBrush);
	delete(whiteBrush);
//	if(hData)
//		delete(hData);
}

BOOL CPhasorView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CZoomView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CPhasorView drawing

void CPhasorView::OnDraw(CDC* pDC)
{ 
	CPhasorDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	y=-500;
	CSize sizeTotal;

	CFont *pOldFont;
//	pDC->SetROP2(/*R2_COPYPEN*/R2_NOT);

	Graphics g(pDC->m_hDC);
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetPageUnit(UnitPixel);

	pOldFont=pDC->SelectObject(myFont); //select font;
	switch(pDoc->m_currentView)
	{
	case 2:
		if(pDoc->PhasorCompleted)
			DrawView2(pDoc,g);
		break;
	case 3:
		if(pDoc->PhasorCompleted)
			DrawView3(pDoc,g);
		break;
	case 4:
		if(pDoc->PhasorCompleted)
			DrawView4(pDoc,g);
		break;
	case 5:
		if(pDoc->PhasorCompleted)
			DrawView5(pDoc,pDC);
		break;
	default:
		break;
	}//end switch
	pDC->SelectObject(pOldFont);
	// TODO: add draw code for native data here
	if(!pDC->IsPrinting())
		viewy=y;
	sizeTotal.cx = maxX+600;
	sizeTotal.cy = -y+100;
	if(m_totalLog.cx != sizeTotal.cx || m_totalLog.cy != sizeTotal.cy) {
		SetZoomSizes(sizeTotal);
	}
}

void CPhasorView::OnInitialUpdate()
{
	SetZoomSizes(CSize(4000, 4000));

	CZoomView::OnInitialUpdate();
}

/////////////////////////////////////////////////////////////////////////////
// CPhasorView printing

BOOL CPhasorView::OnPreparePrinting(CPrintInfo* pInfo)
{
	//disable dlg box stuff here
	if(pInfo->m_bPreview)
		pInfo->m_nNumPreviewPages=1;
	return DoPreparePrinting(pInfo);
		//this opens the print dlg box
}

void CPhasorView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{

}

void CPhasorView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CPhasorView diagnostics

#ifdef _DEBUG
void CPhasorView::AssertValid() const
{
	CZoomView::AssertValid();
}

void CPhasorView::Dump(CDumpContext& dc) const
{
	CZoomView::Dump(dc);
}

CPhasorDoc* CPhasorView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CPhasorDoc)));
	return (CPhasorDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPhasorView message handlers


void CPhasorView::DrawView2(CPhasorDoc *pDoc, Graphics &g)
{
int j,direction;
wchar_t str[200];
	
	Font f(L"Arial Unicode MS", 14, FontStyleRegular, g.GetPageUnit());
	StringFormat format;
	format.SetAlignment(StringAlignmentFar);

	g.ScaleTransform(1.0f, -1.0f);
	g.DrawString(L"Carrier Pattern <RED>", 21, &f, PointF(225.0f,30.0f), &format, &SolidBrush(Color::Red));
	swprintf_s(str,200,L"-%d KHz Pattern <GREEN>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 10.0f), &format, &SolidBrush(Color::Green));
	swprintf_s(str,200,L"+%d KHz Pattern <BLUE>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 50.0f), &format, &SolidBrush(Color::Blue));

	Pen grayPen(Color::Gray, 1.0f);
	Pen blackPen(Color::Black, 1.0f);
	g.DrawEllipse(&grayPen, RectF(120,40,440,440));
	g.DrawEllipse(&grayPen, RectF(164,84,352,352));
	g.DrawEllipse(&grayPen, RectF(208,128,264,264));
	g.DrawEllipse(&grayPen, RectF(252,172,176,176));
	g.DrawEllipse(&grayPen, RectF(296,216,88,88));
	g.DrawEllipse(&blackPen, RectF(338,258,4,4));
	for(j=1;j<=3;j++)
	{
		PointF points[360];
		for(direction=1;direction<=360;direction++)
		{
			points[direction-1].X = pDoc->m_Phasor.xval[1][j][direction];
			points[direction-1].Y = -pDoc->m_Phasor.yval[1][j][direction];
		}//direction loop
		if(j==1)
			g.DrawClosedCurve(&Pen(Color::Green), points, 360);
		else if(j==2)
			g.DrawClosedCurve(&Pen(Color::Red), points, 360);
		else
			g.DrawClosedCurve(&Pen(Color::Blue), points, 360);
	}//j loop
	maxX=0;
	y=-390;
}

void CPhasorView::DrawView3(CPhasorDoc *pDoc, Graphics &g)
{
int j,direction;
wchar_t str[200];
	
	Font f(L"Arial Unicode MS", 14, FontStyleRegular, g.GetPageUnit());
	StringFormat format;
	format.SetAlignment(StringAlignmentFar);

	g.ScaleTransform(1.0f, -1.0f);
	g.DrawString(L"Carrier Pattern <RED>", 21, &f, PointF(225.0f,30.0f), &format, &SolidBrush(Color::Red));
	swprintf_s(str,200,L"-%d KHz Pattern <GREEN>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 10.0f), &format, &SolidBrush(Color::Green));
	swprintf_s(str,200,L"+%d KHz Pattern <BLUE>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 50.0f), &format, &SolidBrush(Color::Blue));

	Pen grayPen(Color::Gray, 1.0f);
	Pen blackPen(Color::Black, 1.0f);
	g.DrawEllipse(&grayPen, RectF(120,40,440,440));
	g.DrawEllipse(&grayPen, RectF(164,84,352,352));
	g.DrawEllipse(&grayPen, RectF(208,128,264,264));
	g.DrawEllipse(&grayPen, RectF(252,172,176,176));
	g.DrawEllipse(&grayPen, RectF(296,216,88,88));
	g.DrawEllipse(&blackPen, RectF(338,258,4,4));
	for(j=1;j<=3;j++)
	{
		PointF points[360];
		for(direction=1;direction<=360;direction++)
		{
			points[direction-1].X = pDoc->m_Phasor.xval[2][j][direction];
			points[direction-1].Y = -pDoc->m_Phasor.yval[2][j][direction];
		}//direction loop
		if(j==1)
			g.DrawClosedCurve(&Pen(Color::Green), points, 360);
		else if(j==2)
			g.DrawClosedCurve(&Pen(Color::Red), points, 360);
		else
			g.DrawClosedCurve(&Pen(Color::Blue), points, 360);
	}//j loop
	maxX=0;
	y=-390;
}

void CPhasorView::DrawView4(CPhasorDoc *pDoc, Graphics &g)
{
int j,direction;
wchar_t str[200];
	
	Font f(L"Arial Unicode MS", 14, FontStyleRegular, g.GetPageUnit());
	StringFormat format;
	format.SetAlignment(StringAlignmentFar);

	g.ScaleTransform(1.0f, -1.0f);
	g.DrawString(L"Carrier Pattern <RED>", 21, &f, PointF(225.0f,30.0f), &format, &SolidBrush(Color::Red));
	swprintf_s(str,200,L"-%d KHz Pattern <GREEN>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 10.0f), &format, &SolidBrush(Color::Green));
	swprintf_s(str,200,L"+%d KHz Pattern <BLUE>",Round(5*(pDoc->m_Phasor.AnalysisFrequency+1)));
	g.DrawString(str, wcslen(str), &f, PointF(225.0f, 50.0f), &format, &SolidBrush(Color::Blue));

	Pen grayPen(Color::Gray, 1.0f);
	Pen blackPen(Color::Black, 1.0f);
	g.DrawEllipse(&grayPen, RectF(120,40,440,440));
	g.DrawEllipse(&grayPen, RectF(164,84,352,352));
	g.DrawEllipse(&grayPen, RectF(208,128,264,264));
	g.DrawEllipse(&grayPen, RectF(252,172,176,176));
	g.DrawEllipse(&grayPen, RectF(296,216,88,88));
	g.DrawEllipse(&blackPen, RectF(338,258,4,4));
	for(j=1;j<=3;j++)
	{
		PointF points[360];
		for(direction=1;direction<=360;direction++)
		{
			points[direction-1].X = pDoc->m_Phasor.xval[3][j][direction];
			points[direction-1].Y = -pDoc->m_Phasor.yval[3][j][direction];
		}//direction loop
		if(j==1)
			g.DrawClosedCurve(&Pen(Color::Green), points, 360);
		else if(j==2)
			g.DrawClosedCurve(&Pen(Color::Red), points, 360);
		else
			g.DrawClosedCurve(&Pen(Color::Blue), points, 360);
	}//j loop
	maxX=0;
	y=-390;
}

void CPhasorView::DrawView5(CPhasorDoc *pDoc, CDC *pDC)
{
int t;
	getJ(label,TRUE);//initial parts counters
	getK(label,TRUE);
	getL(label,TRUE);
	getC(label,0,TRUE);
	aflag=bflag=FALSE;

	part = 0; //set partlist pointer to beginning
	pDC->SelectObject(thinblackPen);

	//draw flag info
	pDC->MoveTo(100, -100);
	Flag(pDC,1);
	OutT(pDC,150,-100,"Denotes Front Panel Control");

	pDC->MoveTo(70,-200);//starting point
	if(pDoc->m_Phasor.m_MainAux)
	{
		MainAux(pDC, getK(label));
	}
	else
	{
		pDC->Ellipse(65,-195,75,-205);
		pDC->MoveTo(75,-200);
		pDC->LineTo(160,-200);
	}
	if(pDoc->m_Phasor.m_CommonPointBridge)
	{
		pDC->LineTo(180,-200);
		pDC->SelectObject(whiteBrush);
		pDC->Rectangle(180,-180,235,-220);
		OutT(pDC,192,-190,"CPB");
		pDC->MoveTo(235,-200);
	}
	else
	{
		pDC->LineTo(235,-200);
	}
	if(pDoc->m_Phasor.m_Metering==1)
		DeltaMeter(pDC,getM(label,1));
	else
		pDC->LineTo(285,-200);
	if(pDoc->m_Phasor.m_CommonPoint==TRUE)
	{
		TestJack(pDC, getJ(label));
		pDC->LineTo(365,-200);
	}
	else
		pDC->LineTo(365,-200);

	if(pDoc->m_Phasor.Modes==2)
	{
		SwitchR(pDC,getK(label),pDoc->m_Phasor.ModeName[2]);
//		pDC->LineTo(370,-200);
	}

	if(pDoc->m_Phasor.Modes==3)
	{
		SwitchR(pDC,getK(label),pDoc->m_Phasor.ModeName[3]);
		pDC->LineTo(475,-200);
		SwitchR(pDC,getK(label),pDoc->m_Phasor.ModeName[2]);
//		pDC->LineTo(470,-200);
	}
	pDC->LineTo(585,-200);
	if(!pDoc->m_Phasor.SingleTower[1])
	{
		CPTee(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
			pDoc->m_Phasor.PartsList[part+2],pDoc->m_Phasor.PartsList[part+3],pDoc->m_Phasor.PartsList[part+4],
			pDoc->m_Phasor.PartsList[part+5],pDoc->m_Phasor.CPTeePhase[1]);
		if(pDoc->m_Phasor.m_CommonPointTee)
			TestJack(pDC, getJ(label));//put test jack after cptee
		part+=6;
	}
	pDC->LineTo(925,-200);
	homeX = pDC->GetCurrentPosition().x;
	homeY = pDC->GetCurrentPosition().y;
	CFont *pOldFont;
	pOldFont=pDC->SelectObject(labelFont); //select font;
	OutS(pDC,homeX-50,homeY+80,pDoc->m_Phasor.Call + " " +pDoc->m_Phasor.ModeName[1]);
	pDC->SelectObject(pOldFont);
	for(int m = 1; m <= pDoc->m_Phasor.Modes; m++)
	{
		t = 1;
		for(int n = 1; n <= pDoc->m_Phasor.Towers; n++)
		{
			if(MoreTowers(pDoc,m,n) && pDoc->m_Phasor.FieldRatio[m][n]!=0)
				Node(pDC);
			DrawTower(pDC,pDoc,m,n);
			if(pDoc->m_Phasor.Towers > n && MoreTowers(pDoc,m,n))
			{
				if(pDoc->m_Phasor.FieldRatio[m][n+1] != 0)
				{
					pDC->MoveTo(homeX,homeY-350*(t-1));
					pDC->LineTo(homeX,homeY-350*t);
					t++;
				}
			}
			else if(pDoc->m_Phasor.Towers == n && pDoc->m_Phasor.Modes > m)
			{
				pDC->MoveTo(homeX,homeY-350*t);
				homeX = pDC->GetCurrentPosition().x;
				homeY = pDC->GetCurrentPosition().y;
				pOldFont=pDC->SelectObject(labelFont); //select font;
				OutS(pDC,homeX-50,homeY+80,pDoc->m_Phasor.Call + " " +pDoc->m_Phasor.ModeName[m+1]);
				pDC->SelectObject(pOldFont);
			}
			y = pDC->GetCurrentPosition().y - 200;
		}
	}
}

void CPhasorView::OutT(CDC * pDC, int x, int y, char *s)
{
	pDC->TextOut(x,y,s);
}

void CPhasorView::OutS(CDC *pDC, int x, int y, CString &s)
{
	pDC->TextOut(x,y,s);
}

void CPhasorView::OutI(CDC *pDC, int x, int y,int i)
{
char s[15];
	sprintf_s(s,"%d",i);
	pDC->TextOut(x,y,s);
}
void CPhasorView::OutD(CDC *pDC, int x, int y, double d,BOOL Cap)
{
char s[15];
	if(!Cap)
		sprintf_s(s,"%1.4f",d);
	else
		sprintf_s(s,"%1.6f",d);
	pDC->TextOut(x,y,s);
}

void CPhasorView::OutD(CDC *pDC, int x, int y, double d, double d1, BOOL Cap)
{
char s[30];
	if(!Cap)
		sprintf_s(s,"%1.4f/%1.4f",d,d1);
	else
		sprintf_s(s,"%1.6f%1.6f",d,d1);
	pDC->TextOut(x,y,s);
}

void CPhasorView::OutC(CDC *pDC, int x, int y, Cmplx &c)
{
char s[30];
	c.getstring(s, 30);
	pDC->TextOut(x,y,s);
}

void CPhasorView::OutCs(CDC *pDC, int x, int y, Cmplx &c)
{
char s[30];
	sprintf_s(s, 30, "(%1.6f,%1.6f)", c.getre(), c.getim());
	pDC->TextOut(x,y,s);
}

void CPhasorView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
static int newYvalue;
	//set viewport of the device context depending on which page is printed
	if(pDC->IsPrinting())
	{
		height=pInfo->m_rectDraw.Height();
		width =pInfo->m_rectDraw.Width();
		switch(pDoc->m_currentView)
		{
/*		case 1:
				pDC->SetWindowOrg(0,pInfo->m_rectDraw.Height()*(pInfo->m_nCurPage-1));
		break;

		case 2:

        break;

		case 3:

		break;

		case 4:

		break;*/
		
		case 5:
			if((pInfo->m_nCurPage-1) % xpages == 0)
			{
				pDC->SetWindowOrg(0, pInfo->m_rectDraw.Height()*((pInfo->m_nCurPage-1)/xpages));
				newYvalue=pInfo->m_rectDraw.Height()*((pInfo->m_nCurPage-1)/xpages);
			}
			else if(pInfo->m_nCurPage % xpages > 0)
			{
				pDC->SetWindowOrg(pInfo->m_rectDraw.Width()*((pInfo->m_nCurPage % xpages)-1), 
					newYvalue);
			}
			else
			{
				pDC->SetWindowOrg(pInfo->m_rectDraw.Width()*(xpages-1),newYvalue);
			}

		break;
		
/*		case 6:
				pDC->SetWindowOrg(0,pInfo->m_rectDraw.Height()*(pInfo->m_nCurPage-1));
		break;*/
		}
		CZoomView::OnPrepareDC(pDC, pInfo);
		if(int(pInfo->m_nCurPage)>maxpages)
			pInfo->m_bContinuePrinting=FALSE;//stop printing 
	}
	else
	{
		CZoomView::OnPrepareDC(pDC, pInfo);
	}
}

void CPhasorView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);

	switch(pDoc->m_currentView)
	{
	case 1:
		height=pInfo->m_rectDraw.Height();
		maxpages = int(viewy/height) + 2;
	break;
	case 2:
	case 3:
	case 4:
		maxpages=1;
	break;
	case 5:
		height=pInfo->m_rectDraw.Height();
		width =pInfo->m_rectDraw.Width();
		xpages = (maxX % width == 0) ? int(maxX/width) : int(maxX/width) + 1;
		ypages = (viewy% height== 0) ? int(viewy/height) : int(viewy/height) + 1;
		maxpages = xpages*ypages;
	break;
    case 6:
		height=pInfo->m_rectDraw.Height();
		maxpages = int(viewy/height) + 2;
	break;
	}
	pInfo->SetMaxPage(maxpages);
	CZoomView::OnPrint(pDC, pInfo);
}

void CPhasorView::DeltaMeter(CDC * pDC,CString &label)
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
	pDC->SelectObject(whiteBrush);
	pDC->Arc(x+10,y-5,x+20,y+5,x+20,y-1,x+10,y-1);
	pDC->Arc(x+20,y-5,x+30,y+5,x+30,y-1,x+20,y-1);
	pDC->Arc(x+30,y-5,x+40,y+5,x+40,y-1,x+30,y-1);
	pDC->Ellipse(x+20,y-20,x+30,y-30);
	pDC->LineTo(x+10,y);
	pDC->LineTo(x+10,y-25);
	pDC->LineTo(x+20,y-25);
	pDC->MoveTo(x+30,y-25);
	pDC->LineTo(x+40,y-25);
	pDC->LineTo(x+40,y-15);
	pDC->MoveTo(x+35,y-15);
	pDC->LineTo(x+45,y-15);
	pDC->MoveTo(x+40,y-15);
	pDC->LineTo(x+35,y-10);
	pDC->LineTo(x+45,y-10);
	pDC->LineTo(x+40,y-15);
	pDC->MoveTo(x+40,y-10);
	pDC->LineTo(x+40,y);
	pDC->LineTo(x+10,y);
	pDC->MoveTo(x+40,y);
	pDC->LineTo(x+50,y);
	OutS(pDC,x+10,y+25,label);
}

void CPhasorView::TCT(CDC *pDC)
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
	pDC->SelectObject(whiteBrush);
	pDC->Arc(x+10,y-5,x+20,y+5,x+20,y-1,x+10,y-1);
	pDC->Arc(x+20,y-5,x+30,y+5,x+30,y-1,x+20,y-1);
	pDC->Arc(x+30,y-5,x+40,y+5,x+40,y-1,x+30,y-1);
	pDC->LineTo(x+50,y);
	pDC->MoveTo(x+10,y);
	pDC->LineTo(x+10,y-20);
	pDC->Ellipse(x+5,y-20,x+15,y-30);
	pDC->MoveTo(x+40,y);
	pDC->LineTo(x+40,y-20);
	pDC->Ellipse(x+35,y-20,x+45,y-30);
	OutT(pDC,x+10,y+25,"TCT");
	pDC->MoveTo(x+50,y);
}

void CPhasorView::TestJack(CDC * pDC, CString &label)
{
	//width = 40
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
	pDC->LineTo(x+10,y);
	pDC->LineTo(x+5,y+5);
	pDC->MoveTo(x+15,y+5);
	pDC->LineTo(x+10,y);
	pDC->MoveTo(x+5,y+10);
	pDC->LineTo(x+10,y+5);
	pDC->LineTo(x+15,y+10);
	pDC->MoveTo(x+10,y+5);
	pDC->LineTo(x+10,y+20);
	pDC->LineTo(x+30,y+20);
	pDC->LineTo(x+30,y+5);
	pDC->MoveTo(x+25,y+10);
	pDC->LineTo(x+30,y+5);
	pDC->LineTo(x+35,y+10);
	pDC->MoveTo(x+25,y+5);
	pDC->LineTo(x+30,y);
	pDC->LineTo(x+35,y+5);
	pDC->MoveTo(x+30,y);
	pDC->LineTo(x+40,y);
	OutS(pDC,x+15,y+40,label);
}

CString & CPhasorView::getJ(CString &label, BOOL flag)
{
static int i=0;
char str[5];
	if(flag)
		i=0;
	sprintf_s(str,5,"J%d",i);
	i++;
	label=str;
	return label;
}

CString & CPhasorView::getK(CString &label, BOOL flag)
{
static int i=0;
char str[5];
	if(flag)
		i=0;
	sprintf_s(str,5,"K%d",i);
	i++;
	label=str;
	return label;
}

CString & CPhasorView::getL(CString &label, BOOL flag)
{
static int i=0;
char str[5];
	if(flag)
		i=0;
	sprintf_s(str,5,"L%d",i);
	i++;
	label=str;
	return label;
}

CString & CPhasorView::getC(CString &label, int x, BOOL resetflag,BOOL incflag)
{
static int i=0;
char str[5];
	if(resetflag)
		i=0;
	switch(x)
	{
	case 0:
		sprintf_s(str,5,"C%d",i);
		break;
	case 1:
		sprintf_s(str,5,"C%dA",i);
		break;
	case 2:
		sprintf_s(str,5,"C%dB",i);
		break;
	case 3:
		sprintf_s(str,5,"C%dC",i);
		break;
	}
	if(incflag) i++;
	label=str;
	return label;
}

void CPhasorView::TowerCoil(CDC *pDC, char *label, CString& klabel, CString &modename) //right sided switch with arrow on right side
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
	pDC->LineTo(x+10,y);
	Node(pDC);
	pDC->MoveTo(x,y-8);
	pDC->LineTo(x+50,y-8);
	pDC->MoveTo(x+40,y);
	Node(pDC);
	pDC->LineTo(x+70,y);
	Node(pDC);
	pDC->LineTo(x+70,y-30);
	pDC->LineTo(x+40,y-30);
	Node(pDC);
	pDC->MoveTo(x+10,y-30);
	Node(pDC);
    VertInd(pDC,CString(label));
	pDC->MoveTo(x+30,y-90);
    Ground(pDC);
	pDC->MoveTo(x+30,y-90);
	pDC->LineTo(x+30,y-60);
	Arrow(pDC,x+30,y-60,x+15,y-60);
	OutS(pDC,x+20,y+25,klabel);
	OutS(pDC,x+20,y-35,modename);
	pDC->MoveTo(x+70,y);
}

void CPhasorView::SwitchR(CDC *pDC, CString &label, CString &modename) //right sided switch with arrow on right side
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;

	pDC->LineTo(x+10,y);
	Node(pDC);
	pDC->LineTo(x+40,y);
	Node(pDC);
	pDC->MoveTo(x+10,y);
	pDC->LineTo(x+10,y-30);
	pDC->LineTo(x+40,y-30);
	Node(pDC);
	pDC->MoveTo(x+30,y-8);
	pDC->LineTo(x+80,y-8);
	pDC->MoveTo(x+70,y-30);
	Node(pDC);
	Arrow(pDC,x+70,y-30,x+70,y-60);
	pDC->MoveTo(x+70,y);
	Node(pDC);
	OutS(pDC,x+50,y+25,label);
	OutT(pDC,x+60,y-70,"To");
	OutS(pDC,x+50,y-85,modename);
}

void CPhasorView::SwitchL(CDC *pDC, CString &label, CString &modename) 
//left sided switch with arrow on right side
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;

	pDC->LineTo(x+10,y);
	Node(pDC);
	pDC->MoveTo(x,y-8);
	pDC->LineTo(x+50,y-8);
	pDC->MoveTo(x+40,y);
	Node(pDC);
	pDC->LineTo(x+70,y);
	Node(pDC);
	pDC->LineTo(x+70,y-30);
	pDC->LineTo(x+40,y-30);
	Node(pDC);
	pDC->MoveTo(x+10,y-30);
	Node(pDC);
	Arrow(pDC,x+10,y-30,x+10,y-60);
	pDC->MoveTo(x+70,y);
	OutS(pDC,x+20,y+25,label);
	OutT(pDC,x,y-70,"To");
	OutS(pDC,x-10,y-85,modename);
}

void CPhasorView::Node(CDC *pDC)
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
	pDC->SelectObject(blackBrush);
	pDC->Ellipse(x-5,y+5,x+5,y-5);
}

void CPhasorView::Cap(CDC *pDC,CString &l,BOOL variable)//draws a horizontal capacitor
{ // width == 25
CPoint p=pDC->GetCurrentPosition();
int x,y;
	x=p.x;y=p.y;
	pDC->MoveTo(x, y);
	pDC->LineTo(x+10,y);
	pDC->MoveTo(x+10,y+9);
	pDC->LineTo(x+10,y-9);
	pDC->MoveTo(x+15,y);
	pDC->LineTo(x+25,y);
	pDC->Arc(x+15,y+20,x+75,y-20,x+15,y+10,x+15,y-11);
	if(variable)
	{
		pDC->MoveTo(x-2,y-15);
		pDC->LineTo(x+28,y+15);
		pDC->LineTo(x+23,y+15);
		pDC->MoveTo(x+28,y+15);
		pDC->LineTo(x+28,y+10);
		pDC->MoveTo(x-30,y-10);
		Flag(pDC,1);
		pDC->MoveTo(x+25,y);
	}
	OutS(pDC,x+5,y+30,l);
}

void CPhasorView::Ind(CDC *pDC,CString &l,BOOL variableflag)//draws a horizontal inductor
{ //width == 60
CPoint p=pDC->GetCurrentPosition();
int x,y;
	x=p.x;y=p.y;
	pDC->MoveTo(x, y);
	pDC->LineTo(x+10,y);
	pDC->Arc(x+10,y-5,x+20,y+5,x+20,y,x+10,y-1);
	pDC->Arc(x+20,y-5,x+30,y+5,x+30,y,x+20,y-1);
	pDC->Arc(x+30,y-5,x+40,y+5,x+40,y,x+30,y-1);
	pDC->Arc(x+40,y-5,x+50,y+5,x+50,y,x+40,y-1);
	pDC->MoveTo(x+50,y);
	pDC->LineTo(x+60,y);
	if(variableflag)
	{
		pDC->MoveTo(x+10,y-20);
		pDC->LineTo(x+50,y+20);
		pDC->LineTo(x+45,y+20);
		pDC->MoveTo(x+50,y+20);
		pDC->LineTo(x+50,y+15);
		pDC->MoveTo(x,y-20);
		Flag(pDC,1);
		pDC->MoveTo(x+60,y);
		OutS(pDC,x+5,y+30,l);
	}
	else
		OutS(pDC,x+25,y-10,l);
}

void CPhasorView::Ground(CDC *pDC)
{ // height == 20
CPoint p=pDC->GetCurrentPosition();
int x,y;
	x=p.x;y=p.y;
	pDC->MoveTo(x,y);
	pDC->LineTo(x,y-10);
	pDC->MoveTo(x-10,y-10);
	pDC->LineTo(x+10,y-10);
	pDC->MoveTo(x-5,y-15);
	pDC->LineTo(x+5,y-15);
	pDC->MoveTo(x-2,y-20);
	pDC->LineTo(x+2,y-20);
}

void CPhasorView::VertCap(CDC *pDC,CString &l,BOOL variable)
{ //height == 25 pixels
CPoint p=pDC->GetCurrentPosition();
int x,y;

	x=p.x;y=p.y;
	pDC->MoveTo(x,y);
	pDC->LineTo(x,y-10);
	pDC->MoveTo(x-10,y-10);
	pDC->LineTo(x+10,y-10);
	pDC->MoveTo(x,y-15);
	pDC->LineTo(x,y-25);
	pDC->Arc(x-20,y-15,x+20,y-50,x+12,y-13,x-12,y-13);
	OutS(pDC,x-40,y-5,l);
	if(variable)
	{
		pDC->MoveTo(x-15,y-28);
		pDC->LineTo(x+15,y+2);
		pDC->LineTo(x+10,y+2);
		pDC->MoveTo(x+15,y+2);
		pDC->LineTo(x+15,y-3);
		pDC->MoveTo(x+15,y-10);
		Flag(pDC,1);
		pDC->MoveTo(x,y-25);
	}
}

void CPhasorView::VertInd(CDC *pDC,CString &l,BOOL variableflag)
{
CPoint p=pDC->GetCurrentPosition();
int x,y;
	
	x=p.x;y=p.y;
	pDC->MoveTo(x,y);
	pDC->LineTo(x,y-11);
	pDC->Arc(x-5,y-10,x+5,y-20,x,y-20,x,y-10);
	pDC->Arc(x-5,y-20,x+5,y-30,x,y-30,x,y-20);
	pDC->Arc(x-5,y-30,x+5,y-40,x,y-40,x,y-30);
	pDC->Arc(x-5,y-40,x+5,y-50,x,y-50,x,y-40);
	pDC->MoveTo(x,y-50);
	pDC->LineTo(x,y-60);
	if(variableflag)
	{
		pDC->MoveTo(x-20,y-50);
		pDC->LineTo(x+20,y-10);
		pDC->LineTo(x+15,y-10);
		pDC->MoveTo(x+20,y-10);
		pDC->LineTo(x+20,y-15);
		pDC->MoveTo(x-40,y-25);
		Flag(pDC,1);
		pDC->MoveTo(x,y-60);
		OutS(pDC,x+15,y-25,l);
	}
	else
		OutS(pDC,x-35,y-20,l);
}


void CPhasorView::Arrow(CDC *pDC, int x1, int y1, int x2, int y2)
{
	pDC->MoveTo(x1,y1);
	pDC->LineTo(x2,y2);
	if(x1==x2 && y2>y1) //draw up arrow
	{
		pDC->LineTo(x2-2,y2-5);
		pDC->MoveTo(x2,y2);
		pDC->LineTo(x2+2,y2-5);
	}
	else if(x1==x2 && y1>y2) //draw down arrow
	{
		pDC->LineTo(x2-2,y2+5);
		pDC->MoveTo(x2,y2);
		pDC->LineTo(x2+2,y2+5);
	}
	else if(y1==y2 && x1<x2) //draw right arrow
	{
		pDC->LineTo(x2-5,y2+2);
		pDC->MoveTo(x2,y2);
		pDC->LineTo(x2-5,y2-2);
	}
	else if(y1==y2 && x2<x1) //draw left arrow
	{
		pDC->LineTo(x2+5,y2+2);
		pDC->MoveTo(x2,y2);
		pDC->LineTo(x2+5,y2-2);
	}
	pDC->MoveTo(x2,y2);//move to the end of the arrow
}

void CPhasorView::Flag(CDC *pDC, int num)
{
CPoint p=pDC->GetCurrentPosition();
char str[3];
	sprintf_s(str,3,"%d",num);
	OutT(pDC,p.x+1,p.y-2,str);
	pDC->LineTo(p.x,p.y-20);
	pDC->LineTo(p.x+30,p.y-10);
	pDC->LineTo(p.x,p.y);
}

void CPhasorView::CPTee(CDC *pDC, int c1, int l1, int c2, int l2, int c3, int l3, double phase)
{
	//WIDTH=290
	//HEIGHT=+50 to -120
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[10];

	//do INLEG Caps
	if(c1==0) //if there is no incap
	{
		pDC->LineTo(x+65,y);
	}
	else if(c1==-1 || c1==999) //only a single variable cap
	{
		pDC->LineTo(x+20,y);
		if(c1==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
	{
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x,y-50);
		pDC->LineTo(x+20,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x,y);
		Node(pDC);
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+65,y);
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x+20,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+65,y+50);
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x,y-25);
		pDC->LineTo(x+20,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x+20,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+65,y+25);
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}

	//do Inleg Inductor
	if(l1==0)//no inductor because of variable cap
	{
		pDC->LineTo(x+145,y);
		Node(pDC);
	}
	else
	{
		pDC->LineTo(x+75,y);
		Ind(pDC,getL(label),TRUE);
		pDC->LineTo(x+145,y);
		Node(pDC);
	}

	//Do Shunt Leg Inductor
	pDC->LineTo(x+145,y-10);
	if(l2==0)
	{
		pDC->LineTo(x+145,y-80);
	}
	else
	{
		VertInd(pDC,getL(label),TRUE);
		pDC->LineTo(x+145,y-80);
	}
	
	//Do Shunt Leg Caps
	if(c2==0)
	{
		Ground(pDC);
	}
	else if(c2==-1 || c2==999)//variable or unrealized cap
	{
		if(c2==-1)
			VertCap(pDC,getC(label,0),TRUE);
		else
			VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+205,y-80);
		pDC->LineTo(x+85,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+145,y-80);
		VertCap(pDC,getC(label,2,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+205,y-80);
		VertCap(pDC,getC(label,3));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+175,y-80);
		pDC->LineTo(x+115,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+175,y-80);
		VertCap(pDC,getC(label,2));
		Ground(pDC);
	}
	else //only a single cap
	{
		VertCap(pDC,getC(label,0));
		Ground(pDC);
	}


	//do OutLeg inductor
	pDC->MoveTo(x+145,y);
	if(l3==0) // no inductor
	{
		pDC->LineTo(x+225,y);
	}
	else
	{
		pDC->MoveTo(x+155,y);
		Ind(pDC,getL(label));
		//do arrow
		pDC->MoveTo(x+145,y);
		pDC->LineTo(x+145,y+20);
		pDC->LineTo(x+185,y+20);
		Arrow(pDC,x+185,y+20,x+185,y+5);
		pDC->MoveTo(x+215,y);
		pDC->LineTo(x+225,y);
	}

	//do OutLeg caps
	if(c3==0) //if there is no outcap
	{
		pDC->LineTo(x+290,y);
	}
	else if(c3==-1 || c3==999) //only a single variable cap
	{
		pDC->LineTo(x+245,y);
		if(c3==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+225,y-50);
		pDC->LineTo(x+245,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+225,y);
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+290,y);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+245,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+290,y+50);
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+225,y-25);
		pDC->LineTo(x+245,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+245,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+290,y+25);
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	
	//draw phase
	sprintf_s(str,10,"%1.2f°",phase);
	OutT(pDC,x+125,y+50,str);

	pDC->MoveTo(x+290,y);
}

CString & CPhasorView::getM(CString &label, int i)
{
char str[5];
	sprintf_s(str,5,"M%d",i);
	label=str;
	return label;
}

void CPhasorView::DrawTower(CDC *pDC,CPhasorDoc *pDoc,int mode, int tower)
{
CPoint p = pDC->GetCurrentPosition(),temp;
int x=p.x,y=p.y,z;
double pi = 4*atan(1.);
char str[60];
CString key1,key2;
	if(tower==1 && mode > 1)
	{
		if(mode==2)
		{
//			Arrow(pDC,435,homeY,435,homeY+30);
//			pDC->MoveTo(435,homeY);
			Arrow(pDC,545,homeY,545,homeY+30);
			pDC->MoveTo(545,homeY);
		}
		else
		{
//			Arrow(pDC,545,homeY,545,homeY+30);
//			pDC->MoveTo(545,homeY);
			Arrow(pDC,435,homeY,435,homeY+30);
			pDC->MoveTo(435,homeY);
		}
//		if(pDoc->m_Phasor.m_CommonPointTee)
			pDC->LineTo(homeX-340,homeY);
//		else
//			pDC->LineTo(homeX-290,homeY);
		if(!pDoc->m_Phasor.SingleTower[mode])
		{
			CPTee(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
				pDoc->m_Phasor.PartsList[part+2],pDoc->m_Phasor.PartsList[part+3],pDoc->m_Phasor.PartsList[part+4],
				pDoc->m_Phasor.PartsList[part+5],pDoc->m_Phasor.CPTeePhase[mode]);
			if(pDoc->m_Phasor.m_CommonPointTee)
				TestJack(pDC,getJ(label));
			part += 6;
		}
		pDC->LineTo(homeX,homeY);

	}
    if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0)
    {
		pDC->LineTo(x+50,y);
	    if(pDoc->m_Phasor.PDType[mode][tower] == "Shunt" || pDoc->m_Phasor.PDType[mode][tower] == "None") //draw shunt divider
	    {
		    if(!pDoc->m_Phasor.SingleTower[mode])
		    {
				if(pDoc->m_Phasor.PDType[mode][tower] == "Shunt")
				{
				    part++; //skip over the shunt coil
					Shunt(pDC,pDoc->m_Phasor.PDPhase[mode][tower]);
				}
				else
					pDC->LineTo(x+140,y);
			    if(pDoc->m_Phasor.PShifter[mode][tower]==0)
			    {
				    if(pDoc->m_Phasor.PartsList[part] != 0)
				    { //only draw phase shifter if it is not zeroed out.
					    ZeroDegPShifter(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
						    pDoc->m_Phasor.PShifter[mode][tower]);
				    }
				    else
					    pDC->LineTo(x+430,y);
				    part += 2;
			    }
			    else
			    {
				    PShifter(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
					    pDoc->m_Phasor.PartsList[part+2],pDoc->m_Phasor.PartsList[part+3],pDoc->m_Phasor.PartsList[part+4],
					    pDoc->m_Phasor.PartsList[part+5],pDoc->m_Phasor.PShifter[mode][tower]);
				    part += 6;
			    }
		    }
		    else
			    pDC->LineTo(x+430,y);//if a single tower
	    }
	    else if(pDoc->m_Phasor.PDType[mode][tower] == "Tee") //draw tee divider
	    {
		    pDC->LineTo(x+140,y);
		    CPTee(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
			    pDoc->m_Phasor.PartsList[part+2],pDoc->m_Phasor.PartsList[part+3],pDoc->m_Phasor.PartsList[part+4],
			    pDoc->m_Phasor.PartsList[part+5],pDoc->m_Phasor.PDPhase[mode][tower]);
		    part += 6;
	    }
	    else//draw PI network
	    {
		    pDC->LineTo(x+140,y);
		    Pi(pDC,pDoc->m_Phasor.PartsList[part],pDoc->m_Phasor.PartsList[part+1],
			    pDoc->m_Phasor.PartsList[part+2],pDoc->m_Phasor.PartsList[part+3],
			    pDoc->m_Phasor.PDPhase[mode][tower],
			    (pDoc->m_Phasor.PDCurrent[mode][tower][3]==0) ? TRUE : FALSE);
		    part += 4;
	    }
	    p = pDC->GetCurrentPosition();
	    x=p.x,y=p.y;
	    if(mode==1)
	    {
		    if(pDoc->m_Phasor.FieldRatio[2][tower]!=0 && pDoc->m_Phasor.FieldRatio[3][tower]!=0)
		    {
		    //draw tline with 2 sets of switches
			    if(aflag)
			    {
				    SwitchL(pDC,CString(""),pDoc->m_Phasor.ModeName[2]);
				    pDC->SelectObject(blackdottedPen);
				    temp=pDC->GetCurrentPosition();
				    pDC->MoveTo(temp.x-45,temp.y-8);
				    pDC->LineTo(a.x-45,a.y-8);
				    pDC->SelectObject(thinblackPen);
				    pDC->MoveTo(temp);
				    aflag=FALSE;
			    }
			    else
			    {
				    SwitchL(pDC,getK(label),pDoc->m_Phasor.ModeName[2]);
				    aflag=TRUE;
				    a=pDC->GetCurrentPosition();
			    }
			    pDC->LineTo(x+100,y);
			    if(bflag)
			    {
				    SwitchL(pDC,CString(""),pDoc->m_Phasor.ModeName[3]);
				    pDC->SelectObject(blackdottedPen);
				    temp=pDC->GetCurrentPosition();
				    pDC->MoveTo(temp.x-45,temp.y-8);
				    pDC->LineTo(b.x-45,b.y-8);
				    pDC->SelectObject(thinblackPen);
				    pDC->MoveTo(temp);
				    bflag=FALSE;
			    }
			    else
			    {
				    SwitchL(pDC,getK(label),pDoc->m_Phasor.ModeName[3]);
				    bflag=TRUE;
				    b=pDC->GetCurrentPosition();
			    }
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[1][tower],pDoc->m_Phasor.TlineLength[1][tower],pDoc->m_Phasor.TlineVelocity[1][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+415,y);
			    if(!pDoc->m_Phasor.CommonComponents[tower][3] && !pDoc->m_Phasor.CommonComponents[tower][4])
				{
					key1=getK(label);
				    SwitchR(pDC,key1+"A",pDoc->m_Phasor.ModeName[3]);

				}
			    pDC->LineTo(x+515,y);
				if(pDoc->m_Phasor.CommonComponents[tower][4])//if common on modes 2 and 3
				{
					key2=getK(label);
					SwitchR(pDC,key2+"A",pDoc->m_Phasor.ModeName[2]+"/"+pDoc->m_Phasor.ModeName[3]);
				}
			    else if(!pDoc->m_Phasor.CommonComponents[tower][2])
				{
					key2=getK(label);
				    SwitchR(pDC,key2+"A",pDoc->m_Phasor.ModeName[2]);
				}
			    pDC->LineTo(x+700,y);
		    }
		    else if(pDoc->m_Phasor.FieldRatio[2][tower]!=0)
		    {
		    //draw tline with 1 set of switches
			    if(aflag)
			    {
				    SwitchL(pDC,CString(""),pDoc->m_Phasor.ModeName[2]);
				    pDC->SelectObject(blackdottedPen);
				    temp=pDC->GetCurrentPosition();
				    pDC->MoveTo(temp.x-45,temp.y-8);
				    pDC->LineTo(a.x-45,a.y-8);
				    pDC->SelectObject(thinblackPen);
				    pDC->MoveTo(temp);
				    aflag=FALSE;
			    }
			    else
			    {
				    SwitchL(pDC,getK(label),pDoc->m_Phasor.ModeName[2]);
				    aflag=TRUE;
				    a=pDC->GetCurrentPosition();
			    }
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[1][tower],pDoc->m_Phasor.TlineLength[1][tower],pDoc->m_Phasor.TlineVelocity[1][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+515,y);
			    if(!pDoc->m_Phasor.CommonComponents[tower][2])
				{
					key2=getK(label);
					SwitchR(pDC,key2+"A",pDoc->m_Phasor.ModeName[2]);
				}
			    pDC->LineTo(x+700,y);
		    }
		    else if(pDoc->m_Phasor.FieldRatio[3][tower]!=0)
		    {
		    //draw tline with 1 set of switches
			    pDC->LineTo(x+100,y);
			    if(bflag)
			    {
				    SwitchL(pDC,CString(""),pDoc->m_Phasor.ModeName[3]);
				    pDC->SelectObject(blackdottedPen);
				    temp=pDC->GetCurrentPosition();
				    pDC->MoveTo(temp.x-45,temp.y-8);
				    pDC->LineTo(b.x-45,b.y-8);
				    pDC->SelectObject(thinblackPen);
				    pDC->MoveTo(temp);
				    bflag=FALSE;
			    }
			    else
			    {
				    SwitchL(pDC,getK(label),pDoc->m_Phasor.ModeName[3]);
				    bflag=TRUE;
				    b=pDC->GetCurrentPosition();
			    }
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[1][tower],pDoc->m_Phasor.TlineLength[1][tower],pDoc->m_Phasor.TlineVelocity[1][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+415,y);
			    if(!pDoc->m_Phasor.CommonComponents[tower][3])
				{
					key1=getK(label);
					SwitchR(pDC,key1+"A",pDoc->m_Phasor.ModeName[3]);
				}
			    pDC->LineTo(x+700,y);
		    }
		    else
		    {
		    //draw tline with no switches
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[1][tower],pDoc->m_Phasor.TlineLength[1][tower],pDoc->m_Phasor.TlineVelocity[1][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+700,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0 && 
			    (pDoc->m_Phasor.CommonComponents[tower][2] 
			    || pDoc->m_Phasor.CommonComponents[tower][3]))
		    {
		    //if we have a common acu either with modes 1 and 2 or 1 and 3
			    CommonACU(pDC,pDoc->m_Phasor.PartsList[part],
						      pDoc->m_Phasor.PartsList[part+1],
						      pDoc->m_Phasor.PartsList[part+2],
						      pDoc->m_Phasor.PartsList[part+3],
						      pDoc->m_Phasor.PartsList[part+4],
						      pDoc->m_Phasor.PartsList[part+5],
						      pDoc->m_Phasor.PartsList[part+6],
						      pDoc->m_Phasor.PartsList[part+7],
						      pDoc->m_Phasor.PartsList[part+8],
                              pDoc->m_Phasor.ACU[1][tower],
                              pDoc->m_Phasor.CommonComponents[tower][2] ? pDoc->m_Phasor.ACU[2][tower]:pDoc->m_Phasor.ACU[3][tower]);
			    part+=9;
		    }
		    else if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0)
		    {
			    //***** draw a regular ACU here.
			    pDC->LineTo(x+1035,y);
			    ACU(pDC, pDoc->m_Phasor.PartsList[part],
				         pDoc->m_Phasor.PartsList[part+1],
					     pDoc->m_Phasor.PartsList[part+2],
					     pDoc->m_Phasor.PartsList[part+3],
					     pDoc->m_Phasor.PartsList[part+4],
					     pDoc->m_Phasor.PartsList[part+5],
					     pDoc->m_Phasor.ACU[1][tower]);
			    part+=6;
			    pDC->LineTo(x+1660,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[1][tower]!=0 &&
			    pDoc->m_Phasor.FieldRatio[2][tower] != 0 &&
			    !pDoc->m_Phasor.CommonComponents[tower][2])
		    {
			    //draw switch down to mode 2
			    SwitchL(pDC,key2+"B",pDoc->m_Phasor.ModeName[2]);
			    pDC->LineTo(x+1760,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[1][tower]!=0 &&
			    pDoc->m_Phasor.FieldRatio[3][tower] != 0 &&
			    !pDoc->m_Phasor.CommonComponents[tower][3] &&
			    !pDoc->m_Phasor.CommonComponents[tower][4])
		    {
			    //draw switch down to mode 3
			    pDC->LineTo(x+1760,y);
			    SwitchL(pDC,key1+"B",pDoc->m_Phasor.ModeName[3]);
			    pDC->LineTo(x+1860,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[mode][tower]!= 0)
		    {
			    //draw the rest of the tower after ACU
			    pDC->LineTo(x+1860,y);
                z=1;
                if(pDoc->m_Phasor.FieldRatio[2][tower]==0 && pDoc->m_Phasor.Modes>=2)
                {
                    //draw tower coil for mode 2
                    sprintf_s(str,60,"L%d",100*tower+z);
                    TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[2]);
                    part++;
                    z++;
                }
                pDC->LineTo(x+1950,y);

                if(pDoc->m_Phasor.FieldRatio[3][tower]==0 && pDoc->m_Phasor.Modes==3)
                {
                    //draw tower coil for mode 2
                    sprintf_s(str,60,"L%d",100*tower+z);
                    TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[3]);
                    part++;
                }
                pDC->LineTo(x+2040,y);

                if(pDoc->m_Phasor.m_Metering == 1)
			    {
				    //draw delta meter
				    DeltaMeter(pDC,getM(label,100*mode+tower));
			    }
			    else
				    pDC->LineTo(x+2090,y);
			    if(pDoc->m_Phasor.m_Sampling == 1)
			    {
				    //draw TCT
				    TCT(pDC);
			    }
			    else
				    pDC->LineTo(x+2140,y);
			    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+2200,y);
			    if(pDoc->m_Phasor.m_Choke==1)
			    {
				    //draw SDC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("SDC"));
				    Ground(pDC);
			    }
			    else if(pDoc->m_Phasor.m_Choke==2)
			    {
				    //draw TLC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("TLC"));
				    Ground(pDC);
				    pDC->MoveTo(x+2190,y-10);
				    VertInd(pDC,CString(""));
				    pDC->MoveTo(x+2210,y-10);
				    VertInd(pDC,CString(""));
			    }
			    pDC->MoveTo(x+2200,y);
			    pDC->LineTo(x+2200,y+60);
			    pDC->LineTo(x+2185,y+80);
			    pDC->LineTo(x+2215,y+80);
			    pDC->LineTo(x+2200,y+60);
			    
			    //draw tower info
			    sprintf_s(str,60,"Tower %d",tower);
			    OutT(pDC,x+2230,y+90,str);
			    sprintf_s(str,60,"%1.2f°",pDoc->m_Phasor.Height[tower]);
			    OutT(pDC,x+2230,y+70,str);
			    OutS(pDC,x+2230,y+50,pDoc->m_Phasor.ModeName[1]);
			    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[1][tower].getstring(str, 60));
			    OutT(pDC,x+2230,y+30,str);
			    sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[1][tower]),
				    atan2(pDoc->m_Phasor.DriveCurrent[1][tower].getim(),
						  pDoc->m_Phasor.DriveCurrent[1][tower].getre())*180/pi);
			    OutT(pDC,x+2230,y+10,str);
			    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[1][tower]);
			    OutT(pDC,x+2230,y-10,str);
			    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[1][tower],
				    pDoc->m_Phasor.FieldPhase[1][tower]);
			    OutT(pDC,x+2230,y-30,str);
			    if(pDoc->m_Phasor.FieldRatio[2][tower]!=0)
			    {
				    OutS(pDC,x+2420,y+50,pDoc->m_Phasor.ModeName[2]);
				    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[2][tower].getstring(str, 60));
				    OutT(pDC,x+2420,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[2][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[2][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[2][tower].getre())*180/pi);
				    OutT(pDC,x+2420,y+10,str);
				    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[2][tower]);
				    OutT(pDC,x+2420,y-10,str);
				    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[2][tower],
					    pDoc->m_Phasor.FieldPhase[2][tower]);
				    OutT(pDC,x+2420,y-30,str);
			    }
			    if(pDoc->m_Phasor.FieldRatio[3][tower]!=0 && pDoc->m_Phasor.FieldRatio[2][tower]==0)
			    {
				    OutS(pDC,x+2420,y+50,pDoc->m_Phasor.ModeName[3]);
				    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[3][tower].getstring(str, 60));
				    OutT(pDC,x+2420,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[3][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[3][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[3][tower].getre())*180/pi);
				    OutT(pDC,x+2420,y+10,str);
				    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[3][tower]);
				    OutT(pDC,x+2420,y-10,str);
				    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[3][tower],
					    pDoc->m_Phasor.FieldPhase[3][tower]);
				    OutT(pDC,x+2420,y-30,str);
			    }
			    else if(pDoc->m_Phasor.FieldRatio[3][tower]!=0)
			    {
				    OutS(pDC,x+2610,y+50,pDoc->m_Phasor.ModeName[3]);
				    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[3][tower].getstring(str, 60));
				    OutT(pDC,x+2610,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[3][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[3][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[3][tower].getre())*180/pi);
				    OutT(pDC,x+2610,y+10,str);
				    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[3][tower]);
				    OutT(pDC,x+2610,y-10,str);
				    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[3][tower],
					    pDoc->m_Phasor.FieldPhase[3][tower]);
				    OutT(pDC,x+2610,y-30,str);
			    }
		    }//end drawing rest of tower after ACU

	    }//end mode 1
	    else if(mode==2)
	    {
		    if(pDoc->m_Phasor.FieldRatio[1][tower]!=0)
		    {
		    //draw arrows pointing to mode 1
			    pDC->LineTo(x+10,y);
			    Arrow(pDC,x+10,y,x+10,y+30);
			    OutT(pDC,x,y+70,"To");
			    OutS(pDC,x-10,y+55,pDoc->m_Phasor.ModeName[1]);
			    if(!pDoc->m_Phasor.CommonComponents[tower][2])
			    {
				    Arrow(pDC,x+585,y,x+585,y+30);
				    OutT(pDC,x+585,y+70,"To");
				    OutS(pDC,x+575,y+55,pDoc->m_Phasor.ModeName[1]);
				    pDC->MoveTo(x+585,y);
				    pDC->LineTo(x+700,y);
			    }
		    }
		    else if(pDoc->m_Phasor.FieldRatio[3][tower]!=0)
		    {
		    //draw one set of switches going to mode 3
			    pDC->LineTo(x+100,y);
			    if(bflag)
			    {
				    SwitchL(pDC,CString(""),pDoc->m_Phasor.ModeName[3]);
				    pDC->SelectObject(blackdottedPen);
				    temp=pDC->GetCurrentPosition();
				    pDC->MoveTo(temp.x-45,temp.y-8);
				    pDC->LineTo(b.x-45,b.y-8);
				    pDC->SelectObject(thinblackPen);
				    pDC->MoveTo(temp);
				    bflag=FALSE;
			    }
			    else
			    {
				    SwitchL(pDC,getK(label),pDoc->m_Phasor.ModeName[3]);
				    bflag=TRUE;
				    b=pDC->GetCurrentPosition();
			    }
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[2][tower],pDoc->m_Phasor.TlineLength[2][tower],pDoc->m_Phasor.TlineVelocity[2][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+415,y);
			    if(!pDoc->m_Phasor.CommonComponents[tower][4])
				{
					key1=getK(label);
					SwitchR(pDC,key1+"A",pDoc->m_Phasor.ModeName[3]);
				}
			    pDC->LineTo(x+700,y);
		    }
		    else
		    {
		    //draw tline with 0 sets of switches
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[2][tower],pDoc->m_Phasor.TlineLength[2][tower],pDoc->m_Phasor.TlineVelocity[2][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+700,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0 && 
			    pDoc->m_Phasor.CommonComponents[tower][4])
		    {
		    //if we have a common acu either with modes 2 and 3
			    CommonACU(pDC,pDoc->m_Phasor.PartsList[part],
						      pDoc->m_Phasor.PartsList[part+1],
						      pDoc->m_Phasor.PartsList[part+2],
						      pDoc->m_Phasor.PartsList[part+3],
						      pDoc->m_Phasor.PartsList[part+4],
						      pDoc->m_Phasor.PartsList[part+5],
						      pDoc->m_Phasor.PartsList[part+6],
						      pDoc->m_Phasor.PartsList[part+7],
						      pDoc->m_Phasor.PartsList[part+8],
						      pDoc->m_Phasor.ACU[2][tower],
                              pDoc->m_Phasor.ACU[3][tower]);
			    part+=9;
			    if(pDoc->m_Phasor.FieldRatio[1][tower]==0 &&
				    pDoc->m_Phasor.FieldRatio[3][tower] != 0 &&
				    pDoc->m_Phasor.CommonComponents[tower][1])
			    {
				    //draw switch down to mode 3
				    SwitchL(pDC,key1+"B",pDoc->m_Phasor.ModeName[3]);
				    pDC->LineTo(x+1760,y);
			    }
			    if(pDoc->m_Phasor.FieldRatio[1][tower] != 0)
			    {
				    pDC->LineTo(x+1670,y);
				    Arrow(pDC,x+1670,y,x+1670,y+30);
				    OutT(pDC,x+1670,y+70,"To");
				    OutS(pDC,x+1660,y+55,pDoc->m_Phasor.ModeName[1]);
			    }
			    else
				    pDC->LineTo(x+1860,y);
		    }
		    else if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0 && 
			    !pDoc->m_Phasor.CommonComponents[tower][2])
		    {
			    //***** draw a regular ACU here.
			    pDC->LineTo(x+1035,y);
			    ACU(pDC, pDoc->m_Phasor.PartsList[part],
				         pDoc->m_Phasor.PartsList[part+1],
					     pDoc->m_Phasor.PartsList[part+2],
					     pDoc->m_Phasor.PartsList[part+3],
					     pDoc->m_Phasor.PartsList[part+4],
					     pDoc->m_Phasor.PartsList[part+5],
					     pDoc->m_Phasor.ACU[2][tower]);
			    part+=6;
			    pDC->LineTo(x+1660,y);
			    if(pDoc->m_Phasor.FieldRatio[1][tower]==0 &&
				    pDoc->m_Phasor.FieldRatio[3][tower] != 0 &&
				    !pDoc->m_Phasor.CommonComponents[tower][3] &&
				    !pDoc->m_Phasor.CommonComponents[tower][4])
			    {
				    //draw switch down to mode 3
				    SwitchL(pDC,key1+"B",pDoc->m_Phasor.ModeName[3]);
				    pDC->LineTo(x+1860,y);
			    }
			    if(pDoc->m_Phasor.FieldRatio[1][tower] != 0)
			    {
				    pDC->LineTo(x+1670,y);
				    Arrow(pDC,x+1670,y,x+1670,y+30);
				    OutT(pDC,x+1670,y+70,"To");
				    OutS(pDC,x+1660,y+55,pDoc->m_Phasor.ModeName[1]);
			    }
		    }
		    if(pDoc->m_Phasor.FieldRatio[mode][tower] != 0 && 
			    pDoc->m_Phasor.FieldRatio[1][tower]==0)
		    {
			    //draw the rest of the tower after ACU
			    pDC->LineTo(x+1860,y);
                z=1;
                if(pDoc->m_Phasor.FieldRatio[1][tower]==0)
                {
                    //draw tower coil for mode 1
                    sprintf_s(str,"L%d",100*tower+1);
                    TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[1]);
                    part++;
                    pDC->LineTo(x+1950,y);
                    if(pDoc->m_Phasor.FieldRatio[3][tower]==0 && pDoc->m_Phasor.Modes==3)
                    {
                        //draw tower coil for mode 2
                        sprintf_s(str,"L%d",100*tower+2);
                        TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[3]);
                        part++;
                    }
                }
                pDC->LineTo(x+2040,y);

                if(pDoc->m_Phasor.m_Metering == 1)
			    {
				    //draw delta meter
				    DeltaMeter(pDC,getM(label,100*mode+tower));
			    }
			    else
				    pDC->LineTo(x+2090,y);
			    if(pDoc->m_Phasor.m_Sampling == 1)
			    {
				    //draw TCT
				    TCT(pDC);
			    }
			    else
				    pDC->LineTo(x+2140,y);
			    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+2200,y);
			    if(pDoc->m_Phasor.m_Choke==1)
			    {
				    //draw SDC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("SDC"));
				    Ground(pDC);
			    }
			    else if(pDoc->m_Phasor.m_Choke==2)
			    {
				    //draw TLC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("TLC"));
				    Ground(pDC);
				    pDC->MoveTo(x+2190,y-10);
				    VertInd(pDC,CString(""));
				    pDC->MoveTo(x+2210,y-10);
				    VertInd(pDC,CString(""));
			    }
			    pDC->MoveTo(x+2200,y);
			    pDC->LineTo(x+2200,y+60);
			    pDC->LineTo(x+2185,y+80);
			    pDC->LineTo(x+2215,y+80);
			    pDC->LineTo(x+2200,y+60);
			    
			    //draw tower info
			    sprintf_s(str,60,"Tower %d",tower);
			    OutT(pDC,x+2230,y+90,str);
			    sprintf_s(str,60,"%1.2f°",pDoc->m_Phasor.Height[tower]);
			    OutT(pDC,x+2230,y+70,str);
			    OutS(pDC,x+2230,y+50,pDoc->m_Phasor.ModeName[2]);
			    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[2][tower].getstring(str, 60));
			    OutT(pDC,x+2230,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[2][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[2][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[2][tower].getre())*180/pi);
			    OutT(pDC,x+2230,y+10,str);
			    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[2][tower]);
			    OutT(pDC,x+2230,y-10,str);
			    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[2][tower],
				    pDoc->m_Phasor.FieldPhase[2][tower]);
			    OutT(pDC,x+2230,y-30,str);
			    if(pDoc->m_Phasor.FieldRatio[3][tower]!=0)
			    {
				    OutS(pDC,x+2420,y+50,pDoc->m_Phasor.ModeName[3]);
				    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[3][tower].getstring(str, 60));
				    OutT(pDC,x+2420,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[3][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[3][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[3][tower].getre())*180/pi);
				    OutT(pDC,x+2420,y+10,str);
				    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[3][tower]);
				    OutT(pDC,x+2420,y-10,str);
				    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[3][tower],
					    pDoc->m_Phasor.FieldPhase[3][tower]);
				    OutT(pDC,x+2420,y-30,str);
			    }
		    }
	    }//end mode 2
	    else
	    {
		    if(pDoc->m_Phasor.FieldRatio[1][tower]!=0)
		    {
		    //draw arrows pointing to mode 1
			    pDC->LineTo(x+110,y);
			    Arrow(pDC,x+110,y,x+110,y+30);
			    OutT(pDC,x+110,y+70,"To");
			    OutS(pDC,x+100,y+55,pDoc->m_Phasor.ModeName[1]);
			    if(!pDoc->m_Phasor.CommonComponents[tower][3] && !pDoc->m_Phasor.CommonComponents[tower][4])
			    {
				    Arrow(pDC,x+465,y,x+465,y+30);
				    OutT(pDC,x+465,y+70,"To");
				    OutS(pDC,x+455,y+55,pDoc->m_Phasor.ModeName[1]);
				    pDC->MoveTo(x+465,y);
				    pDC->LineTo(x+700,y);
			    }
		    }
		    else if(pDoc->m_Phasor.FieldRatio[2][tower]!=0)
		    {
		    //draw arrows pointing to mode 2
			    pDC->LineTo(x+110,y);
			    Arrow(pDC,x+110,y,x+110,y+30);
			    OutT(pDC,x+110,y+70,"To");
			    OutS(pDC,x+100,y+55,pDoc->m_Phasor.ModeName[2]);
			    if(!pDoc->m_Phasor.CommonComponents[tower][4])
			    {
				    Arrow(pDC,x+465,y,x+465,y+30);
				    OutT(pDC,x+465,y+70,"To");
				    OutS(pDC,x+455,y+55,pDoc->m_Phasor.ModeName[2]);
				    pDC->MoveTo(x+465,y);
				    pDC->LineTo(x+700,y);
			    }
		    }
		    else
		    {
		    //draw tline with 0 sets of switches
			    pDC->LineTo(x+200,y);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    else
				    pDC->LineTo(x+240,y);
			    TLine(pDC,pDoc->m_Phasor.TlinePhase[3][tower],pDoc->m_Phasor.TlineLength[3][tower],pDoc->m_Phasor.TlineVelocity[3][tower]);
			    if(pDoc->m_Phasor.m_TLines)
				    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+700,y);
		    }
		    if(pDoc->m_Phasor.FieldRatio[mode][tower]!=0 && 
			    (!pDoc->m_Phasor.CommonComponents[tower][3] 
			    && !pDoc->m_Phasor.CommonComponents[tower][4]))
		    {
			    //***** draw regular ACU here
			    pDC->LineTo(x+1035,y);
			    ACU(pDC, pDoc->m_Phasor.PartsList[part],
				         pDoc->m_Phasor.PartsList[part+1],
					     pDoc->m_Phasor.PartsList[part+2],
					     pDoc->m_Phasor.PartsList[part+3],
					     pDoc->m_Phasor.PartsList[part+4],
					     pDoc->m_Phasor.PartsList[part+5],
					     pDoc->m_Phasor.ACU[3][tower]);
			    part+=6;
		    }
		    if(pDoc->m_Phasor.FieldRatio[1][tower] != 0 &&
			    pDoc->m_Phasor.FieldRatio[2][tower] != 0 &&
			    !pDoc->m_Phasor.CommonComponents[tower][3] &&
			    !pDoc->m_Phasor.CommonComponents[tower][4])
		    {
			    pDC->LineTo(x+1770,y);
			    Arrow(pDC,x+1770,y,x+1770,y+30);
			    OutT(pDC,x+1770,y+70,"To");
			    OutS(pDC,x+1760,y+55,pDoc->m_Phasor.ModeName[1]);
		    }
		    else if((pDoc->m_Phasor.FieldRatio[1][tower] != 0 ||
				    pDoc->m_Phasor.FieldRatio[2][tower] != 0) &&
				    !pDoc->m_Phasor.CommonComponents[tower][3] &&
				    !pDoc->m_Phasor.CommonComponents[tower][4])
		    {
			    pDC->LineTo(x+1670,y);
			    Arrow(pDC,x+1670,y,x+1670,y+30);
			    OutT(pDC,x+1670,y+70,"To");
			    if(pDoc->m_Phasor.FieldRatio[1][tower] != 0)
				    OutS(pDC,x+1660,y+55,pDoc->m_Phasor.ModeName[1]);
			    else
				    OutS(pDC,x+1660,y+55,pDoc->m_Phasor.ModeName[2]);
		    }
		    else if(pDoc->m_Phasor.FieldRatio[mode][tower] != 0 &&
				    !pDoc->m_Phasor.CommonComponents[tower][3] &&
				    !pDoc->m_Phasor.CommonComponents[tower][4])
		    {
			    //draw the rest of the tower after ACU
			    pDC->LineTo(x+1860,y);
                z=1;
                if(pDoc->m_Phasor.FieldRatio[1][tower]==0 && pDoc->m_Phasor.FieldRatio[2][tower]==0)
                {
                    //draw tower coil for mode 1
                    sprintf_s(str,60,"L%d",100*tower+1);
                    TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[1]);
                    part++;
                    pDC->LineTo(x+1950,y);
                    //draw tower coil for mode 2
                    sprintf_s(str,60,"L%d",100*tower+2);
                    TowerCoil(pDC,str,getK(label),pDoc->m_Phasor.ModeName[2]);
                    part++;
                }
                pDC->LineTo(x+2040,y);

                if(pDoc->m_Phasor.m_Metering == 1)
			    {
				    //draw delta meter
				    DeltaMeter(pDC,getM(label,100*mode+tower));
			    }
			    else
				    pDC->LineTo(x+2090,y);
			    if(pDoc->m_Phasor.m_Sampling == 1)
			    {
				    //draw TCT
				    TCT(pDC);
			    }
			    else
				    pDC->LineTo(x+2140,y);
			    TestJack(pDC,getJ(label));
			    pDC->LineTo(x+2200,y);
			    if(pDoc->m_Phasor.m_Choke==1)
			    {
				    //draw SDC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("SDC"));
				    Ground(pDC);
			    }
			    else if(pDoc->m_Phasor.m_Choke==2)
			    {
				    //draw TLC
				    Node(pDC);
				    pDC->LineTo(x+2200,y-10);
				    VertInd(pDC,CString("TLC"));
				    Ground(pDC);
				    pDC->MoveTo(x+2190,y-10);
				    VertInd(pDC,CString(""));
				    pDC->MoveTo(x+2210,y-10);
				    VertInd(pDC,CString(""));
			    }
			    pDC->MoveTo(x+2200,y);
			    pDC->LineTo(x+2200,y+60);
			    pDC->LineTo(x+2185,y+80);
			    pDC->LineTo(x+2215,y+80);
			    pDC->LineTo(x+2200,y+60);
			    
			    //draw tower info
			    sprintf_s(str,60,"Tower %d",tower);
			    OutT(pDC,x+2230,y+90,str);
			    sprintf_s(str,60,"%1.2f°",pDoc->m_Phasor.Height[tower]);
			    OutT(pDC,x+2230,y+70,str);
			    OutS(pDC,x+2230,y+50,pDoc->m_Phasor.ModeName[3]);
			    sprintf_s(str,60,"%s Ohms",pDoc->m_Phasor.DriveImpedance[3][tower].getstring(str, 60));
			    OutT(pDC,x+2230,y+30,str);
					sprintf_s(str,60,"%1.1f < %1.1f° Amps",abs(pDoc->m_Phasor.DriveCurrent[3][tower]),
						atan2(pDoc->m_Phasor.DriveCurrent[3][tower].getim(),
							  pDoc->m_Phasor.DriveCurrent[3][tower].getre())*180/pi);
			    OutT(pDC,x+2230,y+10,str);
			    sprintf_s(str,60,"%1.1f Watts",pDoc->m_Phasor.TowerPower[3][tower]);
			    OutT(pDC,x+2230,y-10,str);
			    sprintf_s(str,60,"%1.1f < %1.1f°",pDoc->m_Phasor.FieldRatio[3][tower],
				    pDoc->m_Phasor.FieldPhase[3][tower]);
			    OutT(pDC,x+2230,y-30,str);
		    }

	    }//end mode 3
    }//end if (pDoc->m_Phasor.FieldRatio[mode][tower]!=0)
	if(pDC->GetCurrentPosition().x > maxX)
		maxX = pDC->GetCurrentPosition().x;

}

BOOL CPhasorView::MoreTowers(CPhasorDoc *pDoc,int m, int n)
{
int i;
BOOL flag=FALSE;
	for(i=n+1;i<=pDoc->m_Phasor.Towers;i++)
	{
		if(pDoc->m_Phasor.FieldRatio[m][i] != 0)
		{
			flag = TRUE;
			break;
		}
	}
	return flag;
}

void CPhasorView::Shunt(CDC *pDC, double phase)
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
char str[10];
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);

	VertInd(pDC, getL(label));
	Ground(pDC);
	Arrow(pDC,x+30,y-30,x+5,y-30);
	pDC->MoveTo(x-40,y-45);
	Flag(pDC,1);
	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x-20,y+20,str);
	pDC->MoveTo(x+30,y-30);
	pDC->LineTo(x+30,y);
	pDC->LineTo(x+50,y);
	if(pDoc->m_Phasor.m_PhaseShifters)
		TestJack(pDC,getJ(label));
	else
		pDC->LineTo(x+90,y);
}

void CPhasorView::PShifter(CDC *pDC, int c1,int l1,int c2,int l2,int c3,int l3,double phase)
{
	//WIDTH=290
	//HEIGHT=+50 to -120
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[10];

	//do INLEG Caps
	if(c1==0) //if there is no incap
	{
		pDC->LineTo(x+65,y);
	}
	else if(c1==-1 || c1==999) //only a single variable cap
	{
		pDC->LineTo(x+20,y);
		if(c1==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
	{
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x,y-50);
		pDC->LineTo(x+20,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x,y);
		Node(pDC);
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+65,y);
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x+20,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+65,y+50);
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x,y-25);
		pDC->LineTo(x+20,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x+20,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+65,y+25);
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}

	//do Inleg Inductor
	if(l1==0)//no inductor because of variable cap
	{
		pDC->LineTo(x+145,y);
		Node(pDC);
	}
	else
	{
		pDC->LineTo(x+75,y);
		Ind(pDC,getL(label),TRUE);
		pDC->LineTo(x+145,y);
		Node(pDC);
	}

	//Do Shunt Leg Inductor
	if(l2==0)
	{
		pDC->LineTo(x+145,y-80);
	}
	else
	{
		pDC->MoveTo(x+145,y-10);
		VertInd(pDC,getL(label));
		pDC->LineTo(x+145,y-80);
		pDC->MoveTo(x+145,y);
		pDC->LineTo(x+145,y-5);
		pDC->LineTo(x+165,y-5);
		pDC->LineTo(x+165,y-40);
		Arrow(pDC,x+165,y-40,x+150,y-40);
		pDC->MoveTo(x+145,y-80);
	}
	
	//Do Shunt Leg Caps
	if(c2==0)
	{
		Ground(pDC);
	}
	else if(c2==-1 || c2==999)//variable or unrealized cap
	{
		if(c2==-1)
			VertCap(pDC,getC(label,0),TRUE);
		else
			VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+205,y-80);
		pDC->LineTo(x+85,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+145,y-80);
		VertCap(pDC,getC(label,2,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+205,y-80);
		VertCap(pDC,getC(label,3));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+175,y-80);
		pDC->LineTo(x+115,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+175,y-80);
		VertCap(pDC,getC(label,2));
		Ground(pDC);
	}
	else //only a single cap
	{
		VertCap(pDC,getC(label,0));
		Ground(pDC);
	}


	//do OutLeg inductor
	pDC->MoveTo(x+145,y);
	if(l3==0) // no inductor
	{
		pDC->LineTo(x+225,y);
	}
	else
	{
		pDC->MoveTo(x+155,y);
		Ind(pDC,getL(label));
		//do arrow
		pDC->MoveTo(x+145,y);
		pDC->LineTo(x+145,y+20);
		pDC->LineTo(x+185,y+20);
		Arrow(pDC,x+185,y+20,x+185,y+5);
		pDC->MoveTo(x+215,y);
		pDC->LineTo(x+225,y);
	}

	//do OutLeg caps
	if(c3==0) //if there is no outcap
	{
		pDC->LineTo(x+290,y);
	}
	else if(c3==-1 || c3==999) //only a single variable cap
	{
		pDC->LineTo(x+245,y);
		if(c3==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+225,y-50);
		pDC->LineTo(x+245,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+225,y);
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+290,y);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+245,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+290,y+50);
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+225,y-25);
		pDC->LineTo(x+245,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+245,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+290,y+25);
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	
	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x+125,y+50,str);

	pDC->MoveTo(x+290,y);
}

void CPhasorView::Pi(CDC *pDC,int c1,int l1,int c2,int l2,double phase,BOOL series)
{
	//WIDTH=290
	//HEIGHT=+50 to -120
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[10];

	//do INLEG Caps
	if(c1==0) //if there is no incap
	{
		pDC->LineTo(x+65,y);
	}
	else if(c1==-1 || c1==999) //only a single variable cap
	{
		pDC->LineTo(x+20,y);
		if(c1==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
	{
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x,y-50);
		pDC->LineTo(x+20,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x,y);
		Node(pDC);
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+65,y);
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x+20,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+65,y+50);
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x,y-25);
		pDC->LineTo(x+20,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x+20,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+65,y+25);
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}

	//do Inleg Inductor
	if(l1==0)//no inductor because of variable cap
	{
		pDC->LineTo(x+145,y);
		Node(pDC);
	}
	else
	{
		pDC->LineTo(x+75,y);
		Ind(pDC,getL(label),TRUE);
		pDC->LineTo(x+145,y);
		Node(pDC);
	}

	//Do Shunt Leg Inductor
	if(l2==0)
	{
		pDC->LineTo(x+145,y-80);
	}
	else
	{
		pDC->MoveTo(x+145,y);
		pDC->LineTo(x+145,y-10);
		VertInd(pDC,getL(label),TRUE);
		pDC->LineTo(x+145,y-80);
	}
	
	//Do Shunt Leg Caps
	if(c2==0)
	{
		Ground(pDC);
	}
	else if((c2==-1 || c2==999) && series)//variable or unrealized cap
	{
		if(c2==-1)
			VertCap(pDC,getC(label,0),TRUE);
		else
			VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else if(c2==-1 || c2==999)//variable or unrealized cap parallel pi
	{
		Ground(pDC);
		pDC->MoveTo(x+215,y);
		Node(pDC);
		pDC->LineTo(x+215,y-60);
		if(c2==-1)
			VertCap(pDC,getC(label,0),TRUE);
		else
			VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0 && series)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+205,y-80);
		pDC->LineTo(x+85,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+145,y-80);
		VertCap(pDC,getC(label,2,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+205,y-80);
		VertCap(pDC,getC(label,3));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel with parallel pi
	{
		Ground(pDC);
		pDC->MoveTo(x+215,y);
		Node(pDC);
		pDC->LineTo(x+215,y-60);
		Node(pDC);
		pDC->MoveTo(x+205,y-80);
		pDC->LineTo(x+85,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+145,y-80);
		VertCap(pDC,getC(label,2,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+205,y-80);
		VertCap(pDC,getC(label,3));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0 && series)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+175,y-80);
		pDC->LineTo(x+115,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+175,y-80);
		VertCap(pDC,getC(label,2));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps with parallel pi
	{
		Ground(pDC);
		pDC->MoveTo(x+215,y);
		Node(pDC);
		pDC->LineTo(x+215,y-60);
		Node(pDC);
		pDC->MoveTo(x+175,y-80);
		pDC->LineTo(x+115,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+175,y-80);
		VertCap(pDC,getC(label,2));
		Ground(pDC);
	}
	else if(series)//only a single cap
	{
		VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else//only a single cap with parallel pi
	{
		Ground(pDC);
		pDC->MoveTo(x+215,y);
		Node(pDC);
		pDC->LineTo(x+215,y-60);
		VertCap(pDC,getC(label,0));
		Ground(pDC);
	}


	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x+125,y+50,str);

	pDC->MoveTo(x+145,y);
	pDC->LineTo(x+290,y);
}

void CPhasorView::TLine(CDC *pDC, double phase, double length, double velocity)
{
	//width = 115
CPoint p=pDC->GetCurrentPosition();
int x=p.x;
int y=p.y;
char str[20];
	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x+35,y+25,str);
	sprintf_s(str,"%1.2f Ft.",length);
	OutT(pDC,x+35,y-25,str);
	sprintf_s(str,"%1.2f %c",velocity,'%');
	OutT(pDC,x+35,y-45,str);
	pDC->SelectObject(whiteBrush);
	pDC->Ellipse(x+10,y+5,x+20,y-5);
	pDC->MoveTo(x,y);
	pDC->LineTo(x+15,y);
	pDC->MoveTo(x+15,y+5);
	pDC->LineTo(x+100,y+5);
	pDC->Arc(x+95,y+5,x+105,y-5,x+100,y-5,x+100,y+5);
	pDC->MoveTo(x+100,y-5);
	pDC->LineTo(x+15,y-5);
	pDC->MoveTo(x+105,y);
	pDC->LineTo(x+115,y);
}

void CPhasorView::ZeroDegPShifter(CDC *pDC, int c3,int l3,double phase)
{
	//WIDTH=290
	//HEIGHT=+50 to -120
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[10];

	pDC->LineTo(x+155,y);
	//do OutLeg inductor
	if(l3==0) // no inductor
	{
		pDC->LineTo(x+225,y);
	}
	else
	{
		Ind(pDC,getL(label),TRUE);
		//do arrow
		pDC->LineTo(x+225,y);
	}

	//do OutLeg caps
	if(c3==0) //if there is no outcap
	{
		pDC->LineTo(x+290,y);
	}
	else if(c3==-1 || c3==999) //only a single variable cap
	{
		pDC->LineTo(x+245,y);
		if(c3==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+225,y-50);
		pDC->LineTo(x+245,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+225,y);
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+290,y);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+245,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+290,y+50);
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+225,y-25);
		pDC->LineTo(x+245,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+245,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+290,y+25);
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	
	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x+165,y+50,str);

	pDC->MoveTo(x+290,y);
}

void CPhasorView::CommonACU(CDC *pDC,int c1, int c4, int l1,int c2, int c5, int l2, int c3, int c6, int l3, double phase1,double phase2)
{
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[30];

	if(c1==c4)
	{
		Arrow(pDC,x+90,y+145,x+90,y+10);
		Arrow(pDC,x+120,y+115,x+120,y+10);
		pDC->MoveTo(x+120,y+115);
		pDC->LineTo(x+300,y+115);
		pDC->MoveTo(x+90,y+145);
		pDC->LineTo(x+300,y+145);
		pDC->MoveTo(x,y);
		//do INLEG Caps
		if(c1==0) //if there is no incap
		{
			pDC->LineTo(x+65,y);
		}
		else if(c1==-1 || c1==999) //only a single variable cap
		{
			pDC->LineTo(x+20,y);
			if(c1==-1)
				Cap(pDC,getC(label,0),TRUE);
			else
				Cap(pDC,getC(label,0));
			pDC->LineTo(x+65,y);
			Arrow(pDC,x+90,y+145,x+90,y+10);
			Arrow(pDC,x+120,y+115,x+120,y+10);
			pDC->MoveTo(x+120,y+115);
			pDC->LineTo(x+300,y+115);
			pDC->MoveTo(x+90,y+145);
			pDC->LineTo(x+300,y+145);
		}
		else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
		{
			Node(pDC);
			pDC->MoveTo(x,y+50);
			pDC->LineTo(x,y-50);
			pDC->LineTo(x+20,y-50);
			Cap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+65,y-50);
			pDC->MoveTo(x,y);
			Node(pDC);
			pDC->LineTo(x+20,y);
			Cap(pDC,getC(label,2,FALSE,FALSE));
			pDC->LineTo(x+65,y);
			pDC->MoveTo(x,y+50);
			pDC->LineTo(x+20,y+50);
			Cap(pDC,getC(label,3));
			pDC->LineTo(x+65,y+50);
			pDC->LineTo(x+65,y-50);
			pDC->MoveTo(x+65,y);
			Node(pDC);
		}
		else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
		{
			Node(pDC);
			pDC->MoveTo(x,y+25);
			pDC->LineTo(x,y-25);
			pDC->LineTo(x+20,y-25);
			Cap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+65,y-25);
			pDC->MoveTo(x,y+25);
			pDC->LineTo(x+20,y+25);
			Cap(pDC,getC(label,2));
			pDC->LineTo(x+65,y+25);
			pDC->LineTo(x+65,y-25);
			pDC->MoveTo(x+65,y);
			Node(pDC);
		}
		else //only a single cap
		{
			pDC->LineTo(x+20,y);
			Cap(pDC,getC(label,0));
			pDC->LineTo(x+65,y);
		}	
		pDC->MoveTo(x+65,y);
	}// end common cap for inleg

	//Draw inleg inductor
	pDC->LineTo(x+75,y);
	Ind(pDC,getL(label));

	if(c1!=c4)
	{
		Arrow(pDC,x+90,y+30,x+90,y+10);
		pDC->MoveTo(x+90,y+30);
		if(c1==0)
			pDC->LineTo(x+90,y+145);
		else
		{
			//draw cap c1
			pDC->LineTo(x,y+30);
			pDC->LineTo(x,y+40);
			pDC->MoveTo(x,y+105);
			if(c1==-1 || c1==999)//variable or unrealized cap
			{
				pDC->LineTo(x,y+85);
				if(c1==-1)
					VertCap(pDC,getC(label,0),TRUE);
				else
					VertCap(pDC,getC(label,0));
				pDC->LineTo(x,y+39);

			}
			else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
			{
				Node(pDC);
				pDC->MoveTo(x+60,y+105);
				pDC->LineTo(x-60,y+105);
				pDC->LineTo(x-60,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x-60,y+40);
				pDC->LineTo(x+60,y+40);
				pDC->MoveTo(x,y+105);
				pDC->LineTo(x,y+85);
				VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x,y+40);
				Node(pDC);
				pDC->MoveTo(x+60,y+105);
				pDC->LineTo(x+60,y+85);
				VertCap(pDC,getC(label,3));
				pDC->LineTo(x+60,y+40);
			}
			else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
			{
				Node(pDC);
				pDC->MoveTo(x+30,y+105);
				pDC->LineTo(x-30,y+105);
				pDC->LineTo(x-30,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x-30,y+40);
				pDC->LineTo(x+30,y+40);
				pDC->MoveTo(x+30,y+105);
				pDC->LineTo(x+30,y+85);
				VertCap(pDC,getC(label,2));
				pDC->LineTo(x+30,y+40);
				pDC->MoveTo(x,y+40);
				Node(pDC);
			}
			else //only a single cap
			{
				pDC->LineTo(x,y+85);
				VertCap(pDC,getC(label,0));
				pDC->LineTo(x,y+39);
			}
			pDC->MoveTo(x,y+105);
			pDC->LineTo(x,y+145);
		}//end drawing c1
		pDC->LineTo(x+300,y+145);

		Arrow(pDC,x+120,y+30,x+120,y+10);
		pDC->MoveTo(x+120,y+30);
		if(c4==0)
			pDC->LineTo(x+120,y+115);
		else
		{
			//draw cap c4
			pDC->LineTo(x+210,y+30);
			pDC->LineTo(x+210,y+40);
			pDC->MoveTo(x+210,y+105);
			if(c4==-1 || c4==999)//variable or unrealized cap
			{
				pDC->LineTo(x+210,y+85);
				if(c4==-1)
					VertCap(pDC,getC(label,0),TRUE);
				else
					VertCap(pDC,getC(label,0));
				pDC->LineTo(x+210,y+39);
			}
			else if(pDoc->m_Phasor.m_ComponentList[c4].Capacitance[3]!=0)//three caps in parallel
			{
				Node(pDC);
				pDC->MoveTo(x+270,y+105);
				pDC->LineTo(x+150,y+105);
				pDC->LineTo(x+150,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+150,y+40);
				pDC->LineTo(x+270,y+40);
				pDC->MoveTo(x+210,y+105);
				pDC->LineTo(x+210,y+85);
				VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x+210,y+40);
				Node(pDC);
				pDC->MoveTo(x+270,y+105);
				pDC->LineTo(x+270,y+85);
				VertCap(pDC,getC(label,3));
				pDC->LineTo(x+270,y+40);
			}
			else if(pDoc->m_Phasor.m_ComponentList[c4].Capacitance[2]!=0)//two par caps
			{
				Node(pDC);
				pDC->MoveTo(x+240,y+105);
				pDC->LineTo(x+180,y+105);
				pDC->LineTo(x+180,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+180,y+40);
				pDC->LineTo(x+240,y+40);
				pDC->MoveTo(x+240,y+105);
				pDC->LineTo(x+240,y+85);
				VertCap(pDC,getC(label,2));
				pDC->LineTo(x+240,y+40);
				pDC->MoveTo(x+210,y+40);
				Node(pDC);
			}
			else //only a single cap
			{
				pDC->LineTo(x+210,y+85);
				VertCap(pDC,getC(label,0));
				pDC->LineTo(x+210,y+39);
			}
			pDC->MoveTo(x+210,y+105);
			pDC->LineTo(x+210,y+115);
		}//end drawing c4
		pDC->LineTo(x+300,y+115);
	}// end drawing non common caps for inleg
	pDC->MoveTo(x+300,y+115);
	Node(pDC);
	pDC->MoveTo(x+300,y+145);
	Node(pDC);
	pDC->MoveTo(x+330,y+145);
	Node(pDC);
    pDC->LineTo(x+630,y+145);
    Node(pDC);
	pDC->MoveTo(x+290,y+137);
	pDC->LineTo(x+340,y+137);
	pDC->MoveTo(x+330,y+115);
	Node(pDC);
    pDC->LineTo(x+630,y+115);
    Node(pDC);
    pDC->MoveTo(x+390,y+115);
    Node(pDC);
    pDC->LineTo(x+390,y+105);

    if(c2==c5)
	{
        //draw lines to shuntleg inductor and shuntleg inductor
        pDC->LineTo(x+390,y-10);
        Arrow(pDC,x+390,y-10,x+470,y-10);
        pDC->MoveTo(x+570,y+145);
        Node(pDC);
        pDC->LineTo(x+570,y+10);
        Arrow(pDC,x+570,y+10,x+490,y+10);
        pDC->MoveTo(x+480,y+30);
        VertInd(pDC,getL(label));
        pDC->LineTo(x+480,y-40);

        //do shuntleg Caps
		if(c2==0) //if there is no incap
		{
            Ground(pDC);
		}
		else if(c2==-1 || c2==999) //only a single variable cap
		{
			if(c2==-1)
				VertCap(pDC,getC(label,0),TRUE);
			else
				VertCap(pDC,getC(label,0));
            Ground(pDC);
        }
		else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel
		{
			Node(pDC);
			pDC->MoveTo(x+540,y-40);
			pDC->LineTo(x+420,y-40);
			VertCap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+540,y-65);
			pDC->MoveTo(x+480,y-40);
			VertCap(pDC,getC(label,2,FALSE,FALSE));
			Node(pDC);
			pDC->MoveTo(x+540,y-40);
			VertCap(pDC,getC(label,3));
            pDC->MoveTo(x+480,y-65);
            Ground(pDC);
		}
		else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps
		{
			Node(pDC);
			pDC->MoveTo(x+510,y-40);
			pDC->LineTo(x+450,y-40);
			VertCap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+480,y-65);
            Node(pDC);
            pDC->LineTo(x+510,y-65);
			pDC->MoveTo(x+510,y-40);
			VertCap(pDC,getC(label,2));
			pDC->MoveTo(x+480,y-65);
            Ground(pDC);
        }
		else //only a single cap
		{
			VertCap(pDC,getC(label,0));
            Ground(pDC);
        }	
	}// end common cap for shuntleg

    if(c2!=c5)
    {
        if(c5==0)
        {
            pDC->LineTo(x+390,y-10);
            Arrow(pDC,x+390,y-10,x+470,y-10);
        }//end c2==0
        else
        {
            //draw cap c5
            if(c5==-1 || c5==999) //only a single variable cap
		    {
			    pDC->LineTo(x+390,y+85);
				if(c5==-1)
				    VertCap(pDC,getC(label,0),TRUE);
			    else
				    VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+390,y-10);
                Arrow(pDC,x+390,y-10,x+470,y-10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c5].Capacitance[3]!=0)//three caps in parallel
		    {
			    Node(pDC);
			    pDC->MoveTo(x+450,y+105);
			    pDC->LineTo(x+330,y+105);
				pDC->LineTo(x+330,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+330,y+40);
			    pDC->LineTo(x+450,y+40);
			    pDC->MoveTo(x+390,y+105);
				pDC->LineTo(x+390,y+85);
			    VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x+390,y+40);
			    Node(pDC);
			    pDC->MoveTo(x+450,y+105);
				pDC->LineTo(x+450,y+85);
			    VertCap(pDC,getC(label,3));
				pDC->LineTo(x+450,y+40);
                pDC->MoveTo(x+390,y+40);
                //draw arrow
                pDC->LineTo(x+390,y-10);
                Arrow(pDC,x+390,y-10,x+470,y-10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c5].Capacitance[2]!=0)//two par caps
		    {
			    Node(pDC);
			    pDC->MoveTo(x+420,y+105);
			    pDC->LineTo(x+360,y+105);
				pDC->LineTo(x+360,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+360,y+40);
			    pDC->LineTo(x+390,y+40);
                Node(pDC);
                pDC->LineTo(x+420,y+40);
			    pDC->MoveTo(x+420,y+105);
				pDC->LineTo(x+420,y+85);
			    VertCap(pDC,getC(label,2));
				pDC->LineTo(x+420,y+40);
			    pDC->MoveTo(x+390,y+40);
                //draw arrow
                pDC->LineTo(x+390,y-10);
                Arrow(pDC,x+390,y-10,x+470,y-10);
            }
		    else //only a single cap
		    {
			    pDC->LineTo(x+390,y+85);
			    VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+390,y-10);
                Arrow(pDC,x+390,y-10,x+470,y-10);
            }	
        }
        pDC->MoveTo(x+570,y+145);
        Node(pDC);
        pDC->LineTo(x+570,y+105);

        if(c2==0)
        {
            //draw arrow
            pDC->LineTo(x+570,y+10);
            Arrow(pDC,x+570,y+10,x+490,y+10);
        }//end c5==0
        else
        {
            //draw cap c2
            if(c2==-1 || c2==999) //only a single variable cap
		    {
			    pDC->LineTo(x+570,y+85);
			    if(c2==-1)
				    VertCap(pDC,getC(label,0),TRUE);
			    else
				    VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+570,y+10);
                Arrow(pDC,x+570,y+10,x+490,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel
		    {
			    Node(pDC);
			    pDC->MoveTo(x+630,y+105);
			    pDC->LineTo(x+510,y+105);
				pDC->LineTo(x+510,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+510,y+40);
			    pDC->LineTo(x+630,y+40);
			    pDC->MoveTo(x+570,y+105);
				pDC->LineTo(x+570,y+85);
			    VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x+570,y+40);
			    Node(pDC);
			    pDC->MoveTo(x+630,y+105);
				pDC->LineTo(x+630,y+85);
			    VertCap(pDC,getC(label,3));
				pDC->LineTo(x+630,y+40);
                pDC->MoveTo(x+570,y+40);
                //draw arrow
                pDC->LineTo(x+570,y+10);
                Arrow(pDC,x+570,y+10,x+490,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps
		    {
			    Node(pDC);
			    pDC->MoveTo(x+600,y+105);
			    pDC->LineTo(x+540,y+105);
				pDC->LineTo(x+540,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+540,y+40);
			    pDC->LineTo(x+570,y+40);
                Node(pDC);
                pDC->LineTo(x+600,y+40);
			    pDC->MoveTo(x+600,y+105);
				pDC->LineTo(x+600,y+85);
			    VertCap(pDC,getC(label,2));
				pDC->LineTo(x+600,y+40);
			    pDC->MoveTo(x+570,y+40);
                //draw arrow
                pDC->LineTo(x+570,y+10);
                Arrow(pDC,x+570,y+10,x+490,y+10);
            }
		    else //only a single cap
		    {
			    pDC->LineTo(x+570,y+85);
			    VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+570,y+10);
                Arrow(pDC,x+570,y+10,x+490,y+10);
            }	
        }
        pDC->MoveTo(x+480,y+30);
        VertInd(pDC,getL(label));
        Ground(pDC);
    }//end c2!=c5
    
    pDC->MoveTo(x+620,y+137);
    pDC->LineTo(x+670,y+137);
	pDC->MoveTo(x+660,y+145);
	Node(pDC);
    pDC->MoveTo(x+660,y+115);
    Node(pDC);
    
    if(c3==c6)
    {
        pDC->LineTo(x+840,y+115);
        Arrow(pDC,x+840,y+115,x+840,y+10);
        pDC->MoveTo(x+660,y+145);
        pDC->LineTo(x+870,y+145);
        Arrow(pDC,x+870,y+145,x+870,y+10);
        pDC->MoveTo(x+825,y);
        Ind(pDC,getL(label));
        pDC->LineTo(x+895,y);

		//do OUTLEG Caps
		if(c3==0) //if there is no outcap
		{
			pDC->LineTo(x+960,y);
		}
		else if(c3==-1 || c3==999) //only a single variable cap
		{
			pDC->LineTo(x+915,y);
			if(c3==-1)
				Cap(pDC,getC(label,0),TRUE);
			else
				Cap(pDC,getC(label,0));
			pDC->LineTo(x+960,y);
		}
		else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
		{
			Node(pDC);
			pDC->MoveTo(x+895,y+50);
			pDC->LineTo(x+895,y-50);
			pDC->LineTo(x+915,y-50);
			Cap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+960,y-50);
			pDC->MoveTo(x+895,y);
			pDC->LineTo(x+915,y);
			Cap(pDC,getC(label,2,FALSE,FALSE));
			pDC->LineTo(x+960,y);
			Node(pDC);
			pDC->MoveTo(x+895,y+50);
			pDC->LineTo(x+915,y+50);
			Cap(pDC,getC(label,3));
			pDC->LineTo(x+960,y+50);
			pDC->LineTo(x+960,y-50);
			pDC->MoveTo(x+960,y);
			Node(pDC);
		}
		else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
		{
			Node(pDC);
			pDC->MoveTo(x+895,y+25);
			pDC->LineTo(x+895,y-25);
			pDC->LineTo(x+915,y-25);
			Cap(pDC,getC(label,1,FALSE,FALSE));
			pDC->LineTo(x+960,y-25);
			pDC->MoveTo(x+895,y+25);
			pDC->LineTo(x+915,y+25);
			Cap(pDC,getC(label,2));
			pDC->LineTo(x+960,y+25);
			pDC->LineTo(x+960,y-25);
			pDC->MoveTo(x+960,y);
			Node(pDC);
		}
		else //only a single cap
		{
			pDC->LineTo(x+915,y);
			Cap(pDC,getC(label,0));
			pDC->LineTo(x+960,y);
		}	
    }//end c3==c6
	else
	{
        pDC->MoveTo(x+660,y+115);
		if(c6==0)
        {
            //draw arrow
            pDC->LineTo(x+840,y+115);
            Arrow(pDC,x+840,y+115,x+840,y+10);
        }//end c6==0
        else
        {
			pDC->LineTo(x+750,y+115);
			pDC->LineTo(x+750,y+105);
            //draw cap c6
            if(c6==-1 || c6==999) //only a single variable cap
		    {
				pDC->LineTo(x+750,y+85);
			    if(c6==-1)
				    VertCap(pDC,getC(label,0),TRUE);
			    else
				    VertCap(pDC,getC(label,0));
				pDC->LineTo(x+750,y+30);
                //draw arrow
                pDC->LineTo(x+840,y+30);
                Arrow(pDC,x+840,y+30,x+840,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c6].Capacitance[3]!=0)//three caps in parallel
		    {
			    Node(pDC);
			    pDC->MoveTo(x+810,y+105);
			    pDC->LineTo(x+690,y+105);
				pDC->LineTo(x+690,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
			    pDC->LineTo(x+690,y+40);
				pDC->LineTo(x+810,y+40);
			    pDC->MoveTo(x+750,y+105);
				pDC->LineTo(x+750,y+85);
			    VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x+750,y+40);
			    Node(pDC);
			    pDC->MoveTo(x+810,y+105);
				pDC->LineTo(x+810,y+85);
			    VertCap(pDC,getC(label,3));
				pDC->LineTo(x+810,y+40);
                pDC->MoveTo(x+750,y+40);
                //draw arrow
				pDC->LineTo(x+750,y+30);
                pDC->LineTo(x+840,y+30);
                Arrow(pDC,x+840,y+30,x+840,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c6].Capacitance[2]!=0)//two par caps
		    {
			    Node(pDC);
			    pDC->MoveTo(x+780,y+105);
			    pDC->LineTo(x+720,y+105);
				pDC->LineTo(x+720,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+720,y+40);
			    pDC->LineTo(x+750,y+40);
                Node(pDC);
                pDC->LineTo(x+780,y+40);
			    pDC->MoveTo(x+780,y+105);
				pDC->LineTo(x+780,y+85);
			    VertCap(pDC,getC(label,2));
				pDC->LineTo(x+780,y+40);
			    pDC->MoveTo(x+750,y+40);
                //draw arrow
				pDC->LineTo(x+750,y+30);
                pDC->LineTo(x+840,y+30);
                Arrow(pDC,x+840,y+30,x+840,y+10);
            }
		    else //only a single cap
		    {
				pDC->LineTo(x+750,y+85);
				VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+750,y+30);
				pDC->LineTo(x+840,y+30);
                Arrow(pDC,x+840,y+30,x+840,y+10);
            }	
        }

		pDC->MoveTo(x+660,y+145);
        if(c3==0)
        {
            //draw arrow
            pDC->MoveTo(x+660,y+145);
			pDC->LineTo(x+870,y+145);
            Arrow(pDC,x+870,y+145,x+870,y+10);
        }//end c3==0
        else
        {
			pDC->LineTo(x+960,y+145);
			pDC->LineTo(x+960,y+105);
            //draw cap c6
            if(c3==-1 || c3==999) //only a single variable cap
		    {
				pDC->LineTo(x+960,y+85);
			    if(c3==-1)
				    VertCap(pDC,getC(label,0),TRUE);
			    else
				    VertCap(pDC,getC(label,0));
				pDC->LineTo(x+960,y+30);
                //draw arrow
                pDC->LineTo(x+870,y+30);
                Arrow(pDC,x+870,y+30,x+870,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
		    {
			    Node(pDC);
			    pDC->MoveTo(x+1020,y+105);
			    pDC->LineTo(x+900,y+105);
				pDC->LineTo(x+900,y+85);
				VertCap(pDC,getC(label,1,FALSE,FALSE));
			    pDC->LineTo(x+900,y+40);
				pDC->LineTo(x+1020,y+40);
			    pDC->MoveTo(x+960,y+105);
				pDC->LineTo(x+960,y+85);
			    VertCap(pDC,getC(label,2,FALSE,FALSE));
				pDC->LineTo(x+960,y+40);
			    Node(pDC);
			    pDC->MoveTo(x+1020,y+105);
				pDC->LineTo(x+1020,y+85);
			    VertCap(pDC,getC(label,3));
				pDC->LineTo(x+1020,y+40);
                pDC->MoveTo(x+960,y+40);
                //draw arrow
				pDC->LineTo(x+960,y+30);
                pDC->LineTo(x+870,y+30);
                Arrow(pDC,x+870,y+30,x+870,y+10);
            }
		    else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[2]!=0)//two par caps
		    {
			    Node(pDC);
			    pDC->MoveTo(x+990,y+105);
			    pDC->LineTo(x+930,y+105);
				pDC->LineTo(x+930,y+85);
			    VertCap(pDC,getC(label,1,FALSE,FALSE));
				pDC->LineTo(x+930,y+40);
			    pDC->LineTo(x+960,y+40);
                Node(pDC);
                pDC->LineTo(x+990,y+40);
			    pDC->MoveTo(x+990,y+105);
				pDC->LineTo(x+990,y+85);
			    VertCap(pDC,getC(label,2));
				pDC->LineTo(x+990,y+40);
			    pDC->MoveTo(x+960,y+40);
                //draw arrow
				pDC->LineTo(x+960,y+30);
                pDC->LineTo(x+870,y+30);
                Arrow(pDC,x+870,y+30,x+870,y+10);
            }
		    else //only a single cap
		    {
				pDC->LineTo(x+960,y+85);
				VertCap(pDC,getC(label,0));
                //draw arrow
                pDC->LineTo(x+960,y+30);
				pDC->LineTo(x+870,y+30);
                Arrow(pDC,x+870,y+30,x+870,y+10);
            }	
        }
		pDC->MoveTo(x+825,y);
		Ind(pDC,getL(label));
		pDC->LineTo(x+960,y);
	}//end c3 != c6
	pDC->SelectObject(blackdottedPen);
	pDC->MoveTo(x+315,y+137);
	pDC->LineTo(x+330,y+165);
	pDC->LineTo(x+660,y+165);
	pDC->LineTo(x+645,y+137);
	pDC->SelectObject(thinblackPen);

	sprintf_s(str,"%1.2f°  %1.2f°",phase1,phase2);
    OutT(pDC,x+420,y+185,str);
	pDC->MoveTo(x+960,y);
}

void CPhasorView::ACU(CDC *pDC, int c1, int l1, int c2, int l2, int c3, int l3, double phase)
{
	//WIDTH=290
	//HEIGHT=+50 to -120
CPoint p=pDC->GetCurrentPosition();
CPhasorDoc* pDoc = GetDocument();
ASSERT_VALID(pDoc);
int x=p.x, y=p.y;
char str[10];

	//draw all arrows depending on inductors
	if(l1 != 0 && l3 != 0)
	{
		//do arrow
		pDC->MoveTo(x+145,y);
		pDC->LineTo(x+145,y+20);
		Node(pDC);
		pDC->MoveTo(x+105,y+20);
		pDC->LineTo(x+185,y+20);
		Arrow(pDC,x+185,y+20,x+185,y+5);
		Arrow(pDC,x+105,y+20,x+105,y+5);
	}
	else if(l1 != 0 || l3 != 0)
	{
		pDC->MoveTo(x+145,y);
		Node(pDC);
		pDC->LineTo(x+145,y+20);
		if(l1==0)
		{
			pDC->LineTo(x+185,y+20);
			Arrow(pDC,x+185,y+20,x+185,y+5);
		}
		else
		{
			pDC->LineTo(x+105,y+20);
			Arrow(pDC,x+105,y+20,x+105,y+5);
		}
	}
	else
	{
		pDC->MoveTo(x+135,y);
		pDC->LineTo(x+145,y);
		Node(pDC);
		pDC->LineTo(x+155,y);
	}

	pDC->MoveTo(x,y);
	//do INLEG Caps
	if(c1==0) //if there is no incap
	{
		pDC->LineTo(x+65,y);
	}
	else if(c1==-1 || c1==999) //only a single variable cap
	{
		pDC->LineTo(x+20,y);
		if(c1==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[3]!=0)//three caps in parallel
	{
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x,y-50);
		pDC->LineTo(x+20,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x,y);
		Node(pDC);
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+65,y);
		pDC->MoveTo(x,y+50);
		pDC->LineTo(x+20,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+65,y+50);
		pDC->LineTo(x+65,y-50);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c1].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x,y-25);
		pDC->LineTo(x+20,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x,y+25);
		pDC->LineTo(x+20,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+65,y+25);
		pDC->LineTo(x+65,y-25);
		pDC->MoveTo(x+65,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+20,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+65,y);
	}

	//do Inleg Inductor
	if(l1==0)//no inductor because of variable cap
	{
		pDC->LineTo(x+145,y);
	}
	else
	{
		pDC->LineTo(x+75,y);
		Ind(pDC,getL(label));
		pDC->LineTo(x+135,y);
	}

	//Do Shunt Leg Inductor
	pDC->MoveTo(x+145,y);
	pDC->LineTo(x+145,y-5);
	if(l2==0)
	{
		pDC->LineTo(x+145,y-80);
	}
	else
	{
		pDC->LineTo(x+165,y-5);
		pDC->LineTo(x+165,y-40);
		Arrow(pDC,x+165,y-40,x+150,y-40);
		pDC->MoveTo(x+145,y-10);
		VertInd(pDC,getL(label));
		pDC->LineTo(x+145,y-80);
	}
	
	//Do Shunt Leg Caps
	if(c2==0)
	{
		Ground(pDC);
	}
	else if(c2==-1 || c2==999)//variable or unrealized cap
	{
		if(c2==-1)
			VertCap(pDC,getC(label,0),TRUE);
		else
			VertCap(pDC,getC(label,0));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+205,y-80);
		pDC->LineTo(x+85,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+145,y-80);
		VertCap(pDC,getC(label,2,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+205,y-80);
		VertCap(pDC,getC(label,3));
		Ground(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c2].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+175,y-80);
		pDC->LineTo(x+115,y-80);
		VertCap(pDC,getC(label,1,FALSE,FALSE));
		Ground(pDC);
		pDC->MoveTo(x+175,y-80);
		VertCap(pDC,getC(label,2));
		Ground(pDC);
	}
	else //only a single cap
	{
		VertCap(pDC,getC(label,0));
		Ground(pDC);
	}


	//do OutLeg inductor
	pDC->MoveTo(x+145,y);
	if(l3==0) // no inductor
	{
		pDC->LineTo(x+225,y);
	}
	else
	{
		pDC->MoveTo(x+155,y);
		Ind(pDC,getL(label));
		pDC->LineTo(x+225,y);
	}

	//do OutLeg caps
	if(c3==0) //if there is no outcap
	{
		pDC->LineTo(x+290,y);
	}
	else if(c3==-1 || c3==999) //only a single variable cap
	{
		pDC->LineTo(x+245,y);
		if(c3==-1)
			Cap(pDC,getC(label,0),TRUE);
		else
			Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[3]!=0)//three caps in parallel
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+225,y-50);
		pDC->LineTo(x+245,y-50);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+225,y);
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,2,FALSE,FALSE));
		pDC->LineTo(x+290,y);
		pDC->MoveTo(x+225,y+50);
		pDC->LineTo(x+245,y+50);
		Cap(pDC,getC(label,3));
		pDC->LineTo(x+290,y+50);
		pDC->LineTo(x+290,y-50);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else if(pDoc->m_Phasor.m_ComponentList[c3].Capacitance[2]!=0)//two par caps
	{
		Node(pDC);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+225,y-25);
		pDC->LineTo(x+245,y-25);
		Cap(pDC,getC(label,1,FALSE,FALSE));
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+225,y+25);
		pDC->LineTo(x+245,y+25);
		Cap(pDC,getC(label,2));
		pDC->LineTo(x+290,y+25);
		pDC->LineTo(x+290,y-25);
		pDC->MoveTo(x+290,y);
		Node(pDC);
	}
	else //only a single cap
	{
		pDC->LineTo(x+245,y);
		Cap(pDC,getC(label,0));
		pDC->LineTo(x+290,y);
	}
	
	//draw phase
	sprintf_s(str,"%1.2f°",phase);
	OutT(pDC,x+125,y+50,str);

	pDC->MoveTo(x+290,y);
}

void CPhasorView::MainAux(CDC *pDC, CString& label)
{
CPoint p=pDC->GetCurrentPosition();
int x=p.x, y=p.y;

	Node(pDC);
	pDC->LineTo(x+30,y);
	Node(pDC);
	pDC->MoveTo(x+20,y-8);
	pDC->LineTo(x+70,y-8);
	pDC->MoveTo(x+60,y);
	Node(pDC);
	pDC->LineTo(x+90,y);//this is the starting point
	Node(pDC);
	pDC->LineTo(x+90,y-120);
	pDC->LineTo(x+60,y-120);
	Node(pDC);
	pDC->MoveTo(x+30,y-120);
	Node(pDC);
	pDC->LineTo(x,y-120);
	Node(pDC);
	pDC->MoveTo(x+30,y-30);
	Node(pDC);
	pDC->LineTo(x+15,y-30);
	pDC->LineTo(x+15,y);
	Node(pDC);
	pDC->MoveTo(x+60,y-30);
	Node(pDC);
	pDC->LineTo(x+75,y-30);
	pDC->LineTo(x+75,y-90);
	pDC->LineTo(x+60,y-90);
	Node(pDC);
	pDC->MoveTo(x+70,y-98);
	pDC->LineTo(x+20,y-98);
	pDC->MoveTo(x+30,y-90);
	Node(pDC);
	pDC->LineTo(x+15,y-90);
	pDC->LineTo(x+15,y-120);
	Node(pDC);
	pDC->MoveTo(x+75,y-60);
	pDC->LineTo(x,y-60);
	Node(pDC);
	pDC->SelectObject(blackdottedPen);
	pDC->MoveTo(x+45,y-8);
	pDC->LineTo(x+45,y-98);
	pDC->SelectObject(thinblackPen);
	OutS(pDC,x+40,y+25,label);
	OutT(pDC,x-50,y+10,"Main");
	OutT(pDC,x-60,y-50,"Dummy");
	OutT(pDC,x-40,y-110,"Aux");
	pDC->MoveTo(x+90,y);
}

void CPhasorView::OnEditCopy() 
{
	if ( !OpenClipboard() )
	{
		AfxMessageBox( "Cannot open the Clipboard" );
		return;
	}
	// Remove the current Clipboard contents
	if( !EmptyClipboard() )
	{
		AfxMessageBox( "Cannot empty the Clipboard" );
		return;
	}
	// ...
	// Get the currently selected data
	CPaintDC *cDC = new CPaintDC(this);
	CMetaFileDC *mDC = new CMetaFileDC();
	mDC->Create();
	mDC->SetMapMode(MM_LOENGLISH);
	mDC->SetAttribDC(cDC->m_hDC);
	OnDraw(mDC);
	hMetaFile = mDC->Close();
	mDC->ReleaseAttribDC();
	delete(mDC);
	delete(cDC);

	//create clipboard stuff
	HANDLE hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_SHARE, sizeof(METAFILEPICT));
	LPMETAFILEPICT lpMFP = (LPMETAFILEPICT)GlobalLock(hMem);
	lpMFP->mm = MM_LOENGLISH;
	lpMFP->xExt = maxX+600;
	lpMFP->yExt = y-100;
	lpMFP->hMF = CopyMetaFile(hMetaFile, NULL);
	GlobalUnlock(hMem);
	DeleteMetaFile(hMetaFile);
	// ...
	// For the appropriate data formats...
	if ( ::SetClipboardData( CF_METAFILEPICT, hMem ) == NULL )
	{
		AfxMessageBox( "Unable to set Clipboard data" );
		CloseClipboard();
		return;
	}
	// ...
	CloseClipboard();
}

void CPhasorView::OnSaveMetafile() 
{
	// ...
	// Get the currently selected data
	CPaintDC *cDC = new CPaintDC(this);
	CMetaFileDC *mDC = new CMetaFileDC();
	mDC->CreateEnhanced(cDC, NULL, NULL, "Phasor Professional 2.0\0Schematic\0\0");
	mDC->SetMapMode(MM_LOENGLISH);
	mDC->SetAttribDC(cDC->m_hDC);
	OnDraw(mDC);
	hMeta = mDC->CloseEnhanced();
	mDC->ReleaseAttribDC();
	delete(mDC);
	delete(cDC);

	if(hMeta == NULL)
	{
		AfxMessageBox("MetaFile Close failed !!!",MB_OK | MB_ICONSTOP);
		return;
	}
	OPENFILENAME sfn;       // common dialog box structure
	char szFile[260];       // buffer for filename
	//HWND hwnd;              // owner window

	sprintf_s(szFile,"%s",GetDocument()->m_Phasor.Call + ".EMF");
	// Initialize OPENFILENAME
	ZeroMemory(&sfn, sizeof(OPENFILENAME));
	sfn.lStructSize = sizeof(OPENFILENAME);
	sfn.hwndOwner = AfxGetMainWnd()->m_hWnd;
	sfn.lpstrFile = szFile;
	sfn.nMaxFile = 260;
	sfn.lpstrFilter = "Enhanced MetaFile (*.EMF)\0*.EMF\0";
	sfn.nFilterIndex = 1;
	sfn.lpstrFileTitle = NULL;
	sfn.nMaxFileTitle = 0;
	sfn.lpstrInitialDir = NULL;
	sfn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY | OFN_LONGNAMES;
	sfn.lpstrDefExt = ".emf";

	// Display the Open dialog box. 
	if (GetSaveFileName(&sfn)==TRUE) 
	{
		if(CopyEnhMetaFile(hMeta, sfn.lpstrFile)==NULL)
		{
			AfxMessageBox("MetaFile Save failed !!!",MB_OK | MB_ICONSTOP);
		}
		DeleteEnhMetaFile(hMeta);
	}
}

/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomin
   PURPOSE : User pressed the ZOOM IN toolbutton or menu
---------------------------------------------------------------------------*/
void CPhasorView::OnViewZoomin()
{
	// Toggle zoomin mode
	CWnd *pWin = ((CWinApp *) AfxGetApp())->m_pMainWnd;
	if (GetZoomMode() == MODE_ZOOMIN) {
		SetZoomMode(MODE_ZOOMOFF);
		// Clear the statusbar
		pWin->SendMessage(WM_SETMESSAGESTRING, 0, 
			(LPARAM)(LPCSTR)"");
	} else {
		SetZoomMode(MODE_ZOOMIN);
		// Give instructions in the statusbar
		pWin->SendMessage(WM_SETMESSAGESTRING, 0, 
			(LPARAM)(LPCSTR)"Click to zoom in on point or drag a zoom box.");
	}
} // OnViewZoomin

/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomout
   PURPOSE : User pressed the ZOOM OUT toolbutton or menu
---------------------------------------------------------------------------*/
void CPhasorView::OnViewZoomout()
{
	// Toggle zoomout mode
	CWnd *pWin = ((CWinApp *) AfxGetApp())->m_pMainWnd;
	if (GetZoomMode() == MODE_ZOOMOUT) {
		SetZoomMode(MODE_ZOOMOFF);
		// Clear the statusbar
		pWin->SendMessage(WM_SETMESSAGESTRING, 0, 
			(LPARAM)(LPCSTR)"");
	} else {
		SetZoomMode(MODE_ZOOMOUT);
		// Give instructions in the statusbar
		pWin->SendMessage(WM_SETMESSAGESTRING, 0, 
			(LPARAM)(LPCSTR)"Click to zoom out on point.");
	}
} // OnViewZoomout

/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomfull
   PURPOSE : User pressed the ZOOM FULL toolbutton or menu
---------------------------------------------------------------------------*/
void CPhasorView::OnViewZoomfull()
{
	DoZoomFull();  // Call CZoomView member to zoom full scale
} // OnViewZoomfull

/*---------------------------------------------------------------------------
   FUNCTION: OnUpdateViewZoomin
   PURPOSE : Tell MFC whether to depress the button or check the menu
---------------------------------------------------------------------------*/
void CPhasorView::OnUpdateViewZoomin(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetZoomMode() == MODE_ZOOMIN);
} // OnUpdateViewZoomin

/*---------------------------------------------------------------------------
   FUNCTION: OnUpdateViewZoomout
   PURPOSE : Tell MFC whether to depress the button or check the menu
---------------------------------------------------------------------------*/
void CPhasorView::OnUpdateViewZoomout(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetZoomMode() == MODE_ZOOMOUT);
} // OnUpdateViewZoomout

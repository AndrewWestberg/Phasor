// PhasorView.h : interface of the CPhasorView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PHASORVIEW_H__ECEAE04D_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_PHASORVIEW_H__ECEAE04D_D76C_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CPhasorView : public CScrollView
{
protected: // create from serialization only
	CPhasorView();
	DECLARE_DYNCREATE(CPhasorView)

// Attributes
public:
	CPhasorDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPhasorView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	protected:
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPhasorView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CPhasorView)
	afx_msg void OnEditCopy();
	afx_msg void OnSaveMetafile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void MainAux(CDC *pDC, CString &label);
    void TowerCoil(CDC *pDC, char *label, CString& klabel, CString &modename);
	void RealizeTowerCoilLabels();
	void CountPart(CPhasorDoc *pDoc,int x, int num=1,char *comp=0);
	void TCT(CDC *pDC);
	void ACU(CDC *pDC, int c1, int l1, int c2, int l2, int c3, int l3, double phase);
	void CommonACU(CDC *pDC,int c1, int c4, int l1,int c2, int c5, int l2, int c3, int c6, int l3, double phase1,double phase2);
	void ZeroDegPShifter(CDC *pDC, int c3,int l3,double phase);
	void TLine(CDC *pDC,double phase, double length, double velocity);
	void PShifter(CDC *pDC,int c1,int l1,int c2,int l2,int c3,int l3,double phase);
	void Pi(CDC *pDC,int c1,int l1,int c2,int l2,double phase,BOOL series);
	void Shunt(CDC *pDC, double phase);
	BOOL MoreTowers(CPhasorDoc *pDoc,int m, int n);
	void DrawTower(CDC *pDC,CPhasorDoc *pDoc,int mode, int tower);
	CString & getM(CString &label, int i);
	void CPTee(CDC *pDC,int c1,int l1,int c2, int l2, int c3, int l3,double phase);
	void Flag(CDC *pDC,int num);
	void Arrow(CDC *pDC, int x1, int y1, int x2, int y2);
	void Cap(CDC *pDC,CString &l,BOOL variable=FALSE);
	void Ind(CDC *pDC,CString &l,BOOL variableflag=FALSE);
	void Ground(CDC *pDC);
	void VertCap(CDC *pDC,CString &l,BOOL variable=FALSE);
	void VertInd(CDC *pDC,CString &l,BOOL variableflag=FALSE);
	void Node(CDC *pDC);
	void SwitchL(CDC *pDC,CString &label, CString &modename);
	void SwitchR(CDC *pDC,CString &label, CString &modename);
	CString & getJ(CString &label, BOOL flag=FALSE);
	CString & getK(CString &label, BOOL flag=FALSE);
	CString & getL(CString &label, BOOL flag=FALSE);
	CString & getC(CString &label,int x=0, BOOL resetflag=FALSE,BOOL incflag=TRUE);
	void TestJack(CDC *pDC, CString &label);
	void DeltaMeter(CDC *pDC, CString &label);
	void OutT(CDC *pDC, int x, int y, char *s);
	void OutS(CDC *pDC, int x, int y, CString &s);
	void OutI(CDC *pDC, int x, int y, int i);
	void OutD(CDC *pDC, int x, int y, double d, BOOL Cap=FALSE);
	void OutD(CDC *pDC, int x, int y, double d, double d1, BOOL Cap=FALSE);
	void OutC(CDC *pDC, int x, int y, Cmplx &c);
	void OutCs(CDC *pDC, int x, int y, Cmplx &c);
	void SSTextOut(CDC* pDC, CString data , CRect* drawRect, int justification);
	void inc(CDC *pDC, int i);
	void DrawView6(CPhasorDoc *pDoc, CDC *pDC);
	void DrawView5(CPhasorDoc *pDoc, CDC *pDC);
	void DrawView4(CPhasorDoc *pDoc, CDC *pDC);
	void DrawView3(CPhasorDoc *pDoc, CDC *pDC);
	void DrawView2(CPhasorDoc *pDoc, CDC *pDC);
	void DrawView1(CPhasorDoc *pDoc, CDC *pDC);
COLORREF black,red,green,blue,grey;
CPen *blackPen;
CPen *thinblackPen;
CPen *redPen;
CPen *greenPen;
CPen *bluePen;
CPen *greyPen;
CPen *blackdottedPen;
CFont *myFont, *labelFont;
CBrush *blackBrush, *whiteBrush;
int y,x,maxpages,viewy,homeX,homeY,part;
int height,width,currentpage,maxX,xpages,ypages;
CString label;
BOOL aflag,bflag; //aflag is for switches going to mode 2
CPoint a,b;					 //bflag is for switches going to mode 3
struct counterstruct{
    CString Description;
    int count;
}partcount[696];
char towercoilLabels[16][5];
HENHMETAFILE hMeta;
HMETAFILE hMetaFile;
};

#ifndef _DEBUG  // debug version in PhasorView.cpp
inline CPhasorDoc* CPhasorView::GetDocument()
   { return (CPhasorDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PHASORVIEW_H__ECEAE04D_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)

// PhasorDoc.h : interface of the CPhasorDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PHASORDOC_H__ECEAE04B_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_PHASORDOC_H__ECEAE04B_D76C_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "PhasorType.h"	// Added by ClassView
#include "DialogCall.h"
#include "DialogMMA.h"
#include "DialogModes.h"
#include "DialogFields.h"
#include "DialogTline.h"
#include "DialogPhasing.h"
#include "DialogTeeDesign.h"
#include "DialogCommon.h"
#include "DialogPiDesign.h"
#include "DialogCommonTeeDesign.h"
#include "DialogZeroDegPhaseDesign.h"
#include "DialogRunOnce.h"
#include "DialogAnalysisFreq.h"
#include "DialogTLineAdjust.h"

class CPhasorDoc : public CDocument
{
protected: // create from serialization only
	CPhasorDoc();
	DECLARE_DYNCREATE(CPhasorDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPhasorDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// Implementation
public:
	CPhasorType m_Phasor;
	UINT m_currentView;

	BOOL PShifterDesigned[4][9];
	BOOL ACUDesigned[4][9];
	BOOL CPTeeDesigned[4];
	BOOL PhasorCompleted;
	BOOL FirstRun;
	char PLIST[696][150];

	virtual ~CPhasorDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	void DoProperties();

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CPhasorDoc)
	afx_msg void OnViewView1();
	afx_msg void OnViewView2();
	afx_msg void OnViewView3();
	afx_msg void OnViewView4();
	afx_msg void OnViewView5();
	afx_msg void OnViewView6();
	afx_msg void OnUpdateViewView1(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewView2(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewView3(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewView4(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewView5(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewView6(CCmdUI* pCmdUI);
	afx_msg void OnMyProperties();
	afx_msg void OnDoWizard();
	afx_msg void OnWcap();
	afx_msg void OnUpdateWcap(CCmdUI* pCmdUI);
	afx_msg void OnPlist();
	afx_msg void OnUpdatePlist(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void WriteRegistryPreferences();
	void ReadRegistryPreferences();
	void RealizeTowerCoil(double ind, double cur);
	int DoDlg1(CDialogCall &dlg1);
	int DoDlg2(CDialogMMA &dlg2);
	int DoDlg3(CDialogModes &dlg3);
	int DoDlg4(CDialogFields &dlg4, double FieldRatio[], double FieldPhase[], const CString &ModeName, int Towers, double &SystemPower);
	int DoDlg5(CDialogTline &dlg5, double TlineLength[], double TlineVelocity[], double FieldRatio[], const CString &ModeName, int Towers);
	int DoDlg6(CDialogPhasing & dlg6,Cmplx DriveImpedance[],Cmplx DriveCurrent[], double TowerPower[],double TlinePhase[],CString PDType[], double PDPhase[],double PShifter[],double &BusPhase,double &CPTeePhase, int towers,double Frequency,double FieldRatio[],int &PwrDivider,int CoilDBase,BOOL &BeenCalculated, Cmplx &BusImped, double ACU[],int &hipower, double uhtop[],double uhbottom[],double uhmutual[],CString title,Cmplx PDImped[],BOOL &SingleTower,int &uh);
	int DoDlg7(CDialogCommon & dlg7);
	int DoDlg8(CDialogTeeDesign & dlg8, double Frequency, double Power, double TeePhase, Cmplx LoadImpedance, double TeeCap[], double TeeInd[], double TeeCurrent[], double TeeVoltage[], double TeeReactance[], char* title, BOOL designed, int uh, double rrin=50);
	int DoDlg9(CDialogPiDesign & dlg9, double SystemPower, Cmplx BusImped, double PDPhase, double TowerPower, double PDCap[], double PDInd[], double PDCurrent[], double PDVoltage[], double PDReactance[], CString title, BOOL designed);
	int DoDlg10(CDialogCommonTeeDesign &dlg10, double TowerPower1, double TowerPower2, double ACU1, double ACU2, Cmplx DriveImpedance1, Cmplx DriveImpedance2, double ACUCap1[], double ACUCap2[], double ACUInd1[], double ACUInd2[], double ACUCurrent1[], double ACUCurrent2[], double ACUVoltage1[], double ACUVoltage2[], double ACUReactance1[], double ACUReactance2[], BOOL done1, BOOL done2, CString title);
	int DoDlg11(CDialogZeroDegPhaseDesign &dlg11, double Frequency, double TowerPower, double PSCap[], double PSInd[], double PSCurrent[], double PSVoltage[], CString title, BOOL designed,int uh);
	int DoDlg13(CDialogTLineAdjust &dlg13);
	int position;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PHASORDOC_H__ECEAE04B_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)

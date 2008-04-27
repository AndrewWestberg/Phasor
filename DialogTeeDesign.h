#if !defined(AFX_DIALOGTEEDESIGN_H__1AF46311_BB9C_11D1_8DF7_00600806E94D__INCLUDED_)
#define AFX_DIALOGTEEDESIGN_H__1AF46311_BB9C_11D1_8DF7_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogTeeDesign.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CDialogTeeDesign dialog
#include "PhasorType.h"
#include "setdpi.h"

class CDialogTeeDesign : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	CString title;
	double Frequency;
	double Power;
	double TeePhase;
	Cmplx LoadImpedance;
	double MinCoilReactance;
	CPhasorType *p_Phasor;
	CDialogTeeDesign(CWnd* pParent = NULL);   // standard constructor
	
	//these variables come out
	double TeeCap[4];
	double TeeInd[4];
	double TeeCurrent[4];
	double TeeVoltage[4];
	double TeeReactance[4];
	BOOL designed;
	double rrin;
	int uh;
// Dialog Data
	//{{AFX_DATA(CDialogTeeDesign)
	enum { IDD = IDD_DIALOG_TEEDESIGN };
	CComboBox	m_TeeCap2;
	CComboBox	m_TeeCap3;
	CComboBox	m_TeeCap1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogTeeDesign)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogTeeDesign)
	afx_msg void OnPaint();
	afx_msg void OnPrev();
	virtual BOOL OnInitDialog();
	afx_msg void CalcInitialValues();
	afx_msg void OnInCap();
	afx_msg void OnOutCap();
	afx_msg void OnShuntCap();
	virtual void OnOK();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void PushShuntCoil();
	void RealizeInductors();
	int CapIndex[4];
	int IndIndex[4];
	int index[4];
	void RealizeCapacitors();
	void CalcStress();
	void display();
	void VertInd(CPaintDC &dc);
	void VertCap(CPaintDC &dc);
	void Ground(CPaintDC &dc);
	void Ind(CPaintDC &dc);
	void Cap(CPaintDC &dc);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGTEEDESIGN_H__1AF46311_BB9C_11D1_8DF7_00600806E94D__INCLUDED_)

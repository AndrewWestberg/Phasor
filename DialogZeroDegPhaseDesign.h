#if !defined(AFX_DIALOGZERODEGPHASEDESIGN_H__406BA7D1_975C_11D2_BFA5_00600806E94D__INCLUDED_)
#define AFX_DIALOGZERODEGPHASEDESIGN_H__406BA7D1_975C_11D2_BFA5_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogZeroDegPhaseDesign.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDialogZeroDegPhaseDesign dialog
#include "PhasorType.h"
#include "setdpi.h"

class CDialogZeroDegPhaseDesign : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	double Frequency;
	double Cap;
	double Ind;
	double Current;
	double Voltage;
	double TowerPower;
	int uh;
	BOOL designed;
	CString title;
	CPhasorType *p_Phasor;
	CDialogZeroDegPhaseDesign(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDialogZeroDegPhaseDesign)
	enum { IDD = IDD_DIALOG_ZERODEGPHASE };
	CComboBox	m_Cap;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogZeroDegPhaseDesign)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogZeroDegPhaseDesign)
	afx_msg void OnPaint();
	afx_msg void OnPrev();
	virtual BOOL OnInitDialog();
	afx_msg void CalcInitialValues();
	afx_msg void OnInCap();
	virtual void OnOK();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void RealizeCapacitors();
	void RealizeInductors();
	int index;
	int CapIndex,IndIndex;
	void Capacitor(CPaintDC &dc);
	void Inductor(CPaintDC &dc);
	void display();
	void PushShuntCoil();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGZERODEGPHASEDESIGN_H__406BA7D1_975C_11D2_BFA5_00600806E94D__INCLUDED_)

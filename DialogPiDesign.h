#if !defined(AFX_DIALOGPIDESIGN_H__A7247C11_0865_11D2_9ED3_00600806E94D__INCLUDED_)
#define AFX_DIALOGPIDESIGN_H__A7247C11_0865_11D2_9ED3_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogPiDesign.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CDialogPiDesign dialog
#include "PhasorType.h"
#include "setdpi.h"
class CDialogPiDesign : public CDialog
{
// Construction
public:
	CDialogPiDesign(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;
	double Power;
	Cmplx BusImped;
	double PiReactance[4];
	double PiInd[4];
	double PiCap[4];
	double PiVoltage[4];
	double PiPhase;
	double PiCurrent[4];	//PiCurrent[3] is the inductor current for parallel case
	double MinCoilReactance;
	int Tower;
	double Frequency;
	double SystemPower;
	BOOL designed;
	CString title;
	CPhasorType *p_Phasor;
	double rin;
// Dialog Data
	//{{AFX_DATA(CDialogPiDesign)
	enum { IDD = IDD_DIALOG_PIDESIGN };
	CComboBox	m_PiCap2;
	CComboBox	m_PiCap1;
	CButton		m_RadioParallel;
	CButton		m_RadioSeries;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogPiDesign)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogPiDesign)
	afx_msg void OnPaint();
	afx_msg void OnPrev();
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioParallel();
	afx_msg void OnRadioSeries();
	afx_msg void CalcInitialValues();
	afx_msg void OnInCap();
	afx_msg void OnOutCap();
	virtual void OnOK();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int index[3];
	int CapIndex[3];
	int IndIndex[3];

	void RealizeCapacitors();
	void RealizeInductors();
	void display();
	void VertInd(CPaintDC &dc);
	void VertCap(CPaintDC &dc);
	void Ground(CPaintDC &dc);
	void Ind(CPaintDC &dc);
	void Cap(CPaintDC &dc);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGPIDESIGN_H__A7247C11_0865_11D2_9ED3_00600806E94D__INCLUDED_)

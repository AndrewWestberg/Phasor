#if !defined(AFX_DIALOGCOMMONTEEDESIGN_H__2F50DE11_18C3_11D2_9EEA_00600806E94D__INCLUDED_)
#define AFX_DIALOGCOMMONTEEDESIGN_H__2F50DE11_18C3_11D2_9EEA_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogCommonTeeDesign.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDialogCommonTeeDesign dialog
#include "PhasorType.h"
#include "setdpi.h"

class CDialogCommonTeeDesign : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	CString title;
	double TowerPower[3];
	double ACU[3];
	Cmplx DriveImpedance[3];
	double ACUCap[7];
	double ACUInd[7];
	double ACUCurrent[7];
	double ACUVoltage[7];
	double ACUReactance[7];
	double Frequency;
	double MinCoilReactance;
	int CapIndex[7];
	int IndIndex[4];
	int index[7];
	BOOL done;
	CPhasorType *p_Phasor;
	CDialogCommonTeeDesign(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDialogCommonTeeDesign)
	enum { IDD = IDD_DIALOG_CTEEDESIGN };
	CComboBox	m_ACUCap5;
	CComboBox	m_ACUCap2;
	CComboBox	m_ACUCap6;
	CComboBox	m_ACUCap3;
	CComboBox	m_ACUCap4;
	CComboBox	m_ACUCap1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogCommonTeeDesign)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogCommonTeeDesign)
	afx_msg void OnPaint();
	afx_msg void OnPrev();
	virtual BOOL OnInitDialog();
	afx_msg void CalcInitialValues();
	virtual void OnOK();
	afx_msg void OnCap1();
	afx_msg void OnCap4();
	afx_msg void OnCap3();
	afx_msg void OnCap6();
	afx_msg void OnCap2();
	afx_msg void OnCap5();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void RightArrow(CPaintDC &dc);
	void LeftArrow(CPaintDC &dc);
	void DownArrow(CPaintDC &dc);
	void Node(CPaintDC &dc);
	void VertInd(CPaintDC &dc);
	void VertCap(CPaintDC &dc);
	void Ground(CPaintDC &dc);
	void Ind(CPaintDC &dc);
//	void Cap(CPaintDC &dc);
	void RealizeCapacitors();
	void RealizeInductors();
	void display();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGCOMMONTEEDESIGN_H__2F50DE11_18C3_11D2_9EEA_00600806E94D__INCLUDED_)

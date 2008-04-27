#if !defined(AFX_DIALOGFIELDS_H__1221E5E1_EFA8_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_DIALOGFIELDS_H__1221E5E1_EFA8_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogFields.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogFields dialog

class CDialogFields : public CDialog
{
// Construction
public:
	CDialogFields(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CDialogFields)
	enum { IDD = IDD_DIALOG_FIELDS };
	double	m_Phase1;
	double	m_Phase2;
	double	m_Phase3;
	double	m_Phase4;
	double	m_Phase5;
	double	m_Phase6;
	double	m_Phase7;
	double	m_Phase8;
	double	m_Ratio1;
	double	m_Ratio2;
	double	m_Ratio3;
	double	m_Ratio4;
	double	m_Ratio5;
	double	m_Ratio6;
	double	m_Ratio7;
	double	m_Ratio8;
	int		m_Towers;
	CString	m_Mode;
	double	m_SysPower;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogFields)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogFields)
	afx_msg void OnSetfocusEditRatio1();
	afx_msg void OnPrev();
	afx_msg void OnKillfocusEditRatio1();
	afx_msg void OnKillfocusEditRatio2();
	afx_msg void OnKillfocusEditRatio3();
	afx_msg void OnKillfocusEditRatio4();
	afx_msg void OnKillfocusEditRatio5();
	afx_msg void OnKillfocusEditRatio6();
	afx_msg void OnKillfocusEditRatio7();
	afx_msg void OnKillfocusEditRatio8();
	virtual void OnOK();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int action;
public:
	virtual BOOL OnInitDialog();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGFIELDS_H__1221E5E1_EFA8_11D0_9CB7_4C4307C10000__INCLUDED_)

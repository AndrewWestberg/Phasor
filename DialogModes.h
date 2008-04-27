#if !defined(AFX_DIALOGMODES_H__70DDB701_EBB9_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_DIALOGMODES_H__70DDB701_EBB9_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogModes.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogModes dialog

class CDialogModes : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	int m_Modes;
	CDialogModes(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDialogModes)
	enum { IDD = IDD_DIALOG_MODES };
	CButton	m_Radio3;
	CButton	m_Radio2;
	CButton	m_Radio1;
	CString	m_ModeName1;
	CString	m_ModeName2;
	CString	m_ModeName3;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogModes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogModes)
	afx_msg void OnRadio2();
	afx_msg void OnRadio3();
	afx_msg void OnPrev();
	virtual void OnOK();
	afx_msg void OnRadio1();
	afx_msg void OnSetfocusModename1();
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

#endif // !defined(AFX_DIALOGMODES_H__70DDB701_EBB9_11D0_9CB7_4C4307C10000__INCLUDED_)

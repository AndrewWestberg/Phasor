#if !defined(AFX_DIALOGCALL_H__6F0F27A2_D828_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_DIALOGCALL_H__6F0F27A2_D828_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogCall.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogCall dialog

class CDialogCall : public CDialog
{
// Construction
public:
	CDialogCall(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CDialogCall)
	enum { IDD = IDD_DIALOG_CALL };
	CString	m_Call;
	double	m_Frequency;
	UINT	m_Towers;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogCall)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogCall)
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGCALL_H__6F0F27A2_D828_11D0_9CB7_4C4307C10000__INCLUDED_)

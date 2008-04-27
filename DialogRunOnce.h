#if !defined(AFX_DIALOGRUNONCE_H__AB1E02D1_9A91_11D2_BFB1_00600806E94D__INCLUDED_)
#define AFX_DIALOGRUNONCE_H__AB1E02D1_9A91_11D2_BFB1_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogRunOnce.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogRunOnce dialog

class CDialogRunOnce : public CDialog
{
// Construction
public:
	CDialogRunOnce(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CDialogRunOnce)
	enum { IDD = IDD_DIALOG_RUNONCE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogRunOnce)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogRunOnce)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGRUNONCE_H__AB1E02D1_9A91_11D2_BFB1_00600806E94D__INCLUDED_)

#if !defined(AFX_DIALOGTLINE_H__8729D681_F08F_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_DIALOGTLINE_H__8729D681_F08F_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogTline.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogTline dialog

class CDialogTline : public CDialog
{
// Construction
public:
	CDialogTline(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;
	int m_Towers;
	double m_Ratio[9];
// Dialog Data
	//{{AFX_DATA(CDialogTline)
	enum { IDD = IDD_DIALOG_TLINE };
	double	m_Length2;
	double	m_Length1;
	double	m_Length3;
	double	m_Length4;
	double	m_Length5;
	double	m_Length6;
	double	m_Length7;
	double	m_Length8;
	double	m_Velocity1;
	double	m_Velocity2;
	double	m_Velocity3;
	double	m_Velocity4;
	double	m_Velocity5;
	double	m_Velocity6;
	double	m_Velocity7;
	double	m_Velocity8;
	CString	m_Mode;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogTline)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogTline)
	afx_msg void OnPrev();
	virtual BOOL OnInitDialog();
	afx_msg void OnHelp();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int action;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGTLINE_H__8729D681_F08F_11D0_9CB7_4C4307C10000__INCLUDED_)

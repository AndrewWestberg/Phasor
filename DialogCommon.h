#if !defined(AFX_DIALOGCOMMON_H__1C708BC1_BD2D_11D1_8DF9_00600806E94D__INCLUDED_)
#define AFX_DIALOGCOMMON_H__1C708BC1_BD2D_11D1_8DF9_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogCommon.h : header file
//
#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogCommon dialog

class CDialogCommon : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	double FieldRatio[4][9];
	int Modes;
	CString ModeName[4];
	int Towers;
	CDialogCommon(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDialogCommon)
	enum { IDD = IDD_DIALOG_COMMON_COMPONENTS };
	CButton	m_Check8_4;
	CButton	m_Check8_3;
	CButton	m_Check8_2;
	CButton	m_Check8_1;
	CButton	m_Check7_4;
	CButton	m_Check7_3;
	CButton	m_Check7_2;
	CButton	m_Check7_1;
	CButton	m_Check6_4;
	CButton	m_Check6_3;
	CButton	m_Check6_2;
	CButton	m_Check6_1;
	CButton	m_Check5_4;
	CButton	m_Check5_3;
	CButton	m_Check5_2;
	CButton	m_Check5_1;
	CButton	m_Check4_4;
	CButton	m_Check4_3;
	CButton	m_Check4_2;
	CButton	m_Check4_1;
	CButton	m_Check3_4;
	CButton	m_Check3_3;
	CButton	m_Check3_2;
	CButton	m_Check3_1;
	CButton	m_Check2_4;
	CButton	m_Check2_3;
	CButton	m_Check2_2;
	CButton	m_Check2_1;
	CButton	m_Check1_4;
	CButton	m_Check1_3;
	CButton	m_Check1_2;
	CButton	m_Check1_1;
	BOOL	Check1_1;
	BOOL	Check1_2;
	BOOL	Check1_3;
	BOOL	Check1_4;
	BOOL	Check2_1;
	BOOL	Check2_2;
	BOOL	Check2_3;
	BOOL	Check2_4;
	BOOL	Check3_1;
	BOOL	Check3_2;
	BOOL	Check3_3;
	BOOL	Check3_4;
	BOOL	Check4_1;
	BOOL	Check4_2;
	BOOL	Check4_3;
	BOOL	Check4_4;
	BOOL	Check5_1;
	BOOL	Check5_2;
	BOOL	Check5_3;
	BOOL	Check5_4;
	BOOL	Check6_1;
	BOOL	Check6_2;
	BOOL	Check6_3;
	BOOL	Check6_4;
	BOOL	Check7_1;
	BOOL	Check7_2;
	BOOL	Check7_3;
	BOOL	Check7_4;
	BOOL	Check8_1;
	BOOL	Check8_2;
	BOOL	Check8_3;
	BOOL	Check8_4;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogCommon)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogCommon)
	afx_msg void OnPrev();
	afx_msg void OnCheck11();
	afx_msg void OnCheck12();
	afx_msg void OnCheck13();
	afx_msg void OnCheck14();
	virtual BOOL OnInitDialog();
	afx_msg void OnCheck21();
	afx_msg void OnCheck22();
	afx_msg void OnCheck23();
	afx_msg void OnCheck24();
	afx_msg void OnCheck31();
	afx_msg void OnCheck32();
	afx_msg void OnCheck33();
	afx_msg void OnCheck34();
	afx_msg void OnCheck41();
	afx_msg void OnCheck42();
	afx_msg void OnCheck43();
	afx_msg void OnCheck44();
	afx_msg void OnCheck51();
	afx_msg void OnCheck52();
	afx_msg void OnCheck53();
	afx_msg void OnCheck54();
	afx_msg void OnCheck61();
	afx_msg void OnCheck62();
	afx_msg void OnCheck63();
	afx_msg void OnCheck64();
	afx_msg void OnCheck71();
	afx_msg void OnCheck72();
	afx_msg void OnCheck73();
	afx_msg void OnCheck74();
	afx_msg void OnCheck81();
	afx_msg void OnCheck82();
	afx_msg void OnCheck83();
	afx_msg void OnCheck84();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGCOMMON_H__1C708BC1_BD2D_11D1_8DF9_00600806E94D__INCLUDED_)

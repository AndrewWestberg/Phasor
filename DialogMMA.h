#if !defined(AFX_DIALOGMMA_H__D586BA9A_D9BC_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_DIALOGMMA_H__D586BA9A_D9BC_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogMMA.h : header file
//
#include "setdpi.h"
#include "afxwin.h"
/////////////////////////////////////////////////////////////////////////////
// CDialogMMA dialog

class CDialogMMA : public CDialog
{
// Construction
public:
	CDialogMMA(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CDialogMMA)
	enum { IDD = IDD_DIALOG_MMA };
	double	m_Face1;
	double	m_Face2;
	double	m_Face3;
	double	m_Face4;
	double	m_Face5;
	double	m_Face6;
	double	m_Face7;
	double	m_Face8;
	double	m_TopFace1;
	double	m_TopFace2;
	double	m_TopFace3;
	double	m_TopFace4;
	double	m_TopFace5;
	double	m_TopFace6;
	double	m_TopFace7;
	double	m_TopFace8;
	double	m_Height1;
	double	m_Height2;
	double	m_Height3;
	double	m_Height4;
	double	m_Height5;
	double	m_Height6;
	double	m_Height7;
	double	m_Height8;
	double	m_Orientation1;
	double	m_Orientation2;
	double	m_Orientation3;
	double	m_Orientation4;
	double	m_Orientation5;
	double	m_Orientation6;
	double	m_Orientation7;
	double	m_Orientation8;
	double	m_Spacing1;
	double	m_Spacing2;
	double	m_Spacing3;
	double	m_Spacing4;
	double	m_Spacing5;
	double	m_Spacing6;
	double	m_Spacing7;
	double	m_Spacing8;
	double	m_Velocity1;
	double	m_Velocity2;
	double	m_Velocity3;
	double	m_Velocity4;
	double	m_Velocity5;
	double	m_Velocity6;
	double	m_Velocity7;
	double	m_Velocity8;
	UINT	m_Towers;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogMMA)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogMMA)
	afx_msg void OnSetfocusEditHeight1();
	afx_msg void OnKillfocusEditFace1();
	afx_msg void OnKillfocusEditHeight1();
	afx_msg void OnIDPrev();
	virtual void OnOK();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int action;
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnEnKillfocusEditVelocity1();
	afx_msg void OnEnKillfocusEditTopface1();
	CEdit m_TopFace1Edit;
	afx_msg void OnEnSetfocusEditTopface1();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGMMA_H__D586BA9A_D9BC_11D0_9CB7_4C4307C10000__INCLUDED_)

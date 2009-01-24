#if !defined(AFX_DIALOGTLINEADJUST_H__10CEC970_CB6B_4003_B378_6B8EFD2272F2__INCLUDED_)
#define AFX_DIALOGTLINEADJUST_H__10CEC970_CB6B_4003_B378_6B8EFD2272F2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DialogTLineAdjust.h : header file
//

#include "setdpi.h"

/////////////////////////////////////////////////////////////////////////////
// CDialogTLineAdjust dialog

class CDialogTLineAdjust : public CDialog
{
// Construction
public:
	CPhasorType* p_Phasor;
	CDialogTLineAdjust(CWnd* pParent = NULL);   // standard constructor
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CDialogTLineAdjust)
	enum { IDD = IDD_DIALOG_TLINE_ADJUSTMENT };
	double	m_TLinePhase1;
	double	m_TLinePhase2;
	double	m_TLinePhase3;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogTLineAdjust)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogTLineAdjust)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnPrev();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int action;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGTLINEADJUST_H__10CEC970_CB6B_4003_B378_6B8EFD2272F2__INCLUDED_)

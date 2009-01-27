#pragma once

#include "setdpi.h"
#include "afxwin.h"


// CLoginDialog dialog

class CLoginDialog : public CDialog
{
	DECLARE_DYNAMIC(CLoginDialog)

public:
	CLoginDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CLoginDialog();

// Dialog Data
	enum { IDD = IDD_DIALOG_LOGIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CSetDPI dpi;

	CString m_Email;
	CString m_Password;
	CString m_CorpId;
	afx_msg void OnBnClickedButtonRegister();
	CString m_Error;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedCheck1();
	BOOL m_ForgotPassword;
	afx_msg void OnBnClickedButtonProxy();
};

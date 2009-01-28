#pragma once

#include "setdpi.h"


// CProxyDialog dialog

class CProxyDialog : public CDialog
{
	DECLARE_DYNAMIC(CProxyDialog)

public:
	CProxyDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CProxyDialog();

// Dialog Data
	enum { IDD = IDD_DIALOG_PROXY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CSetDPI dpi;
	CString m_Host;
	int m_Port;
	CString m_User;
	CString m_Pass;
	afx_msg void OnBnClickedButtonClear();
	virtual BOOL OnInitDialog();
};

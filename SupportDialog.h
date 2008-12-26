#pragma once


// CSupportDialog dialog

class CSupportDialog : public CDialog
{
	DECLARE_DYNAMIC(CSupportDialog)

public:
	CSupportDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CSupportDialog();

// Dialog Data
	enum { IDD = IDD_DIALOG_SUPPORT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonSend();
};

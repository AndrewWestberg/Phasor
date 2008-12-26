#pragma once


// CRegisterDialog dialog

class CRegisterDialog : public CDialog
{
	DECLARE_DYNAMIC(CRegisterDialog)

public:
	CRegisterDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRegisterDialog();

// Dialog Data
	enum { IDD = IDD_DIALOG_REGISTER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	virtual void OnOK();
public:
	CString m_Email;
	CString m_Password;
	CString m_Firstname;
	CString m_Lastname;
	CString m_Phone;
	CString m_Address1;
	CString m_Address2;
	CString m_City;
	CString m_State;
	CString m_Zip;
	CString m_Country;
	CString m_Company;
protected:
	virtual void OnCancel();
};

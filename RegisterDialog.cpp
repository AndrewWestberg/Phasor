// RegisterDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "RegisterDialog.h"


// CRegisterDialog dialog

IMPLEMENT_DYNAMIC(CRegisterDialog, CDialog)

CRegisterDialog::CRegisterDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CRegisterDialog::IDD, pParent)
	, m_Email(_T(""))
	, m_Password(_T(""))
	, m_Firstname(_T(""))
	, m_Lastname(_T(""))
	, m_Phone(_T(""))
	, m_Address1(_T(""))
	, m_Address2(_T(""))
	, m_City(_T(""))
	, m_State(_T(""))
	, m_Zip(_T(""))
	, m_Country(_T(""))
	, m_Company(_T(""))
{

}

CRegisterDialog::~CRegisterDialog()
{
}

void CRegisterDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLoginDialog)
	DDX_Text(pDX, IDC_EDIT_EMAIL, m_Email);
	DDV_MaxChars(pDX, m_Email, 100);
	DDX_Text(pDX, IDC_EDIT_PWD, m_Password);
	DDV_MaxChars(pDX, m_Password, 100);
	DDX_Text(pDX, IDC_EDIT_FIRSTNAME, m_Firstname);
	DDV_MaxChars(pDX, m_Firstname, 100);
	DDX_Text(pDX, IDC_EDIT_LASTNAME, m_Lastname);
	DDV_MaxChars(pDX, m_Lastname, 100);
	DDX_Text(pDX, IDC_EDIT_PHONE, m_Phone);
	DDV_MaxChars(pDX, m_Phone, 50);
	DDX_Text(pDX, IDC_EDIT_ADDRESS1, m_Address1);
	DDV_MaxChars(pDX, m_Address1, 300);
	DDX_Text(pDX, IDC_EDIT_ADDRESS2, m_Address2);
	DDV_MaxChars(pDX, m_Address2, 300);
	DDX_Text(pDX, IDC_EDIT_CITY, m_City);
	DDV_MaxChars(pDX, m_City, 50);
	DDX_Text(pDX, IDC_EDIT_STATE, m_State);
	DDV_MaxChars(pDX, m_State, 50);
	DDX_Text(pDX, IDC_EDIT_ZIP, m_Zip);
	DDV_MaxChars(pDX, m_Zip, 20);
	DDX_Text(pDX, IDC_EDIT_COUNTRY, m_Country);
	DDV_MaxChars(pDX, m_Country, 50);
	DDX_Text(pDX, IDC_EDIT_COMPANY, m_Company);
	DDV_MaxChars(pDX, m_Company, 100);
	//}}AFX_DATA_MAP

}


BEGIN_MESSAGE_MAP(CRegisterDialog, CDialog)
END_MESSAGE_MAP()


// CRegisterDialog message handlers

void CRegisterDialog::OnOK()
{
	UpdateData(TRUE);
	int ret = createUser((char *)(LPCTSTR)m_Email, (char *)(LPCTSTR)m_Password, (char *)(LPCTSTR)m_Firstname, (char *)(LPCTSTR)m_Lastname, (char *)(LPCTSTR)m_Phone, (char *)(LPCTSTR)m_Address1, (char *)(LPCTSTR)m_Address2, (char *)(LPCTSTR)m_City, (char *)(LPCTSTR)m_State, (char *)(LPCTSTR)m_Zip, (char *)(LPCTSTR)m_Country, (char *)(LPCTSTR)m_Company, "LIC-westberg", "", PHASOR_VERSION, "Phasor Professional", CONFIRM_MAIL_LINKONLY, NULL);

	AfxMessageBox(getErrorText(ret), MB_ICONINFORMATION | MB_OK);

	//don't call ok because that closes the dialog box.  make them click "back to login" instead
	//CDialog::OnOK();
}

void CRegisterDialog::OnCancel()
{
	UpdateData(TRUE);
	CDialog::OnCancel();
}

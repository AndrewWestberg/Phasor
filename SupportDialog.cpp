// SupportDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "SupportDialog.h"


// CSupportDialog dialog

IMPLEMENT_DYNAMIC(CSupportDialog, CDialog)

CSupportDialog::CSupportDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CSupportDialog::IDD, pParent)
{

}

CSupportDialog::~CSupportDialog()
{
}

void CSupportDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSupportDialog, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_SEND, &CSupportDialog::OnBnClickedButtonSend)
END_MESSAGE_MAP()


void CSupportDialog::OnBnClickedButtonSend()
{
	CString subject;
	CString message;
	GetDlgItemText(IDC_EDIT_SUBJECT, subject);
	GetDlgItemText(IDC_EDIT_MESSAGE, message);

	CString Section;
	Section.LoadString(IDS_REG_SECTION);
	CString Entry;
	Entry.LoadString(IDS_REG_EMAIL);
	CString sender = AfxGetApp()->GetProfileString(Section, Entry, "");

	int ret = emailSupport(PHASOR_VERSION, PHASOR_PRODUCT, (char*)(LPCTSTR)sender, SUPPORT_TECH,(char*)(LPCTSTR)(subject+CString("\n\n")+message));

	if(ret == RESPONSE_OK)
	{
		AfxMessageBox("Send Successful.", MB_ICONINFORMATION | MB_OK);
		EndDialog(IDOK);
	}
	else
		AfxMessageBox(getErrorText(ret));
}

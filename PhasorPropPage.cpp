// PhasorPropPage.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "PhasorPropPage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPhasorPropPage property page

IMPLEMENT_DYNCREATE(CPhasorPropPage, CPropertyPage)

CPhasorPropPage::CPhasorPropPage() : CPropertyPage(CPhasorPropPage::IDD)
{
	//{{AFX_DATA_INIT(CPhasorPropPage)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CPhasorPropPage::~CPhasorPropPage()
{
}

void CPhasorPropPage::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPhasorPropPage)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPhasorPropPage, CPropertyPage)
	//{{AFX_MSG_MAP(CPhasorPropPage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPhasorPropPage message handlers

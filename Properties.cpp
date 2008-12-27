// Properties.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Properties.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPhasorProperties

IMPLEMENT_DYNAMIC(CPhasorProperties, CPropertySheet)

CPhasorProperties::CPhasorProperties(CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION1, pWndParent)
{
	// Add all of the property pages here.  Note that
	// the order that they appear in here will be
	// the order they appear in on screen.  By default,
	// the first page of the set is the active one.
	// One way to make a different property page the 
	// active one is to call SetActivePage().

	AddPage(&m_Design);
	AddPage(&m_Accessories);
	AddPage(&m_PwrDiv);
}

CPhasorProperties::~CPhasorProperties()
{
}


BEGIN_MESSAGE_MAP(CPhasorProperties, CPropertySheet)
	//{{AFX_MSG_MAP(CPhasorProperties)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_HELP, &CPhasorProperties::OnHelp)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPhasorProperties message handlers



void CPhasorProperties::OnHelp()
{
	int pageIndex = GetActiveIndex();
	switch(pageIndex)
	{
		case 0:
			//display design help
			::HtmlHelp(NULL, "Phasor.chm::/html/phas8nqm.htm", HH_DISPLAY_TOPIC, 0);
		break;
		case 1:
			//display accessories help
			::HtmlHelp(NULL, "Phasor.chm::/html/phas122b.htm", HH_DISPLAY_TOPIC, 0);
		break;
		case 2:
			//display power div help
			::HtmlHelp(NULL, "Phasor.chm::/html/phas8bw3.htm", HH_DISPLAY_TOPIC, 0);
		break;
	}
}
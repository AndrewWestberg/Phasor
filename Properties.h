// Properties.h : header file
//
// This class defines custom modal property sheet 
// CPhasorProperties.
 
#ifndef __PROPERTIES_H__
#define __PROPERTIES_H__

#include "Pages.h"

/////////////////////////////////////////////////////////////////////////////
// CPhasorProperties

class CPhasorProperties : public CPropertySheet
{
	DECLARE_DYNAMIC(CPhasorProperties)

// Construction
public:
	CPhasorProperties(CWnd* pWndParent = NULL);

// Attributes
public:
	CPropAccessories m_Accessories;
	CPropDesign m_Design;
	CPropPwrDivTypes m_PwrDiv;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPhasorProperties)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPhasorProperties();

// Generated message map functions
protected:
	//{{AFX_MSG(CPhasorProperties)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnHelp();
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __PROPERTIES_H__

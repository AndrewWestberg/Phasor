#if !defined(AFX_PHASORPROPPAGE_H__858C8BE1_F60E_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_PHASORPROPPAGE_H__858C8BE1_F60E_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PhasorPropPage.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPhasorPropPage dialog

class CPhasorPropPage : public CPropertyPage
{
	DECLARE_DYNCREATE(CPhasorPropPage)

// Construction
public:
	CPhasorPropPage();
	~CPhasorPropPage();

// Dialog Data
	//{{AFX_DATA(CPhasorPropPage)
	enum { IDD = IDD_PROPPAGE_LARGE };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPhasorPropPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPhasorPropPage)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PHASORPROPPAGE_H__858C8BE1_F60E_11D0_9CB7_4C4307C10000__INCLUDED_)

// Phasor.h : main header file for the PHASOR application
//

#if !defined(AFX_PHASOR_H__ECEAE045_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_PHASOR_H__ECEAE045_D76C_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols
/////////////////////////////////////////////////////////////////////////////
// CPhasorApp:
// See Phasor.cpp for the implementation of this class
//

#define NUMVIEWS 2

class CPhasorApp : public CWinApp
{
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CPhasorApp();
    CView * SwitchView( UINT nIndex );    // Switch between views

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPhasorApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CPhasorApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnFileImportpp2();

private:
	int DoNitroLMLogin(const char *message=NULL);

protected:
    CView * m_pViews[NUMVIEWS];
    // Index to current view
    UINT m_nCurView;    

public:
	virtual int ExitInstance();
	afx_msg void OnFileReleaselicense();
	afx_msg void OnHelpContactsupport();
	afx_msg void OnHelpCheckforupdates();
private:
	void CheckForUpdates(bool trayOnly);
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
};


/////////////////////////////////////////////////////////////////////////////


//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PHASOR_H__ECEAE045_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)

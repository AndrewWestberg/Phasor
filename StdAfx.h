// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__ECEAE047_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_STDAFX_H__ECEAE047_D76C_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define WINVER 0x0500 //windows 2000 and later
#define NTDDI_VERSION NTDDI_WIN2K

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxpriv.h>
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#include <Softpub.h>
#include <wincrypt.h>
#include <wintrust.h>

#include "nlm_commands.h"
#include "nlm_constants.h"
#include <afxhtml.h>

#define PHASOR_PRODUCT "920ScqM1rKHUVKwm6EZ8"
#define PHASOR_VERSION "212"

#include <gdiplus.h>

using namespace Gdiplus;
#pragma comment(lib, "gdiplus.lib")

#endif // !defined(AFX_STDAFX_H__ECEAE047_D76C_11D0_9CB7_4C4307C10000__INCLUDED_)

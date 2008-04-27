// Pages.h : header file
//

#ifndef __PAGES_H__
#define __PAGES_H__

#include "setdpi.h"
/////////////////////////////////////////////////////////////////////////////
// CPropAccessories dialog

class CPropAccessories : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropAccessories)

// Construction
public:
	CSetDPI dpi;
	int Choke;
	int Metering;
	int Sampling;
	CPropAccessories();
	~CPropAccessories();

// Dialog Data
	//{{AFX_DATA(CPropAccessories)
	enum { IDD = IDD_PROPPAGE_ACCESSORIES };
	CComboBox	m_ComboCoilDBase;
	BOOL	m_CheckCommonPoint;
	BOOL	m_CheckCommonPointBridge;
	BOOL	m_CheckCommonPointTee;
	BOOL	m_CheckMainAux;
	BOOL	m_CheckPShifter;
	BOOL	m_CheckTline;
	CString	m_CoilDatabase;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropAccessories)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropAccessories)
	afx_msg void OnRadioDelta();
	afx_msg void OnRadioNochoke();
	afx_msg void OnRadioNometering();
	afx_msg void OnRadioSdc();
	afx_msg void OnRadioThermocouple();
	afx_msg void OnRadioTlc();
	afx_msg void OnRadioTCT();
	afx_msg void OnRadioLoops();
	virtual BOOL OnInitDialog();
	afx_msg void OnDefaults();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CPropDesign dialog

class CPropDesign : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropDesign)

// Construction
public:
	CSetDPI dpi;
	int mod;
	int var;
	int saf;
	CPropDesign();
	~CPropDesign();

// Dialog Data
	//{{AFX_DATA(CPropDesign)
	enum { IDD = IDD_PROPPAGE_DESIGN };
	CSpinButtonCtrl	m_SpinVariation;
	CSpinButtonCtrl	m_SpinSafety;
	CSpinButtonCtrl	m_SpinModulation;
	int		m_Modulation;
	int		m_Safety;
	int		m_Variation;
	double	m_SFactor1;
	double	m_SFactor2;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropDesign)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropDesign)
	afx_msg void OnChangeEditVoltage();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditVariation();
	afx_msg void OnDefaults();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	BOOL check;
};


/////////////////////////////////////////////////////////////////////////////
// CPropPwrDivTypes dialog

class CPropPwrDivTypes : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropPwrDivTypes)

// Construction
public:
	CSetDPI dpi;
	CPropPwrDivTypes();
	~CPropPwrDivTypes();

// Dialog Data
	//{{AFX_DATA(CPropPwrDivTypes)
	enum { IDD = IDD_PROPPAGE_PWRDIV };
	CComboBox	m_ComboDivTypes;
	CString	m_DivTypes;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropPwrDivTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropPwrDivTypes)
	afx_msg void OnDefaults();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};



#endif // __PAGES_H__

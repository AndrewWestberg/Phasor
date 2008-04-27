#if !defined(AFX_DIALOGPHASING_H__E4B02E51_0AAE_11D1_81D9_1ACB83000000__INCLUDED_)
#define AFX_DIALOGPHASING_H__E4B02E51_0AAE_11D1_81D9_1ACB83000000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DialogPhasing.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CDialogPhasing dialog
#include "setdpi.h"
class CDialogPhasing : public CDialog
{
// Construction
public:
	CSetDPI dpi;
	CString title;
	Cmplx BusImped;
	double uhmutual[9];
	double uhbottom[9];
	double uhtop[9];
	int uh;
	Cmplx finpdz[9];
	int CoilDBase;
	int PwrDivider;
	int towers;
	Cmplx DriveCurrent[9];
	Cmplx DriveImpedance[9];
	double FieldRatio[9];
	double TlinePhase[9];
	double TowerPower[9];
	double Frequency;
	int hipower;
	BOOL BeenCalculated;
	BOOL singletower;
	//void Display();
	CDialogPhasing(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDialogPhasing)
	enum { IDD = IDD_DIALOG_PHASING };
	CComboBox	m_uh;
	CComboBox	m_PDControl8;
	CComboBox	m_PDControl7;
	CComboBox	m_PDControl6;
	CComboBox	m_PDControl5;
	CComboBox	m_PDControl4;
	CComboBox	m_PDControl3;
	CComboBox	m_PDControl1;
	CComboBox	m_PDControl2;
	double	m_ACU1;
	double	m_ACU2;
	double	m_ACU3;
	double	m_ACU4;
	double	m_ACU5;
	double	m_ACU6;
	double	m_ACU7;
	double	m_ACU8;
	double	m_CPTee;
	double	m_PDPhase2;
	double	m_PDPhase1;
	double	m_PDPhase3;
	double	m_PDPhase4;
	double	m_PDPhase5;
	double	m_PDPhase6;
	double	m_PDPhase7;
	double	m_PDPhase8;
	double	m_PShifter1;
	double	m_PShifter2;
	double	m_PShifter3;
	double	m_PShifter4;
	double	m_PShifter5;
	double	m_PShifter6;
	double	m_PShifter7;
	double	m_PShifter8;
	CString	m_PDType2;
	CString	m_PDType1;
	CString	m_PDType3;
	CString	m_PDType4;
	CString	m_PDType5;
	CString	m_PDType6;
	CString	m_PDType7;
	CString	m_PDType8;
	int		m_BusPhase;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDialogPhasing)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDialogPhasing)
	afx_msg void OnSetfocusEditCptee();
	afx_msg void OnPrev();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnKillfocusEditPshifter1();
	afx_msg void OnKillfocusEditPshifter2();
	afx_msg void OnKillfocusEditPshifter3();
	afx_msg void OnKillfocusEditPshifter4();
	afx_msg void OnKillfocusEditPshifter5();
	afx_msg void OnKillfocusEditPshifter6();
	afx_msg void OnKillfocusEditPshifter7();
	afx_msg void OnKillfocusEditPshifter8();
	afx_msg void OnKillfocusEditAcu1();
	afx_msg void OnKillfocusEditAcu2();
	afx_msg void OnKillfocusEditAcu3();
	afx_msg void OnKillfocusEditAcu4();
	afx_msg void OnKillfocusEditAcu5();
	afx_msg void OnKillfocusEditAcu6();
	afx_msg void OnKillfocusEditAcu7();
	afx_msg void OnKillfocusEditAcu8();
	afx_msg void OnKillfocusEditPdphase1();
	afx_msg void OnKillfocusEditPdphase2();
	afx_msg void OnKillfocusEditPdphase3();
	afx_msg void OnKillfocusEditPdphase4();
	afx_msg void OnKillfocusEditPdphase5();
	afx_msg void OnKillfocusEditPdphase6();
	afx_msg void OnKillfocusEditPdphase7();
	afx_msg void OnKillfocusEditPdphase8();
	afx_msg void OnInitialvalues();
	afx_msg void OnChangeEditCptee();
	afx_msg void OnCloseupPdtype2();
	afx_msg void OnCloseupPdtype1();
	afx_msg void OnCloseupPdtype3();
	afx_msg void OnCloseupPdtype4();
	afx_msg void OnCloseupPdtype5();
	afx_msg void OnCloseupPdtype6();
	afx_msg void OnCloseupPdtype7();
	afx_msg void OnCloseupPdtype8();
	afx_msg void OnKillfocusEditBusphase();
	afx_msg void OnCloseupUh();
	afx_msg void OnHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void PwrDiv(double Frequency, double PDImpedhi, int uh, double TowerPowerhi, 
							double TowerPower, double& shuntphase, double& uhtop, double& uhbottom, 
							double& uhmutual, Cmplx& PDImped);
	void CalcInitialValues();
	void Display();
	int action;
	
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGPHASING_H__E4B02E51_0AAE_11D1_81D9_1ACB83000000__INCLUDED_)

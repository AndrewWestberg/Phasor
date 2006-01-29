#pragma once


// CDialogAnalysisFreq dialog

class CDialogAnalysisFreq : public CDialog
{
	DECLARE_DYNAMIC(CDialogAnalysisFreq)

public:
	CDialogAnalysisFreq(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDialogAnalysisFreq();

// Dialog Data
	enum { IDD = IDD_DIALOG_ANALYSISFREQ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int m_AnalysisFrequency;
	afx_msg void OnBnClickedPrev();
};

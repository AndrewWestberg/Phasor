// DialogAnalysisFreq.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogAnalysisFreq.h"
#include ".\dialoganalysisfreq.h"


// CDialogAnalysisFreq dialog

IMPLEMENT_DYNAMIC(CDialogAnalysisFreq, CDialog)
CDialogAnalysisFreq::CDialogAnalysisFreq(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogAnalysisFreq::IDD, pParent)
	, m_AnalysisFrequency(0)
{
}

CDialogAnalysisFreq::~CDialogAnalysisFreq()
{
}

void CDialogAnalysisFreq::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_CBIndex(pDX, IDC_EDIT_ANALYSIS_FREQ, m_AnalysisFrequency);
}


BEGIN_MESSAGE_MAP(CDialogAnalysisFreq, CDialog)
	ON_BN_CLICKED(IDPREV, OnBnClickedPrev)
END_MESSAGE_MAP()


// CDialogAnalysisFreq message handlers

void CDialogAnalysisFreq::OnBnClickedPrev()
{
	UpdateData(TRUE);
	EndDialog(IDPREV);	
}

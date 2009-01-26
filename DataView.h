#pragma once

#ifdef _WIN32_WCE
#error "CHtmlView is not supported for Windows CE."
#endif 

#include <afxhtml.h>		// MFC support for html view
#include "PhasorDoc.h"

// CDataView html view

class CDataView : public CHtmlView
{
public:
	CDataView();           // protected constructor used by dynamic creation
	virtual ~CDataView();

	void Refresh();

protected:
	DECLARE_DYNCREATE(CDataView)

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();

private:
	struct counterstruct{
		CString Description;
		int count;
	}partcount[696];
	char towercoilLabels[16][5];
	char fileName[500];
	int part;
	CString label;
	void RealizeTowerCoilLabels();
	CString & getL(CString &label, BOOL flag=FALSE);
	CString & getC(CString &label,int x=0, BOOL resetflag=FALSE,BOOL incflag=TRUE);
	void CountPart(CPhasorDoc *pDoc,int x, int num=1,char *comp=0);

protected:
	void DrawView1(CPhasorDoc *pDoc);
	void DrawView6(CPhasorDoc *pDoc);
};



// DialogMMA.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogMMA.h"
#include "math.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogMMA dialog


CDialogMMA::CDialogMMA(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogMMA::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDialogMMA)
	m_Face1 = 0.0;
	m_Face2 = 0.0;
	m_Face3 = 0.0;
	m_Face4 = 0.0;
	m_Face5 = 0.0;
	m_Face6 = 0.0;
	m_Face7 = 0.0;
	m_Face8 = 0.0;
	m_TopFace1 = 0.0;
	m_TopFace2 = 0.0;
	m_TopFace3 = 0.0;
	m_TopFace4 = 0.0;
	m_TopFace5 = 0.0;
	m_TopFace6 = 0.0;
	m_TopFace7 = 0.0;
	m_TopFace8 = 0.0;
	m_Height1 = 0.0;
	m_Height2 = 0.0;
	m_Height3 = 0.0;
	m_Height4 = 0.0;
	m_Height5 = 0.0;
	m_Height6 = 0.0;
	m_Height7 = 0.0;
	m_Height8 = 0.0;
	m_Orientation1 = 0.0;
	m_Orientation2 = 0.0;
	m_Orientation3 = 0.0;
	m_Orientation4 = 0.0;
	m_Orientation5 = 0.0;
	m_Orientation6 = 0.0;
	m_Orientation7 = 0.0;
	m_Orientation8 = 0.0;
	m_Spacing1 = 0.0;
	m_Spacing2 = 0.0;
	m_Spacing3 = 0.0;
	m_Spacing4 = 0.0;
	m_Spacing5 = 0.0;
	m_Spacing6 = 0.0;
	m_Spacing7 = 0.0;
	m_Spacing8 = 0.0;
	m_Velocity1 = 0.0;
	m_Velocity2 = 0.0;
	m_Velocity3 = 0.0;
	m_Velocity4 = 0.0;
	m_Velocity5 = 0.0;
	m_Velocity6 = 0.0;
	m_Velocity7 = 0.0;
	m_Velocity8 = 0.0;
	m_Towers = 0;
	//}}AFX_DATA_INIT
	action=1;
}


void CDialogMMA::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogMMA)
	DDX_Text(pDX, IDC_EDIT_FACE1, m_Face1);
	DDX_Text(pDX, IDC_EDIT_FACE2, m_Face2);
	DDX_Text(pDX, IDC_EDIT_FACE3, m_Face3);
	DDX_Text(pDX, IDC_EDIT_FACE4, m_Face4);
	DDX_Text(pDX, IDC_EDIT_FACE5, m_Face5);
	DDX_Text(pDX, IDC_EDIT_FACE6, m_Face6);
	DDX_Text(pDX, IDC_EDIT_FACE7, m_Face7);
	DDX_Text(pDX, IDC_EDIT_FACE8, m_Face8);
	DDX_Text(pDX, IDC_EDIT_TOPFACE1, m_TopFace1);
	DDX_Text(pDX, IDC_EDIT_TOPFACE2, m_TopFace2);
	DDX_Text(pDX, IDC_EDIT_TOPFACE3, m_TopFace3);
	DDX_Text(pDX, IDC_EDIT_TOPFACE4, m_TopFace4);
	DDX_Text(pDX, IDC_EDIT_TOPFACE5, m_TopFace5);
	DDX_Text(pDX, IDC_EDIT_TOPFACE6, m_TopFace6);
	DDX_Text(pDX, IDC_EDIT_TOPFACE7, m_TopFace7);
	DDX_Text(pDX, IDC_EDIT_TOPFACE8, m_TopFace8);
	DDX_Text(pDX, IDC_EDIT_HEIGHT1, m_Height1);
	DDX_Text(pDX, IDC_EDIT_HEIGHT2, m_Height2);
	DDX_Text(pDX, IDC_EDIT_HEIGHT3, m_Height3);
	DDX_Text(pDX, IDC_EDIT_HEIGHT4, m_Height4);
	DDX_Text(pDX, IDC_EDIT_HEIGHT5, m_Height5);
	DDX_Text(pDX, IDC_EDIT_HEIGHT6, m_Height6);
	DDX_Text(pDX, IDC_EDIT_HEIGHT7, m_Height7);
	DDX_Text(pDX, IDC_EDIT_HEIGHT8, m_Height8);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION1, m_Orientation1);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION2, m_Orientation2);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION3, m_Orientation3);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION4, m_Orientation4);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION5, m_Orientation5);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION6, m_Orientation6);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION7, m_Orientation7);
	DDX_Text(pDX, IDC_EDIT_ORIENTATION8, m_Orientation8);
	DDX_Text(pDX, IDC_EDIT_SPACING1, m_Spacing1);
	DDX_Text(pDX, IDC_EDIT_SPACING2, m_Spacing2);
	DDX_Text(pDX, IDC_EDIT_SPACING3, m_Spacing3);
	DDX_Text(pDX, IDC_EDIT_SPACING4, m_Spacing4);
	DDX_Text(pDX, IDC_EDIT_SPACING5, m_Spacing5);
	DDX_Text(pDX, IDC_EDIT_SPACING6, m_Spacing6);
	DDX_Text(pDX, IDC_EDIT_SPACING7, m_Spacing7);
	DDX_Text(pDX, IDC_EDIT_SPACING8, m_Spacing8);
	DDX_Text(pDX, IDC_EDIT_VELOCITY1, m_Velocity1);
	DDX_Text(pDX, IDC_EDIT_VELOCITY2, m_Velocity2);
	DDX_Text(pDX, IDC_EDIT_VELOCITY3, m_Velocity3);
	DDX_Text(pDX, IDC_EDIT_VELOCITY4, m_Velocity4);
	DDX_Text(pDX, IDC_EDIT_VELOCITY5, m_Velocity5);
	DDX_Text(pDX, IDC_EDIT_VELOCITY6, m_Velocity6);
	DDX_Text(pDX, IDC_EDIT_VELOCITY7, m_Velocity7);
	DDX_Text(pDX, IDC_EDIT_VELOCITY8, m_Velocity8);
	DDX_Text(pDX, IDC_EDIT_TOWERS, m_Towers);
	//}}AFX_DATA_MAP
	if((pDX->m_bSaveAndValidate) && (action==1))
	{ 
		//validate tower 1
		DDX_Text(pDX, IDC_EDIT_HEIGHT1, m_Height1);
		DDV_MinMaxDouble(pDX, m_Height1, 20., 360.);
		DDX_Text(pDX, IDC_EDIT_SPACING1, m_Spacing1);
		DDV_MinMaxDouble(pDX, m_Spacing1, 0., 2000.);
		DDX_Text(pDX, IDC_EDIT_ORIENTATION1, m_Orientation1);
		DDV_MinMaxDouble(pDX, m_Orientation1, -360., 360.);
		DDX_Text(pDX, IDC_EDIT_FACE1, m_Face1);
		DDV_MinMaxDouble(pDX, m_Face1, .01, 1000.);
		DDX_Text(pDX, IDC_EDIT_TOPFACE1, m_TopFace1);
		DDV_MinMaxDouble(pDX, m_TopFace1, .01, 1000.);
		DDX_Text(pDX, IDC_EDIT_VELOCITY1, m_Velocity1);
		DDV_MinMaxDouble(pDX, m_Velocity1, .75, 1.34);

		if (m_Towers > 1) // validate tower 2
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT2, m_Height2);
			DDV_MinMaxDouble(pDX, m_Height2, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING2, m_Spacing2);
			DDV_MinMaxDouble(pDX, m_Spacing2, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION2, m_Orientation2);
			DDV_MinMaxDouble(pDX, m_Orientation2, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE2, m_Face2);
			DDV_MinMaxDouble(pDX, m_Face2, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE2, m_TopFace2);
			DDV_MinMaxDouble(pDX, m_TopFace2, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY2, m_Velocity2);
			DDV_MinMaxDouble(pDX, m_Velocity2, .75, 1.34);
		}//end validate tower 2
		if (m_Towers > 2) // validate tower 3
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT3, m_Height3);
			DDV_MinMaxDouble(pDX, m_Height3, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING3, m_Spacing3);
			DDV_MinMaxDouble(pDX, m_Spacing3, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION3, m_Orientation3);
			DDV_MinMaxDouble(pDX, m_Orientation3, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE3, m_Face3);
			DDV_MinMaxDouble(pDX, m_Face3, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE3, m_TopFace3);
			DDV_MinMaxDouble(pDX, m_TopFace3, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY3, m_Velocity3);
			DDV_MinMaxDouble(pDX, m_Velocity3, .75, 1.34);
		}//end validate tower 3
		if (m_Towers > 3) // validate tower 4
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT4, m_Height4);
			DDV_MinMaxDouble(pDX, m_Height4, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING4, m_Spacing4);
			DDV_MinMaxDouble(pDX, m_Spacing4, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION4, m_Orientation4);
			DDV_MinMaxDouble(pDX, m_Orientation4, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE4, m_Face4);
			DDV_MinMaxDouble(pDX, m_Face4, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE4, m_TopFace4);
			DDV_MinMaxDouble(pDX, m_TopFace4, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY4, m_Velocity4);
			DDV_MinMaxDouble(pDX, m_Velocity4, .75, 1.34);
		}//end validate tower 4
		if (m_Towers > 4) // validate tower 5
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT5, m_Height5);
			DDV_MinMaxDouble(pDX, m_Height5, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING5, m_Spacing5);
			DDV_MinMaxDouble(pDX, m_Spacing5, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION5, m_Orientation5);
			DDV_MinMaxDouble(pDX, m_Orientation5, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE5, m_Face5);
			DDV_MinMaxDouble(pDX, m_Face5, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE5, m_TopFace5);
			DDV_MinMaxDouble(pDX, m_TopFace5, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY5, m_Velocity5);
			DDV_MinMaxDouble(pDX, m_Velocity5, .75, 1.34);
		}//end validate tower 5
		if (m_Towers > 5) // validate tower 6
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT6, m_Height6);
			DDV_MinMaxDouble(pDX, m_Height6, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING6, m_Spacing6);
			DDV_MinMaxDouble(pDX, m_Spacing6, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION6, m_Orientation6);
			DDV_MinMaxDouble(pDX, m_Orientation6, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE6, m_Face6);
			DDV_MinMaxDouble(pDX, m_Face6, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE6, m_TopFace6);
			DDV_MinMaxDouble(pDX, m_TopFace6, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY6, m_Velocity6);
			DDV_MinMaxDouble(pDX, m_Velocity6, .75, 1.34);
		}//end validate tower 6
		if (m_Towers > 6) // validate tower 7
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT7, m_Height7);
			DDV_MinMaxDouble(pDX, m_Height7, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING7, m_Spacing7);
			DDV_MinMaxDouble(pDX, m_Spacing7, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION7, m_Orientation7);
			DDV_MinMaxDouble(pDX, m_Orientation7, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE7, m_Face7);
			DDV_MinMaxDouble(pDX, m_Face7, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE7, m_TopFace7);
			DDV_MinMaxDouble(pDX, m_TopFace7, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY7, m_Velocity7);
			DDV_MinMaxDouble(pDX, m_Velocity7, .75, 1.34);
		}//end validate tower 7
		if (m_Towers > 7) // validate tower 8
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT8, m_Height8);
			DDV_MinMaxDouble(pDX, m_Height8, 20., 360.);
			DDX_Text(pDX, IDC_EDIT_SPACING8, m_Spacing8);
			DDV_MinMaxDouble(pDX, m_Spacing8, 0., 2000.);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION8, m_Orientation8);
			DDV_MinMaxDouble(pDX, m_Orientation8, -360., 360.);
			DDX_Text(pDX, IDC_EDIT_FACE8, m_Face8);
			DDV_MinMaxDouble(pDX, m_Face8, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_TOPFACE8, m_TopFace8);
			DDV_MinMaxDouble(pDX, m_TopFace8, .01, 1000.);
			DDX_Text(pDX, IDC_EDIT_VELOCITY8, m_Velocity8);
			DDV_MinMaxDouble(pDX, m_Velocity8, .75, 1.34);
		}//end validate tower 8
		double t1[8]={m_Spacing1, m_Spacing2, m_Spacing3, m_Spacing4,
			m_Spacing5, m_Spacing6, m_Spacing7, m_Spacing8};
		double t2[8]={m_Orientation1, m_Orientation2, m_Orientation3, m_Orientation4,
			m_Orientation5, m_Orientation6, m_Orientation7, m_Orientation8};
		UINT i,j;
		double pi=4*atan(1.);
		char str[100];

		for (i=0;i<m_Towers-1;i++)
		{
			for (j=i+1;j<m_Towers;j++)
			{
				if( (fabs(t1[i]*cos(t2[i]*pi/180)-t1[j]*cos(t2[j]*pi/180))<5.)&&
					(fabs(t1[i]*sin(t2[i]*pi/180)-t1[j]*sin(t2[j]*pi/180))<5.)  )
				{
					//error
					if(j==1)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING2, m_Spacing2);
						pDX->Fail();
					}
					if(j==2)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING3, m_Spacing3);
						pDX->Fail();
					}
					if(j==3)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING4, m_Spacing4);
						pDX->Fail();
					}
					if(j==4)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING5, m_Spacing5);
						pDX->Fail();
					}
					if(j==5)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING6, m_Spacing6);
						pDX->Fail();
					}
					if(j==6)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING7, m_Spacing7);
						pDX->Fail();
					}
					if(j==7)
					{
						sprintf_s(str,100,"ERROR:Tower %d is in same location or too close to tower %d.",j+1,i+1);
						AfxMessageBox(str);
						DDX_Text(pDX, IDC_EDIT_SPACING8, m_Spacing8);
						pDX->Fail();
					}
				}//end error
			}//end inner for loop
		} // end outer for loop
	}//end extra validation
	if((pDX->m_bSaveAndValidate) && (action==0))
	{ 
		//validate tower 1
		DDX_Text(pDX, IDC_EDIT_HEIGHT1, m_Height1);
		DDX_Text(pDX, IDC_EDIT_SPACING1, m_Spacing1);
		DDX_Text(pDX, IDC_EDIT_ORIENTATION1, m_Orientation1);
		DDX_Text(pDX, IDC_EDIT_FACE1, m_Face1);
		DDX_Text(pDX, IDC_EDIT_TOPFACE1, m_TopFace1);
		DDX_Text(pDX, IDC_EDIT_VELOCITY1, m_Velocity1);

		if (m_Towers > 1) // validate tower 2
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT2, m_Height2);
			DDX_Text(pDX, IDC_EDIT_SPACING2, m_Spacing2);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION2, m_Orientation2);
			DDX_Text(pDX, IDC_EDIT_FACE2, m_Face2);
			DDX_Text(pDX, IDC_EDIT_TOPFACE2, m_TopFace2);
			DDX_Text(pDX, IDC_EDIT_VELOCITY2, m_Velocity2);
		}//end validate tower 2
		if (m_Towers > 2) // validate tower 3
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT3, m_Height3);
			DDX_Text(pDX, IDC_EDIT_SPACING3, m_Spacing3);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION3, m_Orientation3);
			DDX_Text(pDX, IDC_EDIT_FACE3, m_Face3);
			DDX_Text(pDX, IDC_EDIT_TOPFACE3, m_TopFace3);
			DDX_Text(pDX, IDC_EDIT_VELOCITY3, m_Velocity3);
		}//end validate tower 3
		if (m_Towers > 3) // validate tower 4
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT4, m_Height4);
			DDX_Text(pDX, IDC_EDIT_SPACING4, m_Spacing4);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION4, m_Orientation4);
			DDX_Text(pDX, IDC_EDIT_FACE4, m_Face4);
			DDX_Text(pDX, IDC_EDIT_TOPFACE4, m_TopFace4);
			DDX_Text(pDX, IDC_EDIT_VELOCITY4, m_Velocity4);
		}//end validate tower 4
		if (m_Towers > 4) // validate tower 5
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT5, m_Height5);
			DDX_Text(pDX, IDC_EDIT_SPACING5, m_Spacing5);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION5, m_Orientation5);
			DDX_Text(pDX, IDC_EDIT_FACE5, m_Face5);
			DDX_Text(pDX, IDC_EDIT_TOPFACE5, m_TopFace5);
			DDX_Text(pDX, IDC_EDIT_VELOCITY5, m_Velocity5);
		}//end validate tower 5
		if (m_Towers > 5) // validate tower 6
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT6, m_Height6);
			DDX_Text(pDX, IDC_EDIT_SPACING6, m_Spacing6);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION6, m_Orientation6);
			DDX_Text(pDX, IDC_EDIT_FACE6, m_Face6);
			DDX_Text(pDX, IDC_EDIT_TOPFACE6, m_TopFace6);
			DDX_Text(pDX, IDC_EDIT_VELOCITY6, m_Velocity6);
		}//end validate tower 6
		if (m_Towers > 6) // validate tower 7
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT7, m_Height7);
			DDX_Text(pDX, IDC_EDIT_SPACING7, m_Spacing7);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION7, m_Orientation7);
			DDX_Text(pDX, IDC_EDIT_FACE7, m_Face7);
			DDX_Text(pDX, IDC_EDIT_TOPFACE7, m_TopFace7);
			DDX_Text(pDX, IDC_EDIT_VELOCITY7, m_Velocity7);
		}//end validate tower 7
		if (m_Towers > 7) // validate tower 8
		{
			DDX_Text(pDX, IDC_EDIT_HEIGHT8, m_Height8);
			DDX_Text(pDX, IDC_EDIT_SPACING8, m_Spacing8);
			DDX_Text(pDX, IDC_EDIT_ORIENTATION8, m_Orientation8);
			DDX_Text(pDX, IDC_EDIT_FACE8, m_Face8);
			DDX_Text(pDX, IDC_EDIT_TOPFACE8, m_TopFace8);
			DDX_Text(pDX, IDC_EDIT_VELOCITY8, m_Velocity8);
		}//end validate tower 8
	}
	DDX_Control(pDX, IDC_EDIT_TOPFACE1, m_TopFace1Edit);
}//end DoDataExchange function



BEGIN_MESSAGE_MAP(CDialogMMA, CDialog)
	//{{AFX_MSG_MAP(CDialogMMA)
	ON_EN_SETFOCUS(IDC_EDIT_HEIGHT1, OnSetfocusEditHeight1)
	ON_EN_KILLFOCUS(IDC_EDIT_FACE1, OnKillfocusEditFace1)
	ON_EN_KILLFOCUS(IDC_EDIT_HEIGHT1, OnKillfocusEditHeight1)
	ON_BN_CLICKED(IDPREV, OnIDPrev)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
	ON_EN_KILLFOCUS(IDC_EDIT_VELOCITY1, &CDialogMMA::OnEnKillfocusEditVelocity1)
	ON_EN_KILLFOCUS(IDC_EDIT_TOPFACE1, &CDialogMMA::OnEnKillfocusEditTopface1)
	ON_EN_SETFOCUS(IDC_EDIT_TOPFACE1, &CDialogMMA::OnEnSetfocusEditTopface1)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogMMA message handlers




void CDialogMMA::OnSetfocusEditHeight1() 
{
	if (m_Towers > 1) // enable row 2
	{
		GetDlgItem(IDC_EDIT_HEIGHT2)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING2)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION2)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE2)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE2)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY2)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC2)->EnableWindow();
		GetDlgItem(IDC_STATIC2)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 2) // enable row 3
	{
		GetDlgItem(IDC_EDIT_HEIGHT3)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING3)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION3)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE3)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE3)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY3)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC3)->EnableWindow();
		GetDlgItem(IDC_STATIC3)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 3) // enable row 4
	{
		GetDlgItem(IDC_EDIT_HEIGHT4)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING4)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION4)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE4)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE4)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY4)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY4)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC4)->EnableWindow();
		GetDlgItem(IDC_STATIC4)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 4) // enable row 5
	{
		GetDlgItem(IDC_EDIT_HEIGHT5)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING5)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION5)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE5)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE5)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY5)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY5)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC5)->EnableWindow();
		GetDlgItem(IDC_STATIC5)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 5) // enable row 6
	{
		GetDlgItem(IDC_EDIT_HEIGHT6)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING6)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION6)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE6)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE6)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY6)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY6)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC6)->EnableWindow();
		GetDlgItem(IDC_STATIC6)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 6) // enable row 7
	{
		GetDlgItem(IDC_EDIT_HEIGHT7)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING7)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION7)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE7)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE7)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY7)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY7)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC7)->EnableWindow();
		GetDlgItem(IDC_STATIC7)->ShowWindow(SW_SHOW);
	}
	if (m_Towers > 7) // enable row 8
	{
		GetDlgItem(IDC_EDIT_HEIGHT8)->EnableWindow();
		GetDlgItem(IDC_EDIT_HEIGHT8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_SPACING8)->EnableWindow();
		GetDlgItem(IDC_EDIT_SPACING8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_ORIENTATION8)->EnableWindow();
		GetDlgItem(IDC_EDIT_ORIENTATION8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FACE8)->EnableWindow();
		GetDlgItem(IDC_EDIT_FACE8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TOPFACE8)->EnableWindow();
		GetDlgItem(IDC_EDIT_TOPFACE8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_VELOCITY8)->EnableWindow();
		GetDlgItem(IDC_EDIT_VELOCITY8)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC8)->EnableWindow();
		GetDlgItem(IDC_STATIC8)->ShowWindow(SW_SHOW);
	}
}

void CDialogMMA::OnKillfocusEditFace1() 
{
CString temp[9];
	GetDlgItemText(IDC_EDIT_FACE1,temp[1]);

	//setup the top faces
	if(temp[1]!="0")
	{
		CString tmp;
		GetDlgItemText(IDC_EDIT_TOPFACE1, tmp);
		if(tmp == "0")
		{
			SetDlgItemText(IDC_EDIT_TOPFACE1, temp[1]);
		}
	}

	if((temp[1]!="0") && (m_Towers != 1))
	{
		if(m_Towers>=2)		
		{
			GetDlgItemText(IDC_EDIT_FACE2,temp[2]);
			if(temp[2]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE2, temp[1]);
			}
		}
		if(m_Towers>=3)		
		{
			GetDlgItemText(IDC_EDIT_FACE3,temp[3]);
			if(temp[3]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE3, temp[1]);
			}
		}
		if(m_Towers>=4)		
		{
			GetDlgItemText(IDC_EDIT_FACE4,temp[4]);
			if(temp[4]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE4, temp[1]);
			}
		}
		if(m_Towers>=5)		
		{
			GetDlgItemText(IDC_EDIT_FACE5,temp[5]);
			if(temp[5]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE5, temp[1]);
			}
		}
		if(m_Towers>=6)		
		{
			GetDlgItemText(IDC_EDIT_FACE6,temp[6]);
			if(temp[6]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE6, temp[1]);
			}
		}
		if(m_Towers>=7)		
		{
			GetDlgItemText(IDC_EDIT_FACE7,temp[7]);
			if(temp[7]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE7, temp[1]);
			}
		}
		if(m_Towers>=8)		
		{
			GetDlgItemText(IDC_EDIT_FACE8,temp[8]);
			if(temp[8]=="0")
			{
				SetDlgItemText(IDC_EDIT_FACE8, temp[1]);
			}
		}
	}
}

void CDialogMMA::OnKillfocusEditHeight1() 
{
CString temp[9];
	GetDlgItemText(IDC_EDIT_HEIGHT1,temp[1]);
	if((temp[1]!="0") && (m_Towers != 1))
	{
		if(m_Towers>=2)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT2,temp[2]);
			if(temp[2]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT2, temp[1]);
			}
		}
		if(m_Towers>=3)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT3,temp[3]);
			if(temp[3]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT3, temp[1]);
			}
		}
		if(m_Towers>=4)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT4,temp[4]);
			if(temp[4]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT4, temp[1]);
			}
		}
		if(m_Towers>=5)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT5,temp[5]);
			if(temp[5]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT5, temp[1]);
			}
		}
		if(m_Towers>=6)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT6,temp[6]);
			if(temp[6]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT6, temp[1]);
			}
		}
		if(m_Towers>=7)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT7,temp[7]);
			if(temp[7]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT7, temp[1]);
			}
		}
		if(m_Towers>=8)		
		{
			GetDlgItemText(IDC_EDIT_HEIGHT8,temp[8]);
			if(temp[8]=="0")
			{
				SetDlgItemText(IDC_EDIT_HEIGHT8, temp[1]);
			}
		}
	}
}

void CDialogMMA::OnIDPrev() 
{
	action=0;
	UpdateData(TRUE);
	EndDialog(IDPREV);
}

void CDialogMMA::OnOK() 
{
	action=1;	
	CDialog::OnOK();
}

void CDialogMMA::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas5kxa.htm", HH_DISPLAY_TOPIC, 0);
}

BOOL CDialogMMA::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogMMA::OnEnKillfocusEditVelocity1()
{
CString temp[9];
	GetDlgItemText(IDC_EDIT_VELOCITY1,temp[1]);
	if((temp[1]!="0.925925925925926") && (m_Towers != 1))
	{
		if(m_Towers>=2)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY2,temp[2]);
			if(temp[2]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY2, temp[1]);
			}
		}
		if(m_Towers>=3)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY3,temp[3]);
			if(temp[3]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY3, temp[1]);
			}
		}
		if(m_Towers>=4)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY4,temp[4]);
			if(temp[4]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY4, temp[1]);
			}
		}
		if(m_Towers>=5)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY5,temp[5]);
			if(temp[5]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY5, temp[1]);
			}
		}
		if(m_Towers>=6)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY6,temp[6]);
			if(temp[6]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY6, temp[1]);
			}
		}
		if(m_Towers>=7)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY7,temp[7]);
			if(temp[7]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY7, temp[1]);
			}
		}
		if(m_Towers>=8)		
		{
			GetDlgItemText(IDC_EDIT_VELOCITY8,temp[8]);
			if(temp[8]=="0.925925925925926")
			{
				SetDlgItemText(IDC_EDIT_VELOCITY8, temp[1]);
			}
		}
	}
}

void CDialogMMA::OnEnKillfocusEditTopface1()
{
CString temp[9];
	GetDlgItemText(IDC_EDIT_TOPFACE1,temp[1]);
	if((temp[1]!="0") && (m_Towers != 1))
	{
		if(m_Towers>=2)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE2,temp[2]);
			if(temp[2]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE2, temp[1]);
			}
		}
		if(m_Towers>=3)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE3,temp[3]);
			if(temp[3]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE3, temp[1]);
			}
		}
		if(m_Towers>=4)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE4,temp[4]);
			if(temp[4]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE4, temp[1]);
			}
		}
		if(m_Towers>=5)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE5,temp[5]);
			if(temp[5]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE5, temp[1]);
			}
		}
		if(m_Towers>=6)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE6,temp[6]);
			if(temp[6]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE6, temp[1]);
			}
		}
		if(m_Towers>=7)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE7,temp[7]);
			if(temp[7]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE7, temp[1]);
			}
		}
		if(m_Towers>=8)		
		{
			GetDlgItemText(IDC_EDIT_TOPFACE8,temp[8]);
			if(temp[8]=="0")
			{
				SetDlgItemText(IDC_EDIT_TOPFACE8, temp[1]);
			}
		}
	}
}

void CDialogMMA::OnEnSetfocusEditTopface1()
{
	m_TopFace1Edit.SetSel(0,-1);
}

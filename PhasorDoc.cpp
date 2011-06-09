// PhasorDoc.cpp : implementation of the CPhasorDoc class
//
#include "stdafx.h"
#include "Phasor.h"
#include "PhasorDoc.h"
#include "Properties.h"
#include "DataView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define VERSION 21111;

//global var link
extern BOOL b_IsImporting;
extern BOOL HARRIS;

/////////////////////////////////////////////////////////////////////////////
// CPhasorDoc

IMPLEMENT_DYNCREATE(CPhasorDoc, CDocument)

BEGIN_MESSAGE_MAP(CPhasorDoc, CDocument)
	//{{AFX_MSG_MAP(CPhasorDoc)
	ON_COMMAND(ID_VIEW_VIEW1, OnViewView1)
	ON_COMMAND(ID_VIEW_VIEW2, OnViewView2)
	ON_COMMAND(ID_VIEW_VIEW3, OnViewView3)
	ON_COMMAND(ID_VIEW_VIEW4, OnViewView4)
	ON_COMMAND(ID_VIEW_VIEW5, OnViewView5)
	ON_COMMAND(ID_VIEW_VIEW6, OnViewView6)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW1, OnUpdateViewView1)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW2, OnUpdateViewView2)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW3, OnUpdateViewView3)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW4, OnUpdateViewView4)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW5, OnUpdateViewView5)
	ON_UPDATE_COMMAND_UI(ID_VIEW_VIEW6, OnUpdateViewView6)
	ON_COMMAND(ID_PROPERTIES, OnMyProperties)
	ON_COMMAND(ID_DO_WIZARD, OnDoWizard)
	ON_COMMAND(ID_WCAP, OnWcap)
	ON_UPDATE_COMMAND_UI(ID_WCAP, OnUpdateWcap)
	ON_COMMAND(ID_PLIST, OnPlist)
	ON_UPDATE_COMMAND_UI(ID_PLIST, OnUpdatePlist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPhasorDoc construction/destruction

CPhasorDoc::CPhasorDoc()
{

}

CPhasorDoc::~CPhasorDoc()
{
}

BOOL CPhasorDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)
	FirstRun=FALSE;
	m_currentView=1;
	m_Phasor.Destroy();
	m_Phasor.Initialize();
	ReadRegistryPreferences();
	if(m_Phasor.m_PosModulation==0 && m_Phasor.m_Safety==0 && 
		m_Phasor.m_ImpedVariation==0)
	{
		m_Phasor.m_ImpedVariation=50;
		m_Phasor.m_PosModulation=125;
		m_Phasor.m_Safety=40;
		m_Phasor.m_CoilDBase=2;
		m_Phasor.m_CommonPoint=TRUE;
		m_Phasor.m_PhaseShifters=FALSE;
		m_Phasor.m_TLines=TRUE;
		m_Phasor.m_CommonPointBridge=FALSE;
		m_Phasor.m_MainAux=FALSE;
		m_Phasor.m_CommonPointTee=FALSE;
		m_Phasor.m_Metering=1;
		m_Phasor.m_Sampling=1;
		m_Phasor.m_Choke=1;
		m_Phasor.m_PwrDiv=1;
		WriteRegistryPreferences();
		FirstRun=TRUE;
	}
	position=1;
	PhasorCompleted=FALSE;
	for (int i=0;i<=3;i++)
	{
		CPTeeDesigned[i]=FALSE;
		for(int j=0;j<=8;j++)
		{
			PShifterDesigned[i][j] = FALSE;
			ACUDesigned[i][j] = FALSE;
		}
	}
	PLIST[0][0]=0;

	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CPhasorDoc serialization

void CPhasorDoc::Serialize(CArchive& ar)
{
int i,j,k;
double re,im;
	if (ar.IsStoring())
	{
		ar << VERSION;
		ar << position;
		ar << PhasorCompleted;
		ar << m_Phasor.Modes;
		ar << m_Phasor.Call;
		ar << m_Phasor.Towers;
		ar << m_Phasor.Frequency;
		ar << m_Phasor.CurrentPart;
		for(i=1;i<=8;i++)
		{
			ar << m_Phasor.Height[i];
			ar << m_Phasor.Spacing[i];
			ar << m_Phasor.Orientation[i];
			ar << m_Phasor.FaceWidth[i];
			ar << m_Phasor.TopFaceWidth[i];
			for(j=1;j<=4;j++)
				ar << m_Phasor.CommonComponents[i][j];
		}
		for(i=1;i<=3;i++)
		{
			ar << CPTeeDesigned[i];//these are [4] items
			ar << m_Phasor.BeenCalculated[i];
			ar << m_Phasor.SystemPower[i];
			ar << m_Phasor.ModeName[i];
			ar << m_Phasor.CPTeePhase[i];
			ar << m_Phasor.BusPhase[i];
			ar << m_Phasor.BusImped[i].getre(); 
			ar << m_Phasor.BusImped[i].getim();
			ar << m_Phasor.hipower[i];
			ar << m_Phasor.SingleTower[i];
			ar << m_Phasor.uh[i];
			if(HARRIS)
				ar << m_Phasor.TLineAdjustment[i];
			for(j=1;j<=8;j++)
			{
				ar << PShifterDesigned[i][j];//these are [4][9] items
				ar << ACUDesigned[i][j];
				ar << m_Phasor.FieldPhase[i][j];
				ar << m_Phasor.FieldRatio[i][j];
				ar << m_Phasor.TlineLength[i][j];
				ar << m_Phasor.TlineVelocity[i][j];
				ar << m_Phasor.TlinePhase[i][j];
				ar << m_Phasor.TowerPower[i][j];
				ar << m_Phasor.DriveCurrent[i][j].getre();
				ar << m_Phasor.DriveCurrent[i][j].getim();
				ar << m_Phasor.DriveImpedance[i][j].getre();
				ar << m_Phasor.DriveImpedance[i][j].getim();
				ar << m_Phasor.DriveVoltage[i][j].getre();
				ar << m_Phasor.DriveVoltage[i][j].getim();
				ar << m_Phasor.PDType[i][j];
				ar << m_Phasor.ACU[i][j];
				ar << m_Phasor.PShifter[i][j];
				ar << m_Phasor.PDPhase[i][j];
				ar << m_Phasor.uhtop[i][j];
				ar << m_Phasor.uhbottom[i][j];
				ar << m_Phasor.uhmutual[i][j];
				for(k=1;k<=3;k++)
				{
					ar << m_Phasor.PDCap[i][j][k];//these are [4][9][4]
					ar << m_Phasor.PDInd[i][j][k];
					ar << m_Phasor.PDCurrent[i][j][k];
					ar << m_Phasor.PDVoltage[i][j][k];
					ar << m_Phasor.PDReactance[i][j][k];
					ar << m_Phasor.PSCap[i][j][k];
					ar << m_Phasor.PSInd[i][j][k];
					ar << m_Phasor.PSCurrent[i][j][k];
					ar << m_Phasor.PSVoltage[i][j][k];
					ar << m_Phasor.PSReactance[i][j][k];
					ar << m_Phasor.ACUCap[i][j][k];
					ar << m_Phasor.ACUInd[i][j][k];
					ar << m_Phasor.ACUCurrent[i][j][k];
					ar << m_Phasor.ACUVoltage[i][j][k];
					ar << m_Phasor.ACUReactance[i][j][k];
				}
			}
			for(j=1;j<=3;j++)
			{
				ar << m_Phasor.CPTeeCap[i][j];//these are [4][4]
				ar << m_Phasor.CPTeeInd[i][j];
				ar << m_Phasor.CPTeeCurrent[i][j];
				ar << m_Phasor.CPTeeVoltage[i][j];
				ar << m_Phasor.CPTeeReactance[i][j];
				ar << m_Phasor.CPImped[i][j].getre();
				ar << m_Phasor.CPImped[i][j].getim();
				ar << m_Phasor.vswr[i][j];
				for(k=1;k<=8;k++)
				{
					ar << m_Phasor.FreqFieldRatio[i][j][k].getre();//these are [4][4][9]
					ar << m_Phasor.FreqFieldRatio[i][j][k].getim();
				}
				for(k=1;k<=360;k++)
				{
					ar << m_Phasor.xval[i][j][k];
					ar << m_Phasor.yval[i][j][k];
				}
			}
		}
		for(i=1;i<=13;i++)
		{
			for(j=1;j<=8;j++)
			{
				for(k=1;k<=8;k++)
				{
					ar << m_Phasor.YMatrix[i][j][k].getre();//these are [14][9][9] items
					ar << m_Phasor.YMatrix[i][j][k].getim();
					ar << m_Phasor.lambda[i][j][k].getre();
					ar << m_Phasor.lambda[i][j][k].getim();
				}
			}
		}
		for(i=0;i<=499;i++)
        {
			ar << m_Phasor.PartsList[i];
            ar << m_Phasor.towercoilFlags[i];
            ar << m_Phasor.UnrealizedParts[i].cap;
            ar << m_Phasor.UnrealizedParts[i].ind;
            ar << m_Phasor.UnrealizedParts[i].current;
            ar << m_Phasor.UnrealizedParts[i].voltage;
			ar << m_Phasor.ExcludePart[i];
        }
		for(i=0;i<=3;i++)
			for(j=0;j<=649;j++)
				for(k=0;k<=254;k++)
					ar << m_Phasor.WCAP[i][j][k];
		ar << m_Phasor.AnalysisFrequency;

		//new matrices
		for(i=0;i<14;i++)
		{
			for(j=0;j<9;j++)
			{
				for(k=0;k<9;k++)
				{
					ar << m_Phasor.ZMatrix[i][j][k].getre();
					ar << m_Phasor.ZMatrix[i][j][k].getim();
					ar << m_Phasor.QMatrix[i][j][k].getre();
					ar << m_Phasor.QMatrix[i][j][k].getim();
					ar << m_Phasor.HMatrix[i][j][k].getre();
					ar << m_Phasor.HMatrix[i][j][k].getim();
					ar << m_Phasor.TMatrix[i][j][k].getre();
					ar << m_Phasor.TMatrix[i][j][k].getim();
				}
			}
		}

		for(i=0;i<4;i++)
		{
			for(j=0;j<601;j++)
			{
				ar << m_Phasor.TowerCurrent[i][j].getre();
				ar << m_Phasor.TowerCurrent[i][j].getim();
				ar << m_Phasor.PrintedTowerCurrent[i][j].getre();
				ar << m_Phasor.PrintedTowerCurrent[i][j].getim();
			}
		}

		for(i=0;i<601;i++)
		{
			ar << m_Phasor.DetunedTowerCurrent[i].getre();
			ar << m_Phasor.DetunedTowerCurrent[i].getim();
		}

		for(i=0;i<9;i++)
		{
			ar << m_Phasor.NumberTriangles[i];
		}
		for(i=1;i<=8;i++)
		{
			ar << m_Phasor.VelocityFactor[i];
		}
	}
	else
	{
		int version;
		ar >> version;
		if(version < 211 && HARRIS)
		{
			m_Phasor.AnalysisFrequency = version;
			version = 210;
			ar >> position;
		}
		else if(version < 211)
		{
			position = version;
			version = 210;
		}
		else
		{
			ar >> position;
		}
		ar >> PhasorCompleted;
		ar >> m_Phasor.Modes;
		ar >> m_Phasor.Call;
		ar >> m_Phasor.Towers;
		ar >> m_Phasor.Frequency;
		ar >> m_Phasor.CurrentPart;
		for(i=1;i<=8;i++)
		{
			ar >> m_Phasor.Height[i];
			ar >> m_Phasor.Spacing[i];
			ar >> m_Phasor.Orientation[i];
			ar >> m_Phasor.FaceWidth[i];
			if(version > 210)
			{
				ar >> m_Phasor.TopFaceWidth[i];
			}
			else
			{
				m_Phasor.TopFaceWidth[i] = m_Phasor.FaceWidth[i];
			}

			for(j=1;j<=4;j++)
				ar >> m_Phasor.CommonComponents[i][j];
		}
		for(i=1;i<=3;i++)
		{
			ar >> CPTeeDesigned[i];//these are [4] items
			ar >> m_Phasor.BeenCalculated[i];
			ar >> m_Phasor.SystemPower[i];
			ar >> m_Phasor.ModeName[i];
			ar >> m_Phasor.CPTeePhase[i];
			ar >> m_Phasor.BusPhase[i];
			ar >> re;
			ar >> im;
			m_Phasor.BusImped[i].Setcomplex(re,im); 
			ar >> m_Phasor.hipower[i];
			ar >> m_Phasor.SingleTower[i];
			ar >> m_Phasor.uh[i];
			if(HARRIS)
				ar >> m_Phasor.TLineAdjustment[i];
			for(j=1;j<=8;j++)
			{
				ar >> PShifterDesigned[i][j];//these are [4][9] items
				ar >> ACUDesigned[i][j];
				ar >> m_Phasor.FieldPhase[i][j];
				ar >> m_Phasor.FieldRatio[i][j];
				ar >> m_Phasor.TlineLength[i][j];
				ar >> m_Phasor.TlineVelocity[i][j];
				ar >> m_Phasor.TlinePhase[i][j];
				ar >> m_Phasor.TowerPower[i][j];
				ar >> re;
				ar >> im;
				m_Phasor.DriveCurrent[i][j].Setcomplex(re,im);
				ar >> re;
				ar >> im;
				m_Phasor.DriveImpedance[i][j].Setcomplex(re,im);
				ar >> re;
				ar >> im;
				m_Phasor.DriveVoltage[i][j].Setcomplex(re,im);
				ar >> m_Phasor.PDType[i][j];
				ar >> m_Phasor.ACU[i][j];
				ar >> m_Phasor.PShifter[i][j];
				ar >> m_Phasor.PDPhase[i][j];
				ar >> m_Phasor.uhtop[i][j];
				ar >> m_Phasor.uhbottom[i][j];
				ar >> m_Phasor.uhmutual[i][j];
				if(b_IsImporting || (HARRIS && version < 211))
				{
					for(k=1;k<=8;k++)
					{
						ar >> re;
						ar >> im;
						m_Phasor.YMatrix[i][j][k].Setcomplex(re,im);//these are [4][9][9] items
						ar >> re;
						ar >> im;
						m_Phasor.lambda[i][j][k].Setcomplex(re,im);
					}
				}
				for(k=1;k<=3;k++)
				{
					ar >> m_Phasor.PDCap[i][j][k];//these are [4][9][4]
					ar >> m_Phasor.PDInd[i][j][k];
					ar >> m_Phasor.PDCurrent[i][j][k];
					ar >> m_Phasor.PDVoltage[i][j][k];
					ar >> m_Phasor.PDReactance[i][j][k];
					ar >> m_Phasor.PSCap[i][j][k];
					ar >> m_Phasor.PSInd[i][j][k];
					ar >> m_Phasor.PSCurrent[i][j][k];
					ar >> m_Phasor.PSVoltage[i][j][k];
					ar >> m_Phasor.PSReactance[i][j][k];
					ar >> m_Phasor.ACUCap[i][j][k];
					ar >> m_Phasor.ACUInd[i][j][k];
					ar >> m_Phasor.ACUCurrent[i][j][k];
					ar >> m_Phasor.ACUVoltage[i][j][k];
					ar >> m_Phasor.ACUReactance[i][j][k];
				}
			}
			for(j=1;j<=3;j++)
			{
				ar >> m_Phasor.CPTeeCap[i][j];//these are [4][4]
				ar >> m_Phasor.CPTeeInd[i][j];
				ar >> m_Phasor.CPTeeCurrent[i][j];
				ar >> m_Phasor.CPTeeVoltage[i][j];
				ar >> m_Phasor.CPTeeReactance[i][j];
				ar >> re;
				ar >> im;
				m_Phasor.CPImped[i][j].Setcomplex(re,im);
				ar >> m_Phasor.vswr[i][j];
				for(k=1;k<=8;k++)
				{
					ar >> re;
					ar >> im;
					m_Phasor.FreqFieldRatio[i][j][k].Setcomplex(re,im);//these are [4][4][9]
				}
				for(k=1;k<=360;k++)
				{
					if(version <= 211)
					{
						//old versions used integers for pattern plot drawings
						int tmp;
						ar >> tmp;
						m_Phasor.xval[i][j][k] =(float)tmp;
						ar >> tmp;
						m_Phasor.yval[i][j][k] =(float)tmp;
					}
					else
					{
						//newer versions use floating point values
						ar >> m_Phasor.xval[i][j][k];
						ar >> m_Phasor.yval[i][j][k];
					}
				}
			}
		}
		if(!b_IsImporting)
		{
			for(i=1;i<=13;i++)
			{
				for(j=1;j<=8;j++)
				{
					for(k=1;k<=8;k++)
					{
						ar >> re;
						ar >> im;
						m_Phasor.YMatrix[i][j][k].Setcomplex(re,im);//these are [14][9][9] items
						ar >> re;
						ar >> im;
						m_Phasor.lambda[i][j][k].Setcomplex(re,im);
					}
				}
			}
		}
		for(i=0;i<=499;i++)
        {
			ar >> m_Phasor.PartsList[i];
            ar >> m_Phasor.towercoilFlags[i];
            ar >> m_Phasor.UnrealizedParts[i].cap;
            ar >> m_Phasor.UnrealizedParts[i].ind;
            ar >> m_Phasor.UnrealizedParts[i].current;
            ar >> m_Phasor.UnrealizedParts[i].voltage;
			ar >> m_Phasor.ExcludePart[i];
        }
		if(b_IsImporting || (HARRIS && version < 211))
		{
			for(i=0;i<=3;i++)
				for(j=0;j<=349;j++)
					for(k=0;k<=254;k++)
						ar >> m_Phasor.WCAP[i][j][k];
			if(!HARRIS) //we read in analysis freq above for HARRIS old version
				m_Phasor.AnalysisFrequency = 1;
			if(position == 64)
				position = 65;
		}
		else
		{
			for(i=0;i<=3;i++)
				for(j=0;j<=649;j++)
					for(k=0;k<=254;k++)
						ar >> m_Phasor.WCAP[i][j][k];
			ar >> m_Phasor.AnalysisFrequency;
		}

		//new matrices
		if(!b_IsImporting && version >= 211)
		{
			for(i=0;i<14;i++)
			{
				for(j=0;j<9;j++)
				{
					for(k=0;k<9;k++)
					{
						ar >> re; ar >> im;
						m_Phasor.ZMatrix[i][j][k].Setcomplex(re,im);
						ar >> re; ar >> im;
						m_Phasor.QMatrix[i][j][k].Setcomplex(re,im);
						ar >> re; ar >> im;
						m_Phasor.HMatrix[i][j][k].Setcomplex(re,im);
						ar >> re; ar >> im;
						m_Phasor.TMatrix[i][j][k].Setcomplex(re,im);
					}
				}
			}
			
			for(i=0;i<4;i++)
			{
				//for(j=0;j < (version < 211 ? 151 : 601); j++) //nobody should have the release between 2.1.0 and 2.1.1 except dad
				for(j=0;j < 601; j++)
				{
					ar >> re; ar >> im;
					m_Phasor.TowerCurrent[i][j].Setcomplex(re,im);
					ar >> re; ar >> im;
					m_Phasor.PrintedTowerCurrent[i][j].Setcomplex(re,im);
				}
			}

			for(i=0;i<601;i++)
			{
				ar >> re; ar >> im;
				m_Phasor.DetunedTowerCurrent[i].Setcomplex(re,im);
			}

			for(i=0;i<9;i++)
			{
				ar >> m_Phasor.NumberTriangles[i];
			}

			for(i=1;i<=8;i++)
			{
				ar >> m_Phasor.VelocityFactor[i];
			}
		}

	}
}

/////////////////////////////////////////////////////////////////////////////
// CPhasorDoc diagnostics

#ifdef _DEBUG
void CPhasorDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CPhasorDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPhasorDoc commands

BOOL CPhasorDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	// TODO: Add your specialized creation code here
	m_currentView = 1;
	UpdateAllViews(NULL);
	return TRUE;
}


void CPhasorDoc::OnViewView1() 
{
	m_currentView=1;
	((CPhasorApp*)AfxGetApp())->SwitchView(0);
	((CDataView*)((CFrameWnd*)AfxGetMainWnd())->GetActiveView())->Refresh();
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnViewView2() 
{
	m_currentView=2;
	((CPhasorApp*)AfxGetApp())->SwitchView(1);
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnViewView3() 
{
	m_currentView=3;
	((CPhasorApp*)AfxGetApp())->SwitchView(1);
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnViewView4() 
{
	m_currentView=4;
	((CPhasorApp*)AfxGetApp())->SwitchView(1);
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnViewView5() 
{
	m_currentView=5;
	((CPhasorApp*)AfxGetApp())->SwitchView(1);
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnViewView6() 
{
	m_currentView=6;
	((CPhasorApp*)AfxGetApp())->SwitchView(0);
	((CDataView*)((CFrameWnd*)AfxGetMainWnd())->GetActiveView())->Refresh();
	UpdateAllViews(NULL);
}

void CPhasorDoc::OnUpdateViewView1(CCmdUI* pCmdUI) 
{
	if(m_currentView==1)
		pCmdUI->SetRadio(TRUE);
	else
		pCmdUI->SetRadio(FALSE);
}

void CPhasorDoc::OnUpdateViewView2(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted)
	{
		pCmdUI->Enable(TRUE);
		if(m_currentView==2)
			pCmdUI->SetRadio(TRUE);
		else
			pCmdUI->SetRadio(FALSE);
	}
	else
	{
		pCmdUI->SetRadio(FALSE);
		pCmdUI->Enable(FALSE);
	}
}

void CPhasorDoc::OnUpdateViewView3(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted && m_Phasor.Modes>1)
	{
		pCmdUI->Enable(TRUE);
		if(m_currentView==3)
			pCmdUI->SetRadio(TRUE);
		else
			pCmdUI->SetRadio(FALSE);
	}
	else
	{
		pCmdUI->SetRadio(FALSE);
		pCmdUI->Enable(FALSE);
	}
}

void CPhasorDoc::OnUpdateViewView4(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted && m_Phasor.Modes>2)
	{
		pCmdUI->Enable(TRUE);
		if(m_currentView==4)
			pCmdUI->SetRadio(TRUE);
		else
			pCmdUI->SetRadio(FALSE);
	}
	else
	{
		pCmdUI->SetRadio(FALSE);
		pCmdUI->Enable(FALSE);
	}
}

void CPhasorDoc::OnUpdateViewView5(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted)
	{
		pCmdUI->Enable(TRUE);
		if(m_currentView==5)
			pCmdUI->SetRadio(TRUE);
		else
			pCmdUI->SetRadio(FALSE);
	}
	else
	{
		pCmdUI->SetRadio(FALSE);
		pCmdUI->Enable(FALSE);
	}
}

void CPhasorDoc::OnUpdateViewView6(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted)
	{
		pCmdUI->Enable(TRUE);
		if(m_currentView==6)
			pCmdUI->SetRadio(TRUE);
		else
			pCmdUI->SetRadio(FALSE);
	}
	else
	{
		pCmdUI->SetRadio(FALSE);
		pCmdUI->Enable(FALSE);
	}
}

void CPhasorDoc::ReadRegistryPreferences()
{
	CWinApp* pApp = AfxGetApp();

	CString Section;
	Section.LoadString(IDS_REG_SECTION);

	CString Entry;

	Entry.LoadString(IDS_REG_CHOKE);
	m_Phasor.m_Choke=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_COILDBASE);
	m_Phasor.m_CoilDBase=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_CP);
	m_Phasor.m_CommonPoint=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_CPB);
	m_Phasor.m_CommonPointBridge=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_CPTEE);
	m_Phasor.m_CommonPointTee=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_IMPEDVARIATION);
	m_Phasor.m_ImpedVariation=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_MAINAUX);
	m_Phasor.m_MainAux=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_METERING);
	m_Phasor.m_Metering=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_SAMPLING);
	m_Phasor.m_Sampling=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_PSHIFTERS);
	m_Phasor.m_PhaseShifters=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_MODULATION);
	m_Phasor.m_PosModulation=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_PWRDIV);
	m_Phasor.m_PwrDiv=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_SAFETY);
	m_Phasor.m_Safety=pApp->GetProfileInt(Section, Entry, 0);

	Entry.LoadString(IDS_REG_TLINES);
	m_Phasor.m_TLines=pApp->GetProfileInt(Section, Entry, 0);
}

void CPhasorDoc::WriteRegistryPreferences()
{
CWinApp* pApp = AfxGetApp();
CString Section;
	Section.LoadString(IDS_REG_SECTION);
CString Entry;
	
	Entry.LoadString(IDS_REG_CHOKE);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_Choke);

	Entry.LoadString(IDS_REG_COILDBASE);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_CoilDBase);

	Entry.LoadString(IDS_REG_CP);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_CommonPoint);

	Entry.LoadString(IDS_REG_CPB);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_CommonPointBridge);

	Entry.LoadString(IDS_REG_CPTEE);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_CommonPointTee);

	Entry.LoadString(IDS_REG_IMPEDVARIATION);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_ImpedVariation);

	Entry.LoadString(IDS_REG_MAINAUX);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_MainAux);

	Entry.LoadString(IDS_REG_METERING);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_Metering);

	Entry.LoadString(IDS_REG_SAMPLING);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_Sampling);

	Entry.LoadString(IDS_REG_PSHIFTERS);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_PhaseShifters);

	Entry.LoadString(IDS_REG_MODULATION);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_PosModulation);

	Entry.LoadString(IDS_REG_PWRDIV);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_PwrDiv);

	Entry.LoadString(IDS_REG_SAFETY);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_Safety);

	Entry.LoadString(IDS_REG_TLINES);
	pApp->WriteProfileInt(Section, Entry, m_Phasor.m_TLines);
}

void CPhasorDoc::DoProperties()
{
	OnMyProperties();
}

void CPhasorDoc::OnMyProperties() 
{
	CPhasorProperties Prefer;
	
	Prefer.m_psh.dwFlags |= PSH_NOAPPLYNOW;
	
	Prefer.m_Design.mod=m_Phasor.m_PosModulation;
	Prefer.m_Design.saf=m_Phasor.m_Safety;
	Prefer.m_Design.var=m_Phasor.m_ImpedVariation;
	Prefer.m_Accessories.Choke=m_Phasor.m_Choke;
	Prefer.m_Accessories.m_CheckCommonPoint=m_Phasor.m_CommonPoint;
	Prefer.m_Accessories.m_CheckCommonPointBridge=m_Phasor.m_CommonPointBridge;
	Prefer.m_Accessories.m_CheckCommonPointTee=m_Phasor.m_CommonPointTee;
	Prefer.m_Accessories.m_CheckMainAux=m_Phasor.m_MainAux;
	Prefer.m_Accessories.m_CheckPShifter=m_Phasor.m_PhaseShifters;
	Prefer.m_Accessories.m_CheckTline=m_Phasor.m_TLines;
	if(m_Phasor.m_CoilDBase<=1)
		Prefer.m_Accessories.m_CoilDatabase="1 :  LBA";
	else
		if(m_Phasor.m_CoilDBase==2)
			Prefer.m_Accessories.m_CoilDatabase=HARRIS?"2 :  Harris" : "2 :  Kintronics";
		else
			if(m_Phasor.m_CoilDBase==3)
				Prefer.m_Accessories.m_CoilDatabase="3 :  Phasetek";
	Prefer.m_Accessories.Metering=m_Phasor.m_Metering;
	Prefer.m_Accessories.Sampling=m_Phasor.m_Sampling;
	if(m_Phasor.m_PwrDiv<=1)
		Prefer.m_PwrDiv.m_DivTypes="1 :  Shunt";
	else
		if(m_Phasor.m_PwrDiv==2)
			Prefer.m_PwrDiv.m_DivTypes="2 :  Shunt + Tee";
		else
			if(m_Phasor.m_PwrDiv==3)
				Prefer.m_PwrDiv.m_DivTypes="3 :  Shunt + PI";
	if(Prefer.DoModal() == IDOK)
	{
		//get stuff back.
		m_Phasor.m_PosModulation=Prefer.m_Design.m_Modulation;
		m_Phasor.m_Safety=Prefer.m_Design.m_Safety;
		m_Phasor.m_ImpedVariation=Prefer.m_Design.m_Variation;
		m_Phasor.m_Choke=Prefer.m_Accessories.Choke;
		m_Phasor.m_CommonPoint=Prefer.m_Accessories.m_CheckCommonPoint;
		m_Phasor.m_CommonPointBridge=Prefer.m_Accessories.m_CheckCommonPointBridge;
		m_Phasor.m_CommonPointTee=Prefer.m_Accessories.m_CheckCommonPointTee;
		m_Phasor.m_MainAux=Prefer.m_Accessories.m_CheckMainAux;
		m_Phasor.m_PhaseShifters=Prefer.m_Accessories.m_CheckPShifter;
		m_Phasor.m_TLines=Prefer.m_Accessories.m_CheckTline;
		if(Prefer.m_Accessories.m_CoilDatabase[0]=='1')
			m_Phasor.m_CoilDBase=1;
		else
			if(Prefer.m_Accessories.m_CoilDatabase[0]=='2')
				m_Phasor.m_CoilDBase=2;
			else
				if(Prefer.m_Accessories.m_CoilDatabase[0]=='3')
					m_Phasor.m_CoilDBase=3;
		m_Phasor.m_Metering=Prefer.m_Accessories.Metering;
		m_Phasor.m_Sampling=Prefer.m_Accessories.Sampling;
		if(Prefer.m_PwrDiv.m_DivTypes[0]=='1')
			m_Phasor.m_PwrDiv=1;
		else
			if(Prefer.m_PwrDiv.m_DivTypes[0]=='2')
				m_Phasor.m_PwrDiv=2;
			else
				if(Prefer.m_PwrDiv.m_DivTypes[0]=='3')
					m_Phasor.m_PwrDiv=3;
		
		WriteRegistryPreferences();
		UpdateAllViews(NULL);
	}

	//OnProperties();		
}

int CPhasorDoc::DoDlg1(CDialogCall & dlg1)
{
	dlg1.m_Call = m_Phasor.Call;
	dlg1.m_Towers = m_Phasor.Towers;
	dlg1.m_Frequency = m_Phasor.Frequency;
	if (IDOK == dlg1.DoModal())
	{
		m_Phasor.Call = dlg1.m_Call;
		m_Phasor.Towers = dlg1.m_Towers;
		m_Phasor.Frequency = dlg1.m_Frequency;
//		Invalidate(); //used to update the screen. When data changes.
		return 1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg2(CDialogMMA & dlg2)
{
int i;
	dlg2.m_Height1 = m_Phasor.Height[1];
	dlg2.m_Height2 = m_Phasor.Height[2];
	dlg2.m_Height3 = m_Phasor.Height[3];
	dlg2.m_Height4 = m_Phasor.Height[4];
	dlg2.m_Height5 = m_Phasor.Height[5];
	dlg2.m_Height6 = m_Phasor.Height[6];
	dlg2.m_Height7 = m_Phasor.Height[7];
	dlg2.m_Height8 = m_Phasor.Height[8];
	dlg2.m_Spacing1 = m_Phasor.Spacing[1];
	dlg2.m_Spacing2 = m_Phasor.Spacing[2];
	dlg2.m_Spacing3 = m_Phasor.Spacing[3];
	dlg2.m_Spacing4 = m_Phasor.Spacing[4];
	dlg2.m_Spacing5 = m_Phasor.Spacing[5];
	dlg2.m_Spacing6 = m_Phasor.Spacing[6];
	dlg2.m_Spacing7 = m_Phasor.Spacing[7];
	dlg2.m_Spacing8 = m_Phasor.Spacing[8];
	dlg2.m_Orientation1 = m_Phasor.Orientation[1];
	dlg2.m_Orientation2 = m_Phasor.Orientation[2];
	dlg2.m_Orientation3 = m_Phasor.Orientation[3];
	dlg2.m_Orientation4 = m_Phasor.Orientation[4];
	dlg2.m_Orientation5 = m_Phasor.Orientation[5];
	dlg2.m_Orientation6 = m_Phasor.Orientation[6];
	dlg2.m_Orientation7 = m_Phasor.Orientation[7];
	dlg2.m_Orientation8 = m_Phasor.Orientation[8];
	dlg2.m_Face1 = m_Phasor.FaceWidth[1];
	dlg2.m_Face2 = m_Phasor.FaceWidth[2];
	dlg2.m_Face3 = m_Phasor.FaceWidth[3];
	dlg2.m_Face4 = m_Phasor.FaceWidth[4];
	dlg2.m_Face5 = m_Phasor.FaceWidth[5];
	dlg2.m_Face6 = m_Phasor.FaceWidth[6];
	dlg2.m_Face7 = m_Phasor.FaceWidth[7];
	dlg2.m_Face8 = m_Phasor.FaceWidth[8];
	dlg2.m_TopFace1 = m_Phasor.TopFaceWidth[1];
	dlg2.m_TopFace2 = m_Phasor.TopFaceWidth[2];
	dlg2.m_TopFace3 = m_Phasor.TopFaceWidth[3];
	dlg2.m_TopFace4 = m_Phasor.TopFaceWidth[4];
	dlg2.m_TopFace5 = m_Phasor.TopFaceWidth[5];
	dlg2.m_TopFace6 = m_Phasor.TopFaceWidth[6];
	dlg2.m_TopFace7 = m_Phasor.TopFaceWidth[7];
	dlg2.m_TopFace8 = m_Phasor.TopFaceWidth[8];
	dlg2.m_Velocity1 = m_Phasor.VelocityFactor[1];
	dlg2.m_Velocity2 = m_Phasor.VelocityFactor[2];
	dlg2.m_Velocity3 = m_Phasor.VelocityFactor[3];
	dlg2.m_Velocity4 = m_Phasor.VelocityFactor[4];
	dlg2.m_Velocity5 = m_Phasor.VelocityFactor[5];
	dlg2.m_Velocity6 = m_Phasor.VelocityFactor[6];
	dlg2.m_Velocity7 = m_Phasor.VelocityFactor[7];
	dlg2.m_Velocity8 = m_Phasor.VelocityFactor[8];
	dlg2.m_Towers = m_Phasor.Towers;
	
	i=dlg2.DoModal();
	if(i!=IDCANCEL)
	{
		m_Phasor.Height[1]=dlg2.m_Height1;
		m_Phasor.Height[2]=dlg2.m_Height2;
		m_Phasor.Height[3]=dlg2.m_Height3;
		m_Phasor.Height[4]=dlg2.m_Height4;
		m_Phasor.Height[5]=dlg2.m_Height5;
		m_Phasor.Height[6]=dlg2.m_Height6;
		m_Phasor.Height[7]=dlg2.m_Height7;
		m_Phasor.Height[8]=dlg2.m_Height8;
		m_Phasor.Spacing[1]=dlg2.m_Spacing1;
		m_Phasor.Spacing[2]=dlg2.m_Spacing2;
		m_Phasor.Spacing[3]=dlg2.m_Spacing3;
		m_Phasor.Spacing[4]=dlg2.m_Spacing4;
		m_Phasor.Spacing[5]=dlg2.m_Spacing5;
		m_Phasor.Spacing[6]=dlg2.m_Spacing6;
		m_Phasor.Spacing[7]=dlg2.m_Spacing7;
		m_Phasor.Spacing[8]=dlg2.m_Spacing8;
		m_Phasor.Orientation[1]=dlg2.m_Orientation1;
		m_Phasor.Orientation[2]=dlg2.m_Orientation2;
		m_Phasor.Orientation[3]=dlg2.m_Orientation3;
		m_Phasor.Orientation[4]=dlg2.m_Orientation4;
		m_Phasor.Orientation[5]=dlg2.m_Orientation5;
		m_Phasor.Orientation[6]=dlg2.m_Orientation6;
		m_Phasor.Orientation[7]=dlg2.m_Orientation7;
		m_Phasor.Orientation[8]=dlg2.m_Orientation8;
		m_Phasor.FaceWidth[1]=dlg2.m_Face1;
		m_Phasor.FaceWidth[2]=dlg2.m_Face2;
		m_Phasor.FaceWidth[3]=dlg2.m_Face3;
		m_Phasor.FaceWidth[4]=dlg2.m_Face4;
		m_Phasor.FaceWidth[5]=dlg2.m_Face5;
		m_Phasor.FaceWidth[6]=dlg2.m_Face6;
		m_Phasor.FaceWidth[7]=dlg2.m_Face7;
		m_Phasor.FaceWidth[8]=dlg2.m_Face8;
		m_Phasor.TopFaceWidth[1]=dlg2.m_TopFace1;
		m_Phasor.TopFaceWidth[2]=dlg2.m_TopFace2;
		m_Phasor.TopFaceWidth[3]=dlg2.m_TopFace3;
		m_Phasor.TopFaceWidth[4]=dlg2.m_TopFace4;
		m_Phasor.TopFaceWidth[5]=dlg2.m_TopFace5;
		m_Phasor.TopFaceWidth[6]=dlg2.m_TopFace6;
		m_Phasor.TopFaceWidth[7]=dlg2.m_TopFace7;
		m_Phasor.TopFaceWidth[8]=dlg2.m_TopFace8;
		m_Phasor.VelocityFactor[1]=dlg2.m_Velocity1;
		m_Phasor.VelocityFactor[2]=dlg2.m_Velocity2;
		m_Phasor.VelocityFactor[3]=dlg2.m_Velocity3;
		m_Phasor.VelocityFactor[4]=dlg2.m_Velocity4;
		m_Phasor.VelocityFactor[5]=dlg2.m_Velocity5;
		m_Phasor.VelocityFactor[6]=dlg2.m_Velocity6;
		m_Phasor.VelocityFactor[7]=dlg2.m_Velocity7;
		m_Phasor.VelocityFactor[8]=dlg2.m_Velocity8;
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg3(CDialogModes & dlg3)
{
int i;
	dlg3.m_ModeName1=m_Phasor.ModeName[1];
	dlg3.m_ModeName2=m_Phasor.ModeName[2];
	dlg3.m_ModeName3=m_Phasor.ModeName[3];
	dlg3.m_Modes=m_Phasor.Modes;

	i=dlg3.DoModal();
	if(i!=IDCANCEL)
	{
		m_Phasor.ModeName[1]=dlg3.m_ModeName1;
		m_Phasor.ModeName[2]=dlg3.m_ModeName2;
		m_Phasor.ModeName[3]=dlg3.m_ModeName3;
		m_Phasor.Modes=dlg3.m_Modes;
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg4(CDialogFields & dlg4, double FieldRatio[], 
						double FieldPhase[], const CString &ModeName, int Towers, 
						double &SystemPower)
{
int i;
	dlg4.m_Ratio1=FieldRatio[1];
	dlg4.m_Ratio2=FieldRatio[2];
	dlg4.m_Ratio3=FieldRatio[3];
	dlg4.m_Ratio4=FieldRatio[4];
	dlg4.m_Ratio5=FieldRatio[5];
	dlg4.m_Ratio6=FieldRatio[6];
	dlg4.m_Ratio7=FieldRatio[7];
	dlg4.m_Ratio8=FieldRatio[8];
	dlg4.m_Towers=Towers;
	dlg4.m_Phase1=FieldPhase[1];
	dlg4.m_Phase2=FieldPhase[2];
	dlg4.m_Phase3=FieldPhase[3];
	dlg4.m_Phase4=FieldPhase[4];
	dlg4.m_Phase5=FieldPhase[5];
	dlg4.m_Phase6=FieldPhase[6];
	dlg4.m_Phase7=FieldPhase[7];
	dlg4.m_Phase8=FieldPhase[8];
	dlg4.m_Mode=ModeName;
	dlg4.m_SysPower=SystemPower;
	
	i=dlg4.DoModal();
	if(i!=IDCANCEL)
	{
		FieldRatio[1]=dlg4.m_Ratio1;
		FieldRatio[2]=dlg4.m_Ratio2;
		FieldRatio[3]=dlg4.m_Ratio3;
		FieldRatio[4]=dlg4.m_Ratio4;
		FieldRatio[5]=dlg4.m_Ratio5;
		FieldRatio[6]=dlg4.m_Ratio6;
		FieldRatio[7]=dlg4.m_Ratio7;
		FieldRatio[8]=dlg4.m_Ratio8;
		FieldPhase[1]=dlg4.m_Phase1;
		FieldPhase[2]=dlg4.m_Phase2;
		FieldPhase[3]=dlg4.m_Phase3;
		FieldPhase[4]=dlg4.m_Phase4;
		FieldPhase[5]=dlg4.m_Phase5;
		FieldPhase[6]=dlg4.m_Phase6;
		FieldPhase[7]=dlg4.m_Phase7;
		FieldPhase[8]=dlg4.m_Phase8;
		SystemPower=dlg4.m_SysPower;
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg5(CDialogTline & dlg5, double TlineLength [ ], double TlineVelocity [ ], 
						double FieldRatio [ ], const CString & ModeName, int Towers)
{
int i;
	dlg5.m_Length1=TlineLength[1];
	dlg5.m_Length2=TlineLength[2];
	dlg5.m_Length3=TlineLength[3];
	dlg5.m_Length4=TlineLength[4];
	dlg5.m_Length5=TlineLength[5];
	dlg5.m_Length6=TlineLength[6];
	dlg5.m_Length7=TlineLength[7];
	dlg5.m_Length8=TlineLength[8];
	dlg5.m_Towers=Towers;
	dlg5.m_Velocity1=TlineVelocity[1];
	dlg5.m_Velocity2=TlineVelocity[2];
	dlg5.m_Velocity3=TlineVelocity[3];
	dlg5.m_Velocity4=TlineVelocity[4];
	dlg5.m_Velocity5=TlineVelocity[5];
	dlg5.m_Velocity6=TlineVelocity[6];
	dlg5.m_Velocity7=TlineVelocity[7];
	dlg5.m_Velocity8=TlineVelocity[8];
	dlg5.m_Mode=ModeName;
	dlg5.m_Ratio[1]=FieldRatio[1];
	dlg5.m_Ratio[2]=FieldRatio[2];
	dlg5.m_Ratio[3]=FieldRatio[3];
	dlg5.m_Ratio[4]=FieldRatio[4];
	dlg5.m_Ratio[5]=FieldRatio[5];
	dlg5.m_Ratio[6]=FieldRatio[6];
	dlg5.m_Ratio[7]=FieldRatio[7];
	dlg5.m_Ratio[8]=FieldRatio[8];
	
	i=dlg5.DoModal();
	if(i!=IDCANCEL)
	{
		TlineLength[1]=dlg5.m_Length1;
		TlineLength[2]=dlg5.m_Length2;
		TlineLength[3]=dlg5.m_Length3;
		TlineLength[4]=dlg5.m_Length4;
		TlineLength[5]=dlg5.m_Length5;
		TlineLength[6]=dlg5.m_Length6;
		TlineLength[7]=dlg5.m_Length7;
		TlineLength[8]=dlg5.m_Length8;
		TlineVelocity[1]=dlg5.m_Velocity1;
		TlineVelocity[2]=dlg5.m_Velocity2;
		TlineVelocity[3]=dlg5.m_Velocity3;
		TlineVelocity[4]=dlg5.m_Velocity4;
		TlineVelocity[5]=dlg5.m_Velocity5;
		TlineVelocity[6]=dlg5.m_Velocity6;
		TlineVelocity[7]=dlg5.m_Velocity7;
		TlineVelocity[8]=dlg5.m_Velocity8;
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg6(CDialogPhasing & dlg6,Cmplx DriveImpedance[],Cmplx DriveCurrent[],
						double TowerPower[],double TlinePhase[],CString PDType[],
						double PDPhase[],double PShifter[],double &BusPhase,double &CPTeePhase,
						int towers, double Frequency, double FieldRatio[],int &PwrDivider,int CoilDBase,BOOL &BeenCalculated, Cmplx &BusImped, double ACU[],
						int &hipower, double uhtop[],double uhbottom[],double uhmutual[],CString title,Cmplx PDImped[],BOOL &SingleTower,int &uh)
{
//set values in dialog box;
dlg6.uh=uh;
dlg6.towers=towers;
dlg6.Frequency=Frequency;
dlg6.m_CPTee=CPTeePhase;
dlg6.m_BusPhase=int(BusPhase);
dlg6.m_PShifter1=PShifter[1];
dlg6.m_PShifter2=PShifter[2];
dlg6.m_PShifter3=PShifter[3];
dlg6.m_PShifter4=PShifter[4];
dlg6.m_PShifter5=PShifter[5];
dlg6.m_PShifter6=PShifter[6];
dlg6.m_PShifter7=PShifter[7];
dlg6.m_PShifter8=PShifter[8];
dlg6.m_PDPhase1=PDPhase[1];
dlg6.m_PDPhase2=PDPhase[2];
dlg6.m_PDPhase3=PDPhase[3];
dlg6.m_PDPhase4=PDPhase[4];
dlg6.m_PDPhase5=PDPhase[5];
dlg6.m_PDPhase6=PDPhase[6];
dlg6.m_PDPhase7=PDPhase[7];
dlg6.m_PDPhase8=PDPhase[8];
dlg6.FieldRatio[1]=FieldRatio[1];
dlg6.FieldRatio[2]=FieldRatio[2];
dlg6.FieldRatio[3]=FieldRatio[3];
dlg6.FieldRatio[4]=FieldRatio[4];
dlg6.FieldRatio[5]=FieldRatio[5];
dlg6.FieldRatio[6]=FieldRatio[6];
dlg6.FieldRatio[7]=FieldRatio[7];
dlg6.FieldRatio[8]=FieldRatio[8];
dlg6.m_PDType1=PDType[1];
dlg6.m_PDType2=PDType[2];
dlg6.m_PDType3=PDType[3];
dlg6.m_PDType4=PDType[4];
dlg6.m_PDType5=PDType[5];
dlg6.m_PDType6=PDType[6];
dlg6.m_PDType7=PDType[7];
dlg6.m_PDType8=PDType[8];
dlg6.TlinePhase[1]=TlinePhase[1];
dlg6.TlinePhase[2]=TlinePhase[2];
dlg6.TlinePhase[3]=TlinePhase[3];
dlg6.TlinePhase[4]=TlinePhase[4];
dlg6.TlinePhase[5]=TlinePhase[5];
dlg6.TlinePhase[6]=TlinePhase[6];
dlg6.TlinePhase[7]=TlinePhase[7];
dlg6.TlinePhase[8]=TlinePhase[8];
dlg6.TowerPower[1]=TowerPower[1];
dlg6.TowerPower[2]=TowerPower[2];
dlg6.TowerPower[3]=TowerPower[3];
dlg6.TowerPower[4]=TowerPower[4];
dlg6.TowerPower[5]=TowerPower[5];
dlg6.TowerPower[6]=TowerPower[6];
dlg6.TowerPower[7]=TowerPower[7];
dlg6.TowerPower[8]=TowerPower[8];
dlg6.DriveCurrent[1]=DriveCurrent[1];
dlg6.DriveCurrent[2]=DriveCurrent[2];
dlg6.DriveCurrent[3]=DriveCurrent[3];
dlg6.DriveCurrent[4]=DriveCurrent[4];
dlg6.DriveCurrent[5]=DriveCurrent[5];
dlg6.DriveCurrent[6]=DriveCurrent[6];
dlg6.DriveCurrent[7]=DriveCurrent[7];
dlg6.DriveCurrent[8]=DriveCurrent[8];
dlg6.DriveImpedance[1]=DriveImpedance[1];
dlg6.DriveImpedance[2]=DriveImpedance[2];
dlg6.DriveImpedance[3]=DriveImpedance[3];
dlg6.DriveImpedance[4]=DriveImpedance[4];
dlg6.DriveImpedance[5]=DriveImpedance[5];
dlg6.DriveImpedance[6]=DriveImpedance[6];
dlg6.DriveImpedance[7]=DriveImpedance[7];
dlg6.DriveImpedance[8]=DriveImpedance[8];
dlg6.m_ACU1=ACU[1];
dlg6.m_ACU2=ACU[2];
dlg6.m_ACU3=ACU[3];
dlg6.m_ACU4=ACU[4];
dlg6.m_ACU5=ACU[5];
dlg6.m_ACU6=ACU[6];
dlg6.m_ACU7=ACU[7];
dlg6.m_ACU8=ACU[8];
for(int j=1;j<=8;j++)
{
	dlg6.uhtop[j]=uhtop[j];
	dlg6.uhbottom[j]=uhbottom[j];
	dlg6.uhmutual[j]=uhmutual[j];
	dlg6.finpdz[j]=PDImped[j];
}
dlg6.PwrDivider=PwrDivider;
dlg6.CoilDBase=CoilDBase;
dlg6.BusImped=BusImped;
dlg6.BeenCalculated=BeenCalculated;
dlg6.title=title;
dlg6.hipower=hipower;

int i;
i=dlg6.DoModal();
	if(i!=IDCANCEL)
	{
		CPTeePhase=dlg6.m_CPTee;
		BusPhase=dlg6.m_BusPhase;
		PShifter[1]=dlg6.m_PShifter1;
		PShifter[2]=dlg6.m_PShifter2;
		PShifter[3]=dlg6.m_PShifter3;
		PShifter[4]=dlg6.m_PShifter4;
		PShifter[5]=dlg6.m_PShifter5;
		PShifter[6]=dlg6.m_PShifter6;
		PShifter[7]=dlg6.m_PShifter7;
		PShifter[8]=dlg6.m_PShifter8;
		PDPhase[1]=dlg6.m_PDPhase1;
		PDPhase[2]=dlg6.m_PDPhase2;
		PDPhase[3]=dlg6.m_PDPhase3;
		PDPhase[4]=dlg6.m_PDPhase4;
		PDPhase[5]=dlg6.m_PDPhase5;
		PDPhase[6]=dlg6.m_PDPhase6;
		PDPhase[7]=dlg6.m_PDPhase7;
		PDPhase[8]=dlg6.m_PDPhase8;
		PDType[1]=dlg6.m_PDType1;
		PDType[2]=dlg6.m_PDType2;
		PDType[3]=dlg6.m_PDType3;
		PDType[4]=dlg6.m_PDType4;
		PDType[5]=dlg6.m_PDType5;
		PDType[6]=dlg6.m_PDType6;
		PDType[7]=dlg6.m_PDType7;
		PDType[8]=dlg6.m_PDType8;
		ACU[1]=dlg6.m_ACU1;
		ACU[2]=dlg6.m_ACU2;
		ACU[3]=dlg6.m_ACU3;
		ACU[4]=dlg6.m_ACU4;
		ACU[5]=dlg6.m_ACU5;
		ACU[6]=dlg6.m_ACU6;
		ACU[7]=dlg6.m_ACU7;
		ACU[8]=dlg6.m_ACU8;
		PwrDivider=dlg6.PwrDivider;
		BusImped=dlg6.BusImped;
		hipower=dlg6.hipower;
		SingleTower=dlg6.singletower;
		uh=dlg6.uh;
		for(int j=1;j<=8;j++)
		{
			uhtop[j]=dlg6.uhtop[j];
			uhbottom[j]=dlg6.uhbottom[j];
			uhmutual[j]=dlg6.uhmutual[j];
			PDImped[j]=dlg6.finpdz[j];
		}
		BeenCalculated=dlg6.BeenCalculated;

		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg7(CDialogCommon & dlg7)
{
int i,j;
	dlg7.Check1_1=m_Phasor.CommonComponents[1][1];
	dlg7.Check1_2=m_Phasor.CommonComponents[1][2];
	dlg7.Check1_3=m_Phasor.CommonComponents[1][3];
	dlg7.Check1_4=m_Phasor.CommonComponents[1][4];
	
	dlg7.Check2_1=m_Phasor.CommonComponents[2][1];
	dlg7.Check2_2=m_Phasor.CommonComponents[2][2];
	dlg7.Check2_3=m_Phasor.CommonComponents[2][3];
	dlg7.Check2_4=m_Phasor.CommonComponents[2][4];
	
	dlg7.Check3_1=m_Phasor.CommonComponents[3][1];
	dlg7.Check3_2=m_Phasor.CommonComponents[3][2];
	dlg7.Check3_3=m_Phasor.CommonComponents[3][3];
	dlg7.Check3_4=m_Phasor.CommonComponents[3][4];
	
	dlg7.Check4_1=m_Phasor.CommonComponents[4][1];
	dlg7.Check4_2=m_Phasor.CommonComponents[4][2];
	dlg7.Check4_3=m_Phasor.CommonComponents[4][3];
	dlg7.Check4_4=m_Phasor.CommonComponents[4][4];
	
	dlg7.Check5_1=m_Phasor.CommonComponents[5][1];
	dlg7.Check5_2=m_Phasor.CommonComponents[5][2];
	dlg7.Check5_3=m_Phasor.CommonComponents[5][3];
	dlg7.Check5_4=m_Phasor.CommonComponents[5][4];
	
	dlg7.Check6_1=m_Phasor.CommonComponents[6][1];
	dlg7.Check6_2=m_Phasor.CommonComponents[6][2];
	dlg7.Check6_3=m_Phasor.CommonComponents[6][3];
	dlg7.Check6_4=m_Phasor.CommonComponents[6][4];
	
	dlg7.Check7_1=m_Phasor.CommonComponents[7][1];
	dlg7.Check7_2=m_Phasor.CommonComponents[7][2];
	dlg7.Check7_3=m_Phasor.CommonComponents[7][3];
	dlg7.Check7_4=m_Phasor.CommonComponents[7][4];
	
	dlg7.Check8_1=m_Phasor.CommonComponents[8][1];
	dlg7.Check8_2=m_Phasor.CommonComponents[8][2];
	dlg7.Check8_3=m_Phasor.CommonComponents[8][3];
	dlg7.Check8_4=m_Phasor.CommonComponents[8][4];
	dlg7.Towers=m_Phasor.Towers;
	dlg7.Modes=m_Phasor.Modes;
	
	for(i=1;i<=3;i++)
		for(j=1;j<=m_Phasor.Towers;j++)
		{
			dlg7.FieldRatio[i][j]=m_Phasor.FieldRatio[i][j];
			dlg7.ModeName[i]=m_Phasor.ModeName[i];
		}
		
	i=dlg7.DoModal();
	if(i!=IDCANCEL)
	{
		m_Phasor.CommonComponents[1][1]=dlg7.Check1_1;
		m_Phasor.CommonComponents[1][2]=dlg7.Check1_2;
		m_Phasor.CommonComponents[1][3]=dlg7.Check1_3;
		m_Phasor.CommonComponents[1][4]=dlg7.Check1_4;
		
		m_Phasor.CommonComponents[2][1]=dlg7.Check2_1;
		m_Phasor.CommonComponents[2][2]=dlg7.Check2_2;
		m_Phasor.CommonComponents[2][3]=dlg7.Check2_3;
		m_Phasor.CommonComponents[2][4]=dlg7.Check2_4;
		
		m_Phasor.CommonComponents[3][1]=dlg7.Check3_1;
		m_Phasor.CommonComponents[3][2]=dlg7.Check3_2;
		m_Phasor.CommonComponents[3][3]=dlg7.Check3_3;
		m_Phasor.CommonComponents[3][4]=dlg7.Check3_4;
		
		m_Phasor.CommonComponents[4][1]=dlg7.Check4_1;
		m_Phasor.CommonComponents[4][2]=dlg7.Check4_2;
		m_Phasor.CommonComponents[4][3]=dlg7.Check4_3;
		m_Phasor.CommonComponents[4][4]=dlg7.Check4_4;
		
		m_Phasor.CommonComponents[5][1]=dlg7.Check5_1;
		m_Phasor.CommonComponents[5][2]=dlg7.Check5_2;
		m_Phasor.CommonComponents[5][3]=dlg7.Check5_3;
		m_Phasor.CommonComponents[5][4]=dlg7.Check5_4;
		
		m_Phasor.CommonComponents[6][1]=dlg7.Check6_1;
		m_Phasor.CommonComponents[6][2]=dlg7.Check6_2;
		m_Phasor.CommonComponents[6][3]=dlg7.Check6_3;
		m_Phasor.CommonComponents[6][4]=dlg7.Check6_4;
		
		m_Phasor.CommonComponents[7][1]=dlg7.Check7_1;
		m_Phasor.CommonComponents[7][2]=dlg7.Check7_2;
		m_Phasor.CommonComponents[7][3]=dlg7.Check7_3;
		m_Phasor.CommonComponents[7][4]=dlg7.Check7_4;
		
		m_Phasor.CommonComponents[8][1]=dlg7.Check8_1;
		m_Phasor.CommonComponents[8][2]=dlg7.Check8_2;
		m_Phasor.CommonComponents[8][3]=dlg7.Check8_3;
		m_Phasor.CommonComponents[8][4]=dlg7.Check8_4;
		
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg8(CDialogTeeDesign & dlg8, double Frequency, double Power, double TeePhase, Cmplx LoadImpedance, double TeeCap[], double TeeInd[], double TeeCurrent[], double TeeVoltage[], double TeeReactance[], char* title, BOOL designed, int uh, double rrin)
{
int i;
	
	dlg8.uh=uh;
	dlg8.Frequency=Frequency;
	dlg8.Power=fabs(Power);
	dlg8.TeePhase=TeePhase;
	dlg8.LoadImpedance=Cmplx(fabs(LoadImpedance.getre()),LoadImpedance.getim());
	dlg8.MinCoilReactance=40;
	dlg8.TeeCap[1]=TeeCap[1];
	dlg8.TeeCap[2]=TeeCap[2];
	dlg8.TeeCap[3]=TeeCap[3];
	dlg8.TeeInd[1]=TeeInd[1];
	dlg8.TeeInd[2]=TeeInd[2];
	dlg8.TeeInd[3]=TeeInd[3];
	dlg8.TeeCurrent[1]=TeeCurrent[1];
	dlg8.TeeCurrent[2]=TeeCurrent[2];
	dlg8.TeeCurrent[3]=TeeCurrent[3];
	dlg8.TeeVoltage[1]=TeeVoltage[1];
	dlg8.TeeVoltage[2]=TeeVoltage[2];
	dlg8.TeeVoltage[3]=TeeVoltage[3];
	dlg8.TeeReactance[1] = TeeReactance[1];
	dlg8.TeeReactance[2] = TeeReactance[2];
	dlg8.TeeReactance[3] = TeeReactance[3];
	dlg8.title = title;
	dlg8.designed = designed;
	dlg8.rrin = rrin;
	dlg8.p_Phasor = &m_Phasor;
	i=dlg8.DoModal();
	if(i!=IDCANCEL)
	{
		TeeCap[1]=dlg8.TeeCap[1];
		TeeCap[2]=dlg8.TeeCap[2];
		TeeCap[3]=dlg8.TeeCap[3];
		TeeInd[1]=dlg8.TeeInd[1];
		TeeInd[2]=dlg8.TeeInd[2];
		TeeInd[3]=dlg8.TeeInd[3];
		TeeCurrent[1]=dlg8.TeeCurrent[1];
		TeeCurrent[2]=dlg8.TeeCurrent[2];
		TeeCurrent[3]=dlg8.TeeCurrent[3];
		TeeVoltage[1]=dlg8.TeeVoltage[1];
		TeeVoltage[2]=dlg8.TeeVoltage[2];
		TeeVoltage[3]=dlg8.TeeVoltage[3];
		TeeReactance[1] = dlg8.TeeReactance[1];
		TeeReactance[2] = dlg8.TeeReactance[2];
		TeeReactance[3] = dlg8.TeeReactance[3];
		if(i==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

void CPhasorDoc::OnDoWizard() 
{
double rrin;
double omega;
	// Create the dialog box object
	CDialogCall dlg1;
	CDialogMMA dlg2;
	CDialogModes dlg3;
	CDialogFields dlg4;
	CDialogTline dlg5;
	CDialogPhasing dlg6;
	CDialogCommon dlg7;
	CDialogTeeDesign dlg8;
	CDialogPiDesign dlg9;
	CDialogCommonTeeDesign dlg10;
	CDialogZeroDegPhaseDesign dlg11;
	CDialogAnalysisFreq dlg12;
	CDialogTLineAdjust dlg13;

	BOOL cont=TRUE;
	static int i,j;
	if(PhasorCompleted)//if we are done, we start at 64 and work backwards
		i=-1;
	PhasorCompleted=FALSE;

	//switch to data view
	OnViewView1();

	if(position>1)
		omega=8*atan(1.)*m_Phasor.Frequency;
	UpdateAllViews(NULL);
	//get view for scrollbar stuff later
	POSITION pos = GetFirstViewPosition();
	CView* pView = GetNextView(pos);

	//begin while so they can go forward or back.
	while(cont==TRUE)
	{
		switch(position)
		{
		case 1:
			i=DoDlg1(dlg1);
			position+=i;
			if(i==1)
			{
				m_strTitle=m_Phasor.Call;
				omega=8*atan(1.)*m_Phasor.Frequency;
			}
			UpdateAllViews(NULL);
			break;
		case 2:
			i=DoDlg2(dlg2);
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 3:
			i=DoDlg3(dlg3);
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 4:
			if(i==1)
                for(j=m_Phasor.Towers+1;j<=8;j++)
                {
                    m_Phasor.FieldRatio[1][j]=0;
                    m_Phasor.FieldPhase[1][j]=0;
                }
            i=DoDlg4(dlg4, m_Phasor.FieldRatio[1],
				m_Phasor.FieldPhase[1],m_Phasor.ModeName[1],
				m_Phasor.Towers,m_Phasor.SystemPower[1]);
			if(m_Phasor.Modes==1&&i==1)
			{
				BeginWaitCursor();
				m_Phasor.MmaDrive(pView->GetParentFrame()->m_hWnd);
				EndWaitCursor();	
			}
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 5:
			if(m_Phasor.Modes>=2)
			{
			    if(i==1)
                    for(j=m_Phasor.Towers+1;j<=8;j++)
                    {
                        m_Phasor.FieldRatio[2][j]=0;
                        m_Phasor.FieldPhase[2][j]=0;
                    }
				i=DoDlg4(dlg4, m_Phasor.FieldRatio[2],
					m_Phasor.FieldPhase[2],m_Phasor.ModeName[2],
					m_Phasor.Towers,m_Phasor.SystemPower[2]);
				if(m_Phasor.Modes==2&&i==1)
				{
					BeginWaitCursor();
					m_Phasor.MmaDrive(pView->GetParentFrame()->m_hWnd);
					EndWaitCursor();	
				}
			}
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 6:
			if(m_Phasor.Modes==3)
			{
			    if(i==1)
                    for(j=m_Phasor.Towers+1;j<=8;j++)
                    {
                        m_Phasor.FieldRatio[3][j]=0;
                        m_Phasor.FieldPhase[3][j]=0;
                    }
				i=DoDlg4(dlg4, m_Phasor.FieldRatio[3],
					m_Phasor.FieldPhase[3],m_Phasor.ModeName[3],
					m_Phasor.Towers,m_Phasor.SystemPower[3]);
				if(i==1)
				{
					BeginWaitCursor();
					m_Phasor.MmaDrive(pView->GetParentFrame()->m_hWnd);
					EndWaitCursor();
				}
			}
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 7:
			i=DoDlg5(dlg5, m_Phasor.TlineLength[1],
				m_Phasor.TlineVelocity[1], 
				m_Phasor.FieldRatio[1], m_Phasor.ModeName[1],
				m_Phasor.Towers);
			position+=i;
			if(i==1)
			{
				for(j=1;j<=m_Phasor.Towers;j++)
				{
					m_Phasor.TlineLength[2][j]=m_Phasor.TlineLength[1][j];
					m_Phasor.TlineLength[3][j]=m_Phasor.TlineLength[1][j];
					m_Phasor.TlineVelocity[2][j]=m_Phasor.TlineVelocity[1][j];
					m_Phasor.TlineVelocity[3][j]=m_Phasor.TlineVelocity[1][j];
				}
			}
//			if(m_Phasor.Modes==1&&i==1)
				m_Phasor.TLine();
			UpdateAllViews(NULL);
			break;
		case 8:
/*			if(m_Phasor.Modes>=2)
			{
				i=DoDlg5(dlg5, m_Phasor.TlineLength[2],
					m_Phasor.TlineVelocity[2], 
					m_Phasor.FieldRatio[2], m_Phasor.ModeName[2],
					m_Phasor.Towers);
				if(m_Phasor.Modes==2&&i==1)
					m_Phasor.TLine();
			}
			if(i==1)
			{
				for(int j=1;j<=m_Phasor.Towers;j++)
				{
					m_Phasor.TlineLength[3][j]=m_Phasor.TlineLength[2][j];
					m_Phasor.TlineVelocity[3][j]=m_Phasor.TlineVelocity[2][j];
				}
			}*/
			position+=i;
			break;
		case 9:
/*			if(m_Phasor.Modes==3)
			{
				i=DoDlg5(dlg5, m_Phasor.TlineLength[3],
					m_Phasor.TlineVelocity[3], 
					m_Phasor.FieldRatio[3], m_Phasor.ModeName[3],
					m_Phasor.Towers);
				if(i==1)
					m_Phasor.TLine();
			}*/
			position+=i;
			break;
		case 10:
			if(i==1)
			{
				m_Phasor.BeenCalculated[1]=FALSE;
				m_Phasor.CPTeePhase[1]=-90;
			}
			i=DoDlg6(dlg6,m_Phasor.DriveImpedance[1],m_Phasor.DriveCurrent[1],
				m_Phasor.TowerPower[1],m_Phasor.TlinePhase[1],m_Phasor.PDType[1],
				m_Phasor.PDPhase[1],m_Phasor.PShifter[1],m_Phasor.BusPhase[1],
				m_Phasor.CPTeePhase[1],m_Phasor.Towers,m_Phasor.Frequency,
				m_Phasor.FieldRatio[1],m_Phasor.m_PwrDiv,m_Phasor.m_CoilDBase,m_Phasor.BeenCalculated[1], m_Phasor.BusImped[1],m_Phasor.ACU[1],
				m_Phasor.hipower[1],m_Phasor.uhtop[1],m_Phasor.uhbottom[1],m_Phasor.uhmutual[1],"System Phasing for Mode 1",m_Phasor.PDImped[1],m_Phasor.SingleTower[1],m_Phasor.uh[1]);
			if(i==1)
				m_Phasor.BeenCalculated[1]=TRUE;
			else
				m_Phasor.BeenCalculated[1]=FALSE;
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 11:
			if(m_Phasor.Modes>=2)
			{
				if(i==1)
				{
					m_Phasor.BeenCalculated[2]=FALSE;
					m_Phasor.CPTeePhase[2]=-90;
				}
				i=DoDlg6(dlg6,m_Phasor.DriveImpedance[2],m_Phasor.DriveCurrent[2],
					m_Phasor.TowerPower[2],m_Phasor.TlinePhase[2],m_Phasor.PDType[2],
					m_Phasor.PDPhase[2],m_Phasor.PShifter[2],m_Phasor.BusPhase[2],
					m_Phasor.CPTeePhase[2],m_Phasor.Towers,m_Phasor.Frequency,
					m_Phasor.FieldRatio[2],m_Phasor.m_PwrDiv,m_Phasor.m_CoilDBase,m_Phasor.BeenCalculated[2], m_Phasor.BusImped[2],m_Phasor.ACU[2],
					m_Phasor.hipower[2],m_Phasor.uhtop[2],m_Phasor.uhbottom[2],m_Phasor.uhmutual[2],"System Phasing for Mode 2",m_Phasor.PDImped[2],m_Phasor.SingleTower[2],m_Phasor.uh[2]);
			}
			if(i==1)
				m_Phasor.BeenCalculated[2]=TRUE;
			else
				m_Phasor.BeenCalculated[2]=FALSE;
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 12:
			if(m_Phasor.Modes==3)
			{
				if(i==1)
				{
					m_Phasor.BeenCalculated[3]=FALSE;
					m_Phasor.CPTeePhase[3]=-90;
				}
				i=DoDlg6(dlg6,m_Phasor.DriveImpedance[3],m_Phasor.DriveCurrent[3],
					m_Phasor.TowerPower[3],m_Phasor.TlinePhase[3],m_Phasor.PDType[3],
					m_Phasor.PDPhase[3],m_Phasor.PShifter[3],m_Phasor.BusPhase[3],
					m_Phasor.CPTeePhase[3],m_Phasor.Towers,m_Phasor.Frequency,
					m_Phasor.FieldRatio[3],m_Phasor.m_PwrDiv,m_Phasor.m_CoilDBase,m_Phasor.BeenCalculated[3], m_Phasor.BusImped[3],m_Phasor.ACU[3],
					m_Phasor.hipower[3],m_Phasor.uhtop[3],m_Phasor.uhbottom[3],m_Phasor.uhmutual[3],"System Phasing for Mode 3",m_Phasor.PDImped[3],m_Phasor.SingleTower[3],m_Phasor.uh[3]);
			}
			if(i==1)
				m_Phasor.BeenCalculated[3]=TRUE;
			else
				m_Phasor.BeenCalculated[3]=FALSE;
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 13:
			if(m_Phasor.Modes>1)
			{
				i=DoDlg7(dlg7);
			}
			position+=i;
			UpdateAllViews(NULL);
			break;
		case 14:
			if(!m_Phasor.SingleTower[1])
			{
				if(i>=0)
					CPTeeDesigned[1]=FALSE;
				i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.SystemPower[1],
					m_Phasor.CPTeePhase[1], m_Phasor.BusImped[1], m_Phasor.CPTeeCap[1],
					m_Phasor.CPTeeInd[1],m_Phasor.CPTeeCurrent[1],m_Phasor.CPTeeVoltage[1],
					m_Phasor.CPTeeReactance[1], "Common Point Tee Design for Mode 1", CPTeeDesigned[1],m_Phasor.uh[1]);
				if(i>0)
					CPTeeDesigned[1]=TRUE;
			}
			position+=i;
			UpdateAllViews(NULL);
			break;

		case 15: //case 15 and 16 design Tower 1 Mode 1
			if(i>=0)
				PShifterDesigned[1][1]=FALSE;
			if (m_Phasor.FieldRatio[1][1]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][1]=="Shunt" || m_Phasor.PDType[1][1]=="None")
				{
					if(m_Phasor.PShifter[1][1]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][1], 
							m_Phasor.PSCap[1][1], m_Phasor.PSInd[1][1], m_Phasor.PSCurrent[1][1], 
							m_Phasor.PSVoltage[1][1], "Zero Degree Phase Shifter for Tower 1 Mode 1", PShifterDesigned[1][1],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][1],
       						m_Phasor.PShifter[1][1], 50.0, m_Phasor.PSCap[1][1],
							m_Phasor.PSInd[1][1],m_Phasor.PSCurrent[1][1],
							m_Phasor.PSVoltage[1][1],m_Phasor.PSReactance[1][1],"Phase Shifter for Tower 1 Mode 1", PShifterDesigned[1][1],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][1]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][1], m_Phasor.TowerPower[1][1],
						m_Phasor.PDCap[1][1], m_Phasor.PDInd[1][1], m_Phasor.PDCurrent[1][1],
						m_Phasor.PDVoltage[1][1], m_Phasor.PDReactance[1][1],"Power Divider Pi Design for Tower 1 Mode 1", PShifterDesigned[1][1]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][1]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][1],
       						m_Phasor.PDPhase[1][1], 50.0, m_Phasor.PDCap[1][1],
							m_Phasor.PDInd[1][1],m_Phasor.PDCurrent[1][1],
							m_Phasor.PDVoltage[1][1],m_Phasor.PDReactance[1][1],"Power Divider for Tower 1 Mode 1", PShifterDesigned[1][1],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][1]=TRUE;
			break;
		
		case 16:
			if (m_Phasor.FieldRatio[1][1]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][1]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][1]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[1][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][1]=FALSE;
						ACUDesigned[2][1]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][1], m_Phasor.TowerPower[2][1],
						m_Phasor.ACU[1][1], m_Phasor.ACU[2][1],
						m_Phasor.DriveImpedance[1][1], m_Phasor.DriveImpedance[2][1],
						m_Phasor.ACUCap[1][1], m_Phasor.ACUCap[2][1],
						m_Phasor.ACUInd[1][1], m_Phasor.ACUInd[2][1],
						m_Phasor.ACUCurrent[1][1], m_Phasor.ACUCurrent[2][1],
						m_Phasor.ACUVoltage[1][1], m_Phasor.ACUVoltage[2][1], 
						m_Phasor.ACUReactance[1][1], m_Phasor.ACUReactance[2][1],
						ACUDesigned[1][1], ACUDesigned[2][1],"Common Component ACU Design for Tower 1 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][1]=TRUE;
						ACUDesigned[2][1]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[1][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][1]=FALSE;
						ACUDesigned[3][1]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][1], m_Phasor.TowerPower[3][1],
						m_Phasor.ACU[1][1], m_Phasor.ACU[3][1],
						m_Phasor.DriveImpedance[1][1], m_Phasor.DriveImpedance[3][1],
						m_Phasor.ACUCap[1][1], m_Phasor.ACUCap[3][1],
						m_Phasor.ACUInd[1][1], m_Phasor.ACUInd[3][1],
						m_Phasor.ACUCurrent[1][1], m_Phasor.ACUCurrent[3][1],
						m_Phasor.ACUVoltage[1][1], m_Phasor.ACUVoltage[3][1], 
						m_Phasor.ACUReactance[1][1], m_Phasor.ACUReactance[3][1],
						ACUDesigned[1][1], ACUDesigned[3][1],"Common Component ACU Design for Tower 1 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][1]=TRUE;
						ACUDesigned[3][1]=TRUE;
					}
				}
				else //design regular ACU alone for tower 1 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][1]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][1],
       					m_Phasor.ACU[1][1], m_Phasor.DriveImpedance[1][1], m_Phasor.ACUCap[1][1],
						m_Phasor.ACUInd[1][1],m_Phasor.ACUCurrent[1][1],
						m_Phasor.ACUVoltage[1][1],m_Phasor.ACUReactance[1][1],"ACU for Tower 1 Mode 1", ACUDesigned[1][1],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][1]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][1]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][1].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][1]/m_Phasor.DriveImpedance[2][1].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][1]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][1].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][1]/m_Phasor.DriveImpedance[3][1].getre()));
                }
			}
			else
			{
				ACUDesigned[1][1]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	
		
		case 17: //cases 17 and 18 design tower 2 mode 1
			if(i>=0)
				PShifterDesigned[1][2]=FALSE;
			if (m_Phasor.FieldRatio[1][2]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][2]=="Shunt" || m_Phasor.PDType[1][2]=="None")
				{
					if(m_Phasor.PShifter[1][2]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][2], 
							m_Phasor.PSCap[1][2], m_Phasor.PSInd[1][2], m_Phasor.PSCurrent[1][2], 
							m_Phasor.PSVoltage[1][2], "Zero Degree Phase Shifter for Tower 2 Mode 1", 
							PShifterDesigned[1][2],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][2],
       						m_Phasor.PShifter[1][2], 50.0, m_Phasor.PSCap[1][2],
							m_Phasor.PSInd[1][2],m_Phasor.PSCurrent[1][2],
							m_Phasor.PSVoltage[1][2],m_Phasor.PSReactance[1][2],"Phase Shifter for Tower 2 Mode 1", 
							PShifterDesigned[1][2],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][2]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][2], m_Phasor.TowerPower[1][2],
						m_Phasor.PDCap[1][2], m_Phasor.PDInd[1][2], m_Phasor.PDCurrent[1][2],
						m_Phasor.PDVoltage[1][2],m_Phasor.PDReactance[1][2],"Power Divider Pi Design for Tower 2 Mode 1", 
						PShifterDesigned[1][2]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][2]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][2],
       						m_Phasor.PDPhase[1][2], 50.0, m_Phasor.PDCap[1][2],
							m_Phasor.PDInd[1][2],m_Phasor.PDCurrent[1][2],
							m_Phasor.PDVoltage[1][2],m_Phasor.PDReactance[1][2],"Power Divider for Tower 2 Mode 1", 
							PShifterDesigned[1][2],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][2]=TRUE;
			break;
		
		case 18:
			if (m_Phasor.FieldRatio[1][2]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][2]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][2]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[2][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][2]=FALSE;
						ACUDesigned[2][2]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][2], m_Phasor.TowerPower[2][2],
						m_Phasor.ACU[1][2], m_Phasor.ACU[2][2],
						m_Phasor.DriveImpedance[1][2], m_Phasor.DriveImpedance[2][2],
						m_Phasor.ACUCap[1][2], m_Phasor.ACUCap[2][2],
						m_Phasor.ACUInd[1][2], m_Phasor.ACUInd[2][2],
						m_Phasor.ACUCurrent[1][2], m_Phasor.ACUCurrent[2][2],
						m_Phasor.ACUVoltage[1][2], m_Phasor.ACUVoltage[2][2], 
						m_Phasor.ACUReactance[1][2], m_Phasor.ACUReactance[2][2], 
						ACUDesigned[1][2], ACUDesigned[2][2],
						"Common Component ACU Design for Tower 2 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][2]=TRUE;
						ACUDesigned[2][2]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[2][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][2]=FALSE;
						ACUDesigned[3][2]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][2], m_Phasor.TowerPower[3][2],
						m_Phasor.ACU[1][2], m_Phasor.ACU[3][2],
						m_Phasor.DriveImpedance[1][2], m_Phasor.DriveImpedance[3][2],
						m_Phasor.ACUCap[1][2], m_Phasor.ACUCap[3][2],
						m_Phasor.ACUInd[1][2], m_Phasor.ACUInd[3][2],
						m_Phasor.ACUCurrent[1][2], m_Phasor.ACUCurrent[3][2],
						m_Phasor.ACUVoltage[1][2], m_Phasor.ACUVoltage[3][2], 
						m_Phasor.ACUReactance[1][2], m_Phasor.ACUReactance[3][2], 
						ACUDesigned[1][2], ACUDesigned[3][2],
						"Common Component ACU Design for Tower 2 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][2]=TRUE;
						ACUDesigned[3][2]=TRUE;
					}
				}
				else //design regular ACU alone for tower 1 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][2]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][2],
       					m_Phasor.ACU[1][2], m_Phasor.DriveImpedance[1][2], m_Phasor.ACUCap[1][2],
						m_Phasor.ACUInd[1][2],m_Phasor.ACUCurrent[1][2],
						m_Phasor.ACUVoltage[1][2],m_Phasor.ACUReactance[1][2],"ACU for Tower 2 Mode 1", ACUDesigned[1][2],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][2]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][2]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][2].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][2]/m_Phasor.DriveImpedance[2][2].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][2]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][2].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][2]/m_Phasor.DriveImpedance[3][2].getre()));
                }
			}
			else
			{
				ACUDesigned[1][2]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 19: //cases 19 and 20 design tower 3 mode 1
			if(i>=0)
				PShifterDesigned[1][3]=FALSE;
			if (m_Phasor.FieldRatio[1][3]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][3]=="Shunt" || m_Phasor.PDType[1][3]=="None")
				{
					if(m_Phasor.PShifter[1][3]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][3], 
							m_Phasor.PSCap[1][3], m_Phasor.PSInd[1][3], m_Phasor.PSCurrent[1][3], 
							m_Phasor.PSVoltage[1][3], "Zero Degree Phase Shifter for Tower 3 Mode 1", 
							PShifterDesigned[1][3],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][3],
       						m_Phasor.PShifter[1][3], 50.0, m_Phasor.PSCap[1][3],
							m_Phasor.PSInd[1][3],m_Phasor.PSCurrent[1][3],
							m_Phasor.PSVoltage[1][3],m_Phasor.PSReactance[1][3],"Phase Shifter for Tower 3 Mode 1", 
							PShifterDesigned[1][3],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][3]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][3], m_Phasor.TowerPower[1][3],
						m_Phasor.PDCap[1][3], m_Phasor.PDInd[1][3], m_Phasor.PDCurrent[1][3],
						m_Phasor.PDVoltage[1][3],m_Phasor.PDReactance[1][3],"Power Divider Pi Design for Tower 3 Mode 1", 
						PShifterDesigned[1][3]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][3]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][3],
       						m_Phasor.PDPhase[1][3], 50.0, m_Phasor.PDCap[1][3],
							m_Phasor.PDInd[1][3],m_Phasor.PDCurrent[1][3],
							m_Phasor.PDVoltage[1][3],m_Phasor.PDReactance[1][3],"Power Divider for Tower 3 Mode 1", 
							PShifterDesigned[1][3],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][3]=TRUE;
			break;
		
		case 20:
			if (m_Phasor.FieldRatio[1][3]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][3]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][3]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[3][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][3]=FALSE;
						ACUDesigned[2][3]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][3], m_Phasor.TowerPower[2][3],
						m_Phasor.ACU[1][3], m_Phasor.ACU[2][3],
						m_Phasor.DriveImpedance[1][3], m_Phasor.DriveImpedance[2][3],
						m_Phasor.ACUCap[1][3], m_Phasor.ACUCap[2][3],
						m_Phasor.ACUInd[1][3], m_Phasor.ACUInd[2][3],
						m_Phasor.ACUCurrent[1][3], m_Phasor.ACUCurrent[2][3],
						m_Phasor.ACUVoltage[1][3], m_Phasor.ACUVoltage[2][3], 
						m_Phasor.ACUReactance[1][3], m_Phasor.ACUReactance[2][3], 
						ACUDesigned[1][3], ACUDesigned[2][3],
						"Common Component ACU Design for Tower 3 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][3]=TRUE;
						ACUDesigned[2][3]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[3][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][3]=FALSE;
						ACUDesigned[3][3]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][3], m_Phasor.TowerPower[3][3],
						m_Phasor.ACU[1][3], m_Phasor.ACU[3][3],
						m_Phasor.DriveImpedance[1][3], m_Phasor.DriveImpedance[3][3],
						m_Phasor.ACUCap[1][3], m_Phasor.ACUCap[3][3],
						m_Phasor.ACUInd[1][3], m_Phasor.ACUInd[3][3],
						m_Phasor.ACUCurrent[1][3], m_Phasor.ACUCurrent[3][3],
						m_Phasor.ACUVoltage[1][3], m_Phasor.ACUVoltage[3][3], 
						m_Phasor.ACUReactance[1][3], m_Phasor.ACUReactance[3][3], 
						ACUDesigned[1][3], ACUDesigned[3][3],
						"Common Component ACU Design for Tower 3 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][3]=TRUE;
						ACUDesigned[3][3]=TRUE;
					}
				}
				else //design regular ACU alone for tower 3 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][3]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][3],
       					m_Phasor.ACU[1][3], m_Phasor.DriveImpedance[1][3], m_Phasor.ACUCap[1][3],
						m_Phasor.ACUInd[1][3],m_Phasor.ACUCurrent[1][3],
						m_Phasor.ACUVoltage[1][3],m_Phasor.ACUReactance[1][3],"ACU for Tower 3 Mode 1", ACUDesigned[1][3],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][3]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][3]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][3].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][3]/m_Phasor.DriveImpedance[2][3].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][3]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][3].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][3]/m_Phasor.DriveImpedance[3][3].getre()));
                }
			}
			else
			{
				ACUDesigned[1][3]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 21: //cases 21 and 22 design tower 4 mode 1
			if(i>=0)
				PShifterDesigned[1][4]=FALSE;
			if (m_Phasor.FieldRatio[1][4]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][4]=="Shunt" || m_Phasor.PDType[1][4]=="None")
				{
					if(m_Phasor.PShifter[1][4]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][4], 
							m_Phasor.PSCap[1][4], m_Phasor.PSInd[1][4], m_Phasor.PSCurrent[1][4], 
							m_Phasor.PSVoltage[1][4], "Zero Degree Phase Shifter for Tower 4 Mode 1", 
							PShifterDesigned[1][4],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][4],
       						m_Phasor.PShifter[1][4], 50.0, m_Phasor.PSCap[1][4],
							m_Phasor.PSInd[1][4],m_Phasor.PSCurrent[1][4],
							m_Phasor.PSVoltage[1][4],m_Phasor.PSReactance[1][4],"Phase Shifter for Tower 4 Mode 1", 
							PShifterDesigned[1][4],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][4]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][4], m_Phasor.TowerPower[1][4],
						m_Phasor.PDCap[1][4], m_Phasor.PDInd[1][4], m_Phasor.PDCurrent[1][4],
						m_Phasor.PDVoltage[1][4],m_Phasor.PDReactance[1][4],"Power Divider Pi Design for Tower 4 Mode 1", 
						PShifterDesigned[1][4]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][4]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][4],
       						m_Phasor.PDPhase[1][4], 50.0, m_Phasor.PDCap[1][4],
							m_Phasor.PDInd[1][4],m_Phasor.PDCurrent[1][4],
							m_Phasor.PDVoltage[1][4],m_Phasor.PDReactance[1][4],"Power Divider for Tower 4 Mode 1", 
							PShifterDesigned[1][4],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][4]=TRUE;
			break;
		
		case 22:
			if (m_Phasor.FieldRatio[1][4]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][4]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][4]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[4][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][4]=FALSE;
						ACUDesigned[2][4]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][4], m_Phasor.TowerPower[2][4],
						m_Phasor.ACU[1][4], m_Phasor.ACU[2][4],
						m_Phasor.DriveImpedance[1][4], m_Phasor.DriveImpedance[2][4],
						m_Phasor.ACUCap[1][4], m_Phasor.ACUCap[2][4],
						m_Phasor.ACUInd[1][4], m_Phasor.ACUInd[2][4],
						m_Phasor.ACUCurrent[1][4], m_Phasor.ACUCurrent[2][4],
						m_Phasor.ACUVoltage[1][4], m_Phasor.ACUVoltage[2][4], 
						m_Phasor.ACUReactance[1][4], m_Phasor.ACUReactance[2][4], 
						ACUDesigned[1][4], ACUDesigned[2][4],
						"Common Component ACU Design for Tower 4 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][4]=TRUE;
						ACUDesigned[2][4]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[4][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][4]=FALSE;
						ACUDesigned[3][4]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][4], m_Phasor.TowerPower[3][4],
						m_Phasor.ACU[1][4], m_Phasor.ACU[3][4],
						m_Phasor.DriveImpedance[1][4], m_Phasor.DriveImpedance[3][4],
						m_Phasor.ACUCap[1][4], m_Phasor.ACUCap[3][4],
						m_Phasor.ACUInd[1][4], m_Phasor.ACUInd[3][4],
						m_Phasor.ACUCurrent[1][4], m_Phasor.ACUCurrent[3][4],
						m_Phasor.ACUVoltage[1][4], m_Phasor.ACUVoltage[3][4], 
						m_Phasor.ACUReactance[1][4], m_Phasor.ACUReactance[3][4], 
						ACUDesigned[1][4], ACUDesigned[3][4],
						"Common Component ACU Design for Tower 4 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][4]=TRUE;
						ACUDesigned[3][4]=TRUE;
					}
				}
				else //design regular ACU alone for tower 4 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][4]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][4],
       					m_Phasor.ACU[1][4], m_Phasor.DriveImpedance[1][4], m_Phasor.ACUCap[1][4],
						m_Phasor.ACUInd[1][4],m_Phasor.ACUCurrent[1][4],
						m_Phasor.ACUVoltage[1][4],m_Phasor.ACUReactance[1][4],"ACU for Tower 4 Mode 1", ACUDesigned[1][4],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][4]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][4]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][4].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][4]/m_Phasor.DriveImpedance[2][4].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][4]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][4].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][4]/m_Phasor.DriveImpedance[3][4].getre()));
                }
			}
			else
			{
				ACUDesigned[1][4]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 23: //cases 23 and 24 design tower 5 mode 1
			if(i>=0)
				PShifterDesigned[1][5]=FALSE;
			if (m_Phasor.FieldRatio[1][5]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][5]=="Shunt" || m_Phasor.PDType[1][5]=="None")
				{
					if(m_Phasor.PShifter[1][5]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][5], 
							m_Phasor.PSCap[1][5], m_Phasor.PSInd[1][5], m_Phasor.PSCurrent[1][5], 
							m_Phasor.PSVoltage[1][5], "Zero Degree Phase Shifter for Tower 5 Mode 1", 
							PShifterDesigned[1][5],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][5],
       						m_Phasor.PShifter[1][5], 50.0, m_Phasor.PSCap[1][5],
							m_Phasor.PSInd[1][5],m_Phasor.PSCurrent[1][5],
							m_Phasor.PSVoltage[1][5],m_Phasor.PSReactance[1][5],"Phase Shifter for Tower 5 Mode 1", 
							PShifterDesigned[1][5],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][5]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][5], m_Phasor.TowerPower[1][5],
						m_Phasor.PDCap[1][5], m_Phasor.PDInd[1][5], m_Phasor.PDCurrent[1][5],
						m_Phasor.PDVoltage[1][5],m_Phasor.PDReactance[1][5],"Power Divider Pi Design for Tower 5 Mode 1", 
						PShifterDesigned[1][5]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][5]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][5],
       						m_Phasor.PDPhase[1][5], 50.0, m_Phasor.PDCap[1][5],
							m_Phasor.PDInd[1][5],m_Phasor.PDCurrent[1][5],
							m_Phasor.PDVoltage[1][5],m_Phasor.PDReactance[1][5],"Power Divider for Tower 5 Mode 1", 
							PShifterDesigned[1][5],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][5]=TRUE;
			break;
		
		case 24:
			if (m_Phasor.FieldRatio[1][5]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][5]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][5]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[5][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][5]=FALSE;
						ACUDesigned[2][5]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][5], m_Phasor.TowerPower[2][5],
						m_Phasor.ACU[1][5], m_Phasor.ACU[2][5],
						m_Phasor.DriveImpedance[1][5], m_Phasor.DriveImpedance[2][5],
						m_Phasor.ACUCap[1][5], m_Phasor.ACUCap[2][5],
						m_Phasor.ACUInd[1][5], m_Phasor.ACUInd[2][5],
						m_Phasor.ACUCurrent[1][5], m_Phasor.ACUCurrent[2][5],
						m_Phasor.ACUVoltage[1][5], m_Phasor.ACUVoltage[2][5], 
						m_Phasor.ACUReactance[1][5], m_Phasor.ACUReactance[2][5], 
						ACUDesigned[1][5], ACUDesigned[2][5],
						"Common Component ACU Design for Tower 5 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][5]=TRUE;
						ACUDesigned[2][5]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[5][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][5]=FALSE;
						ACUDesigned[3][5]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][5], m_Phasor.TowerPower[3][5],
						m_Phasor.ACU[1][5], m_Phasor.ACU[3][5],
						m_Phasor.DriveImpedance[1][5], m_Phasor.DriveImpedance[3][5],
						m_Phasor.ACUCap[1][5], m_Phasor.ACUCap[3][5],
						m_Phasor.ACUInd[1][5], m_Phasor.ACUInd[3][5],
						m_Phasor.ACUCurrent[1][5], m_Phasor.ACUCurrent[3][5],
						m_Phasor.ACUVoltage[1][5], m_Phasor.ACUVoltage[3][5], 
						m_Phasor.ACUReactance[1][5], m_Phasor.ACUReactance[3][5], 
						ACUDesigned[1][5], ACUDesigned[3][5],
						"Common Component ACU Design for Tower 5 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][5]=TRUE;
						ACUDesigned[3][5]=TRUE;
					}
				}
				else //design regular ACU alone for tower 5 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][5]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][5],
       					m_Phasor.ACU[1][5], m_Phasor.DriveImpedance[1][5], m_Phasor.ACUCap[1][5],
						m_Phasor.ACUInd[1][5],m_Phasor.ACUCurrent[1][5],
						m_Phasor.ACUVoltage[1][5],m_Phasor.ACUReactance[1][5],"ACU for Tower 5 Mode 1", ACUDesigned[1][5],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][5]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][5]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][5].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][5]/m_Phasor.DriveImpedance[2][5].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][5]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][5].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][5]/m_Phasor.DriveImpedance[3][5].getre()));
                }
			}
			else
			{
				ACUDesigned[1][5]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 25: //cases 25 and 26 design tower 6 mode 1
			if(i>=0)
				PShifterDesigned[1][6]=FALSE;
			if (m_Phasor.FieldRatio[1][6]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][6]=="Shunt" || m_Phasor.PDType[1][6]=="None")
				{
					if(m_Phasor.PShifter[1][6]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][6], 
							m_Phasor.PSCap[1][6], m_Phasor.PSInd[1][6], m_Phasor.PSCurrent[1][6], 
							m_Phasor.PSVoltage[1][6], "Zero Degree Phase Shifter for Tower 6 Mode 1", 
							PShifterDesigned[1][6],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][6],
       						m_Phasor.PShifter[1][6], 50.0, m_Phasor.PSCap[1][6],
							m_Phasor.PSInd[1][6],m_Phasor.PSCurrent[1][6],
							m_Phasor.PSVoltage[1][6],m_Phasor.PSReactance[1][6],"Phase Shifter for Tower 6 Mode 1", 
							PShifterDesigned[1][6],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][6]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][6], m_Phasor.TowerPower[1][6],
						m_Phasor.PDCap[1][6], m_Phasor.PDInd[1][6], m_Phasor.PDCurrent[1][6],
						m_Phasor.PDVoltage[1][6],m_Phasor.PDReactance[1][6],"Power Divider Pi Design for Tower 6 Mode 1", 
						PShifterDesigned[1][6]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][6]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][6],
       						m_Phasor.PDPhase[1][6], 50.0, m_Phasor.PDCap[1][6],
							m_Phasor.PDInd[1][6],m_Phasor.PDCurrent[1][6],
							m_Phasor.PDVoltage[1][6],m_Phasor.PDReactance[1][6],"Power Divider for Tower 6 Mode 1", 
							PShifterDesigned[1][6],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][6]=TRUE;
			break;
		
		case 26:
			if (m_Phasor.FieldRatio[1][6]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][6]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][6]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[6][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][6]=FALSE;
						ACUDesigned[2][6]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][6], m_Phasor.TowerPower[2][6],
						m_Phasor.ACU[1][6], m_Phasor.ACU[2][6],
						m_Phasor.DriveImpedance[1][6], m_Phasor.DriveImpedance[2][6],
						m_Phasor.ACUCap[1][6], m_Phasor.ACUCap[2][6],
						m_Phasor.ACUInd[1][6], m_Phasor.ACUInd[2][6],
						m_Phasor.ACUCurrent[1][6], m_Phasor.ACUCurrent[2][6],
						m_Phasor.ACUVoltage[1][6], m_Phasor.ACUVoltage[2][6], 
						m_Phasor.ACUReactance[1][6], m_Phasor.ACUReactance[2][6], 
						ACUDesigned[1][6], ACUDesigned[2][6],
						"Common Component ACU Design for Tower 6 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][6]=TRUE;
						ACUDesigned[2][6]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[6][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][6]=FALSE;
						ACUDesigned[3][6]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][6], m_Phasor.TowerPower[3][6],
						m_Phasor.ACU[1][6], m_Phasor.ACU[3][6],
						m_Phasor.DriveImpedance[1][6], m_Phasor.DriveImpedance[3][6],
						m_Phasor.ACUCap[1][6], m_Phasor.ACUCap[3][6],
						m_Phasor.ACUInd[1][6], m_Phasor.ACUInd[3][6],
						m_Phasor.ACUCurrent[1][6], m_Phasor.ACUCurrent[3][6],
						m_Phasor.ACUVoltage[1][6], m_Phasor.ACUVoltage[3][6], 
						m_Phasor.ACUReactance[1][6], m_Phasor.ACUReactance[3][6], 
						ACUDesigned[1][6], ACUDesigned[3][6],
						"Common Component ACU Design for Tower 6 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][6]=TRUE;
						ACUDesigned[3][6]=TRUE;
					}
				}
				else //design regular ACU alone for tower 6 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][6]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][6],
       					m_Phasor.ACU[1][6], m_Phasor.DriveImpedance[1][6], m_Phasor.ACUCap[1][6],
						m_Phasor.ACUInd[1][6],m_Phasor.ACUCurrent[1][6],
						m_Phasor.ACUVoltage[1][6],m_Phasor.ACUReactance[1][6],"ACU for Tower 6 Mode 1", ACUDesigned[1][6],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][6]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][6]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][6].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][6]/m_Phasor.DriveImpedance[2][6].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][6]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][6].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][6]/m_Phasor.DriveImpedance[3][6].getre()));
                }
			}
			else
			{
				ACUDesigned[1][6]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 27: //cases 27 and 28 design tower 7 mode 1
			if(i>=0)
				PShifterDesigned[1][7]=FALSE;
			if (m_Phasor.FieldRatio[1][7]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][7]=="Shunt" || m_Phasor.PDType[1][7]=="None")
				{
					if(m_Phasor.PShifter[1][7]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][7], 
							m_Phasor.PSCap[1][7], m_Phasor.PSInd[1][7], m_Phasor.PSCurrent[1][7], 
							m_Phasor.PSVoltage[1][7], "Zero Degree Phase Shifter for Tower 7 Mode 1", 
							PShifterDesigned[1][7],m_Phasor.uh[1]);
					}
				    else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][7],
       						m_Phasor.PShifter[1][7], 50.0, m_Phasor.PSCap[1][7],
							m_Phasor.PSInd[1][7],m_Phasor.PSCurrent[1][7],
							m_Phasor.PSVoltage[1][7],m_Phasor.PSReactance[1][7],"Phase Shifter for Tower 7 Mode 1", 
							PShifterDesigned[1][7],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][7]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][7], m_Phasor.TowerPower[1][7],
						m_Phasor.PDCap[1][7], m_Phasor.PDInd[1][7], m_Phasor.PDCurrent[1][7],
						m_Phasor.PDVoltage[1][7],m_Phasor.PDReactance[1][7],"Power Divider Pi Design for Tower 7 Mode 1", 
						PShifterDesigned[1][7]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][7]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][7],
       						m_Phasor.PDPhase[1][7], 50.0, m_Phasor.PDCap[1][7],
							m_Phasor.PDInd[1][7],m_Phasor.PDCurrent[1][7],
							m_Phasor.PDVoltage[1][7],m_Phasor.PDReactance[1][7],"Power Divider for Tower 7 Mode 1", 
							PShifterDesigned[1][7],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][7]=TRUE;
			break;
		
		case 28:
			if (m_Phasor.FieldRatio[1][7]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][7]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][7]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[7][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][7]=FALSE;
						ACUDesigned[2][7]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][7], m_Phasor.TowerPower[2][7],
						m_Phasor.ACU[1][7], m_Phasor.ACU[2][7],
						m_Phasor.DriveImpedance[1][7], m_Phasor.DriveImpedance[2][7],
						m_Phasor.ACUCap[1][7], m_Phasor.ACUCap[2][7],
						m_Phasor.ACUInd[1][7], m_Phasor.ACUInd[2][7],
						m_Phasor.ACUCurrent[1][7], m_Phasor.ACUCurrent[2][7],
						m_Phasor.ACUVoltage[1][7], m_Phasor.ACUVoltage[2][7], 
						m_Phasor.ACUReactance[1][7], m_Phasor.ACUReactance[2][7], 
						ACUDesigned[1][7], ACUDesigned[2][7],
						"Common Component ACU Design for Tower 7 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][7]=TRUE;
						ACUDesigned[2][7]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[7][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][7]=FALSE;
						ACUDesigned[3][7]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][7], m_Phasor.TowerPower[3][7],
						m_Phasor.ACU[1][7], m_Phasor.ACU[3][7],
						m_Phasor.DriveImpedance[1][7], m_Phasor.DriveImpedance[3][7],
						m_Phasor.ACUCap[1][7], m_Phasor.ACUCap[3][7],
						m_Phasor.ACUInd[1][7], m_Phasor.ACUInd[3][7],
						m_Phasor.ACUCurrent[1][7], m_Phasor.ACUCurrent[3][7],
						m_Phasor.ACUVoltage[1][7], m_Phasor.ACUVoltage[3][7], 
						m_Phasor.ACUReactance[1][7], m_Phasor.ACUReactance[3][7], 
						ACUDesigned[1][7], ACUDesigned[3][7],
						"Common Component ACU Design for Tower 7 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][7]=TRUE;
						ACUDesigned[3][7]=TRUE;
					}
				}
				else //design regular ACU alone for tower 7 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][7]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][7],
       					m_Phasor.ACU[1][7], m_Phasor.DriveImpedance[1][7], m_Phasor.ACUCap[1][7],
						m_Phasor.ACUInd[1][7],m_Phasor.ACUCurrent[1][7],
						m_Phasor.ACUVoltage[1][7],m_Phasor.ACUReactance[1][7],"ACU for Tower 7 Mode 1", ACUDesigned[1][7],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][7]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][7]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][7].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][7]/m_Phasor.DriveImpedance[2][7].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][7]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][7].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][7]/m_Phasor.DriveImpedance[3][7].getre()));
                }
			}
			else
			{
				ACUDesigned[1][7]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 29: //cases 29 and 30 design tower 8 mode 1
			if(i>=0)
				PShifterDesigned[1][8]=FALSE;
			if (m_Phasor.FieldRatio[1][8]!=0 && !m_Phasor.SingleTower[1])
			{
				if (m_Phasor.PDType[1][8]=="Shunt" || m_Phasor.PDType[1][8]=="None")
				{
					if(m_Phasor.PShifter[1][8]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[1][8], 
							m_Phasor.PSCap[1][8], m_Phasor.PSInd[1][8], m_Phasor.PSCurrent[1][8], 
							m_Phasor.PSVoltage[1][8], "Zero Degree Phase Shifter for Tower 8 Mode 1", 
							PShifterDesigned[1][8],m_Phasor.uh[1]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][8],
       						m_Phasor.PShifter[1][8], 50.0, m_Phasor.PSCap[1][8],
							m_Phasor.PSInd[1][8],m_Phasor.PSCurrent[1][8],
							m_Phasor.PSVoltage[1][8],m_Phasor.PSReactance[1][8],"Phase Shifter for Tower 8 Mode 1", 
							PShifterDesigned[1][8],m_Phasor.uh[1]);
					}
				}
				else if (m_Phasor.PDType[1][8]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[1], m_Phasor.BusImped[1],
						m_Phasor.PDPhase[1][8], m_Phasor.TowerPower[1][8],
						m_Phasor.PDCap[1][8], m_Phasor.PDInd[1][8], m_Phasor.PDCurrent[1][8],
						m_Phasor.PDVoltage[1][8],m_Phasor.PDReactance[1][8],"Power Divider Pi Design for Tower 8 Mode 1", 
						PShifterDesigned[1][8]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[1]*(pow(m_Phasor.BusImped[1].getre(),2)
						+pow(m_Phasor.BusImped[1].getim(),2))/m_Phasor.BusImped[1].getre()/
						fabs(m_Phasor.TowerPower[1][8]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][8],
       						m_Phasor.PDPhase[1][8], 50.0, m_Phasor.PDCap[1][8],
							m_Phasor.PDInd[1][8],m_Phasor.PDCurrent[1][8],
							m_Phasor.PDVoltage[1][8],m_Phasor.PDReactance[1][8],"Power Divider for Tower 8 Mode 1", 
							PShifterDesigned[1][8],m_Phasor.uh[1],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[1][8]=TRUE;
			break;
		
		case 30:
			if (m_Phasor.FieldRatio[1][8]!=0)
			{
                if(i==-1 && m_Phasor.FieldRatio[2][8]==0 && m_Phasor.Modes>1)//pop off tower coils
                    m_Phasor.Pop();
                if(i==-1 && m_Phasor.FieldRatio[3][8]==0 && m_Phasor.Modes>2)
                    m_Phasor.Pop();
				if(m_Phasor.CommonComponents[8][2]) //design COMMON acu tee with modes 1 and 2
				{
					if(i>=0)
					{
						ACUDesigned[1][8]=FALSE;
						ACUDesigned[2][8]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][8], m_Phasor.TowerPower[2][8],
						m_Phasor.ACU[1][8], m_Phasor.ACU[2][8],
						m_Phasor.DriveImpedance[1][8], m_Phasor.DriveImpedance[2][8],
						m_Phasor.ACUCap[1][8], m_Phasor.ACUCap[2][8],
						m_Phasor.ACUInd[1][8], m_Phasor.ACUInd[2][8],
						m_Phasor.ACUCurrent[1][8], m_Phasor.ACUCurrent[2][8],
						m_Phasor.ACUVoltage[1][8], m_Phasor.ACUVoltage[2][8], 
						m_Phasor.ACUReactance[1][8], m_Phasor.ACUReactance[2][8], 
						ACUDesigned[1][8], ACUDesigned[2][8],
						"Common Component ACU Design for Tower 8 Modes 1 and 2");
					if(i>0)
					{
						ACUDesigned[1][8]=TRUE;
						ACUDesigned[2][8]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[8][3])//design Common acu tee with modes 1 and 3
				{
					if(i>=0)
					{
						ACUDesigned[1][8]=FALSE;
						ACUDesigned[3][8]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[1][8], m_Phasor.TowerPower[3][8],
						m_Phasor.ACU[1][8], m_Phasor.ACU[3][8],
						m_Phasor.DriveImpedance[1][8], m_Phasor.DriveImpedance[3][8],
						m_Phasor.ACUCap[1][8], m_Phasor.ACUCap[3][8],
						m_Phasor.ACUInd[1][8], m_Phasor.ACUInd[3][8],
						m_Phasor.ACUCurrent[1][8], m_Phasor.ACUCurrent[3][8],
						m_Phasor.ACUVoltage[1][8], m_Phasor.ACUVoltage[3][8], 
						m_Phasor.ACUReactance[1][8], m_Phasor.ACUReactance[3][8], 
						ACUDesigned[1][8], ACUDesigned[3][8],
						"Common Component ACU Design for Tower 8 Modes 1 and 3");
					if(i>0)
					{
						ACUDesigned[1][8]=TRUE;
						ACUDesigned[3][8]=TRUE;
					}
				}
				else //design regular ACU alone for tower 8 mode 1
				{
					if(i>=0)
					{
						ACUDesigned[1][8]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[1][8],
       					m_Phasor.ACU[1][8], m_Phasor.DriveImpedance[1][8], m_Phasor.ACUCap[1][8],
						m_Phasor.ACUInd[1][8],m_Phasor.ACUCurrent[1][8],
						m_Phasor.ACUVoltage[1][8],m_Phasor.ACUReactance[1][8],"ACU for Tower 8 Mode 1", ACUDesigned[1][8],m_Phasor.uh[1]);
					if(i>0)
						ACUDesigned[1][8]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[2][8]==0 && m_Phasor.Modes>1)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][8].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][8]/m_Phasor.DriveImpedance[2][8].getre()));
                }
                if(i==1 && m_Phasor.FieldRatio[3][8]==0 && m_Phasor.Modes>2)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][8].getim()/omega,
					    sqrt(m_Phasor.TowerPower[3][8]/m_Phasor.DriveImpedance[3][8].getre()));
                }
			}
			else
			{
				ACUDesigned[1][8]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	
		case 31:
			if(!m_Phasor.SingleTower[2])
			{
				if(i>=0)
					CPTeeDesigned[2]=FALSE;
				if(m_Phasor.Modes>1)
				{
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.SystemPower[2],
						m_Phasor.CPTeePhase[2], m_Phasor.BusImped[2], m_Phasor.CPTeeCap[2],
						m_Phasor.CPTeeInd[2],m_Phasor.CPTeeCurrent[2],m_Phasor.CPTeeVoltage[2],
						m_Phasor.CPTeeReactance[2], "Common Point Tee Design for Mode 2", CPTeeDesigned[2],m_Phasor.uh[2]);
					if(i>0)
						CPTeeDesigned[2]=TRUE;
				}
			}
			position+=i; UpdateAllViews(NULL);
			break;
		case 32: //case 31 and 32 design Tower 1 Mode 2
			if(i>=0)
				PShifterDesigned[2][1]=FALSE;
			if (m_Phasor.FieldRatio[2][1]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][1]=="Shunt" || m_Phasor.PDType[2][1]=="None")
				{
					if(m_Phasor.PShifter[2][1]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][1], 
							m_Phasor.PSCap[2][1], m_Phasor.PSInd[2][1], m_Phasor.PSCurrent[2][1], 
							m_Phasor.PSVoltage[2][1], "Zero Degree Phase Shifter for Tower 1 Mode 2", PShifterDesigned[2][1],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][1],
       						m_Phasor.PShifter[2][1], 50.0, m_Phasor.PSCap[2][1],
							m_Phasor.PSInd[2][1],m_Phasor.PSCurrent[2][1],
							m_Phasor.PSVoltage[2][1],m_Phasor.PSReactance[2][1],"Phase Shifter for Tower 1 Mode 2", PShifterDesigned[2][1],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][1]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][1], m_Phasor.TowerPower[2][1],
						m_Phasor.PDCap[2][1], m_Phasor.PDInd[2][1], m_Phasor.PDCurrent[2][1],
						m_Phasor.PDVoltage[2][1],m_Phasor.PDReactance[2][1],"Power Divider Pi Design for Tower 1 Mode 2", PShifterDesigned[2][1]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][1]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][1],
       						m_Phasor.PDPhase[2][1], 50.0, m_Phasor.PDCap[2][1],
							m_Phasor.PDInd[2][1],m_Phasor.PDCurrent[2][1],
							m_Phasor.PDVoltage[2][1],m_Phasor.PDReactance[2][1],"Power Divider for Tower 1 Mode 2", PShifterDesigned[2][1],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][1]=TRUE;
			break;
		
		case 33:
			if (m_Phasor.FieldRatio[2][1]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][1]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][1]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
                if(m_Phasor.CommonComponents[1][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][1]=FALSE;
						ACUDesigned[3][1]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][1], m_Phasor.TowerPower[3][1],
						m_Phasor.ACU[2][1], m_Phasor.ACU[3][1],
						m_Phasor.DriveImpedance[2][1], m_Phasor.DriveImpedance[3][1],
						m_Phasor.ACUCap[2][1], m_Phasor.ACUCap[3][1],
						m_Phasor.ACUInd[2][1], m_Phasor.ACUInd[3][1],
						m_Phasor.ACUCurrent[2][1], m_Phasor.ACUCurrent[3][1],
						m_Phasor.ACUVoltage[2][1],m_Phasor.ACUVoltage[3][1], 
						m_Phasor.ACUReactance[2][1],m_Phasor.ACUReactance[3][1], 
						ACUDesigned[2][1], ACUDesigned[3][1],"Common Component ACU Design for Tower 1 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][1]=TRUE;
						ACUDesigned[3][1]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[1][1] || m_Phasor.CommonComponents[1][3])//design regular ACU alone for tower 1 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][1]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][1],
       					m_Phasor.ACU[2][1], m_Phasor.DriveImpedance[2][1], m_Phasor.ACUCap[2][1],
						m_Phasor.ACUInd[2][1],m_Phasor.ACUCurrent[2][1],
						m_Phasor.ACUVoltage[2][1],m_Phasor.ACUReactance[2][1],"ACU for Tower 1 Mode 2", ACUDesigned[2][1],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][1]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][1]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][1].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][1]/m_Phasor.DriveImpedance[1][1].getre()));
                    if(m_Phasor.FieldRatio[3][1]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][1].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][1]/m_Phasor.DriveImpedance[3][1].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][1]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	
		
		case 34: //cases 33 and 34 design tower 2 mode 2
			if(i>=0)
				PShifterDesigned[2][2]=FALSE;
			if (m_Phasor.FieldRatio[2][2]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][2]=="Shunt" || m_Phasor.PDType[2][2]=="None")
				{
					if(m_Phasor.PShifter[2][2]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][2], 
							m_Phasor.PSCap[2][2], m_Phasor.PSInd[2][2], m_Phasor.PSCurrent[2][2], 
							m_Phasor.PSVoltage[2][2], "Zero Degree Phase Shifter for Tower 2 Mode 2", 
							PShifterDesigned[2][2],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][2],
       						m_Phasor.PShifter[2][2], 50.0, m_Phasor.PSCap[2][2],
							m_Phasor.PSInd[2][2],m_Phasor.PSCurrent[2][2],
							m_Phasor.PSVoltage[2][2],m_Phasor.PSReactance[2][2],"Phase Shifter for Tower 2 Mode 2", 
							PShifterDesigned[2][2],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][2]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][2], m_Phasor.TowerPower[2][2],
						m_Phasor.PDCap[2][2], m_Phasor.PDInd[2][2], m_Phasor.PDCurrent[2][2],
						m_Phasor.PDVoltage[2][2],m_Phasor.PDReactance[2][2],"Power Divider Pi Design for Tower 2 Mode 2", 
						PShifterDesigned[2][2]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][2]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][2],
       						m_Phasor.PDPhase[2][2], 50.0, m_Phasor.PDCap[2][2],
							m_Phasor.PDInd[2][2],m_Phasor.PDCurrent[2][2],
							m_Phasor.PDVoltage[2][2],m_Phasor.PDReactance[2][2],"Power Divider for Tower 2 Mode 2", 
							PShifterDesigned[2][2],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][2]=TRUE;
			break;
		
		case 35:
			if (m_Phasor.FieldRatio[2][2]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][2]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][2]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[2][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][2]=FALSE;
						ACUDesigned[3][2]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][2], m_Phasor.TowerPower[3][2],
						m_Phasor.ACU[2][2], m_Phasor.ACU[3][2],
						m_Phasor.DriveImpedance[2][2], m_Phasor.DriveImpedance[3][2],
						m_Phasor.ACUCap[2][2], m_Phasor.ACUCap[3][2],
						m_Phasor.ACUInd[2][2], m_Phasor.ACUInd[3][2],
						m_Phasor.ACUCurrent[2][2], m_Phasor.ACUCurrent[3][2],
						m_Phasor.ACUVoltage[2][2], m_Phasor.ACUVoltage[3][2], 
						m_Phasor.ACUReactance[2][2], m_Phasor.ACUReactance[3][2], 
						ACUDesigned[2][2], ACUDesigned[3][2],
						"Common Component ACU Design for Tower 2 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][2]=TRUE;
						ACUDesigned[3][2]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[2][1] || m_Phasor.CommonComponents[2][3]) //design regular ACU alone for tower 2 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][2]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][2],
       					m_Phasor.ACU[2][2], m_Phasor.DriveImpedance[2][2], m_Phasor.ACUCap[2][2],
						m_Phasor.ACUInd[2][2],m_Phasor.ACUCurrent[2][2],
						m_Phasor.ACUVoltage[2][2],m_Phasor.ACUReactance[2][2],"ACU for Tower 2 Mode 2", ACUDesigned[2][2],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][2]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][2]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][2].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][2]/m_Phasor.DriveImpedance[1][2].getre()));
                    if(m_Phasor.FieldRatio[3][2]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][2].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][2]/m_Phasor.DriveImpedance[3][2].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][2]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 36: //cases 35 and 36 design tower 3 mode 2
			if(i>=0)
				PShifterDesigned[2][3]=FALSE;
			if (m_Phasor.FieldRatio[2][3]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][3]=="Shunt" || m_Phasor.PDType[2][3]=="None")
				{
					if(m_Phasor.PShifter[2][3]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][3], 
							m_Phasor.PSCap[2][3], m_Phasor.PSInd[2][3], m_Phasor.PSCurrent[2][3], 
							m_Phasor.PSVoltage[2][3], "Zero Degree Phase Shifter for Tower 3 Mode 2", 
							PShifterDesigned[2][3],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][3],
       						m_Phasor.PShifter[2][3], 50.0, m_Phasor.PSCap[2][3],
							m_Phasor.PSInd[2][3],m_Phasor.PSCurrent[2][3],
							m_Phasor.PSVoltage[2][3],m_Phasor.PSReactance[2][3],"Phase Shifter for Tower 3 Mode 2", 
							PShifterDesigned[2][3],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][3]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][3], m_Phasor.TowerPower[2][3],
						m_Phasor.PDCap[2][3], m_Phasor.PDInd[2][3], m_Phasor.PDCurrent[2][3],
						m_Phasor.PDVoltage[2][3],m_Phasor.PDReactance[2][3],"Power Divider Pi Design for Tower 3 Mode 2", 
						PShifterDesigned[2][3]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][3]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][3],
       						m_Phasor.PDPhase[2][3], 50.0, m_Phasor.PDCap[2][3],
							m_Phasor.PDInd[2][3],m_Phasor.PDCurrent[2][3],
							m_Phasor.PDVoltage[2][3],m_Phasor.PDReactance[2][3],"Power Divider for Tower 3 Mode 2", 
							PShifterDesigned[2][3],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][3]=TRUE;
			break;
		
		case 37:
			if (m_Phasor.FieldRatio[2][3]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][3]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][3]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[3][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][3]=FALSE;
						ACUDesigned[3][3]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][3], m_Phasor.TowerPower[3][3],
						m_Phasor.ACU[2][3], m_Phasor.ACU[3][3],
						m_Phasor.DriveImpedance[2][3], m_Phasor.DriveImpedance[3][3],
						m_Phasor.ACUCap[2][3], m_Phasor.ACUCap[3][3],
						m_Phasor.ACUInd[2][3], m_Phasor.ACUInd[3][3],
						m_Phasor.ACUCurrent[2][3], m_Phasor.ACUCurrent[3][3],
						m_Phasor.ACUVoltage[2][3], m_Phasor.ACUVoltage[3][3], 
						m_Phasor.ACUReactance[2][3], m_Phasor.ACUReactance[3][3], 
						ACUDesigned[2][3], ACUDesigned[3][3],
						"Common Component ACU Design for Tower 3 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][3]=TRUE;
						ACUDesigned[3][3]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[3][1] || m_Phasor.CommonComponents[3][3])//design regular ACU alone for tower 3 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][3]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][3],
       					m_Phasor.ACU[2][3], m_Phasor.DriveImpedance[2][3], m_Phasor.ACUCap[2][3],
						m_Phasor.ACUInd[2][3],m_Phasor.ACUCurrent[2][3],
						m_Phasor.ACUVoltage[2][3],m_Phasor.ACUReactance[2][3],"ACU for Tower 3 Mode 2", ACUDesigned[2][3],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][3]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][3]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][3].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][3]/m_Phasor.DriveImpedance[1][3].getre()));
                    if(m_Phasor.FieldRatio[3][3]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][3].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][3]/m_Phasor.DriveImpedance[3][3].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][3]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 38: //cases 37 and 38 design tower 4 mode 2
			if(i>=0)
				PShifterDesigned[2][4]=FALSE;
			if (m_Phasor.FieldRatio[2][4]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][4]=="Shunt" || m_Phasor.PDType[2][4]=="None")
				{
					if(m_Phasor.PShifter[2][4]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][4], 
							m_Phasor.PSCap[2][4], m_Phasor.PSInd[2][4], m_Phasor.PSCurrent[2][4], 
							m_Phasor.PSVoltage[2][4], "Zero Degree Phase Shifter for Tower 4 Mode 2", 
							PShifterDesigned[2][4],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][4],
       						m_Phasor.PShifter[2][4], 50.0, m_Phasor.PSCap[2][4],
							m_Phasor.PSInd[2][4],m_Phasor.PSCurrent[2][4],
							m_Phasor.PSVoltage[2][4],m_Phasor.PSReactance[2][4],"Phase Shifter for Tower 4 Mode 2", 
							PShifterDesigned[2][4],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][4]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][4], m_Phasor.TowerPower[2][4],
						m_Phasor.PDCap[2][4], m_Phasor.PDInd[2][4], m_Phasor.PDCurrent[2][4],
						m_Phasor.PDVoltage[2][4],m_Phasor.PDReactance[2][4],"Power Divider Pi Design for Tower 4 Mode 2", 
						PShifterDesigned[2][4]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][4]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][4],
       						m_Phasor.PDPhase[2][4], 50.0, m_Phasor.PDCap[2][4],
							m_Phasor.PDInd[2][4],m_Phasor.PDCurrent[2][4],
							m_Phasor.PDVoltage[2][4],m_Phasor.PDReactance[2][4],"Power Divider for Tower 4 Mode 2", 
							PShifterDesigned[2][4],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][4]=TRUE;
			break;
		
		case 39:
			if (m_Phasor.FieldRatio[2][4]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][4]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][4]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[4][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][4]=FALSE;
						ACUDesigned[3][4]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][4], m_Phasor.TowerPower[3][4],
						m_Phasor.ACU[2][4], m_Phasor.ACU[3][4],
						m_Phasor.DriveImpedance[2][4], m_Phasor.DriveImpedance[3][4],
						m_Phasor.ACUCap[2][4], m_Phasor.ACUCap[3][4],
						m_Phasor.ACUInd[2][4], m_Phasor.ACUInd[3][4],
						m_Phasor.ACUCurrent[2][4], m_Phasor.ACUCurrent[3][4],
						m_Phasor.ACUVoltage[2][4], m_Phasor.ACUVoltage[3][4], 
						m_Phasor.ACUReactance[2][4], m_Phasor.ACUReactance[3][4], 
						ACUDesigned[2][4], ACUDesigned[3][4],
						"Common Component ACU Design for Tower 4 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][4]=TRUE;
						ACUDesigned[3][4]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[4][1] || m_Phasor.CommonComponents[4][3])//design regular ACU alone for tower 4 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][4]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][4],
       					m_Phasor.ACU[2][4], m_Phasor.DriveImpedance[2][4], m_Phasor.ACUCap[2][4],
						m_Phasor.ACUInd[2][4],m_Phasor.ACUCurrent[2][4],
						m_Phasor.ACUVoltage[2][4],m_Phasor.ACUReactance[2][4],"ACU for Tower 4 Mode 2", ACUDesigned[2][4],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][4]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][4]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][4].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][4]/m_Phasor.DriveImpedance[1][4].getre()));
                    if(m_Phasor.FieldRatio[3][4]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][4].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][4]/m_Phasor.DriveImpedance[3][4].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][4]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 40: //cases 39 and 40 design tower 5 mode 2
			if(i>=0)
				PShifterDesigned[2][5]=FALSE;
			if (m_Phasor.FieldRatio[2][5]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][5]=="Shunt" || m_Phasor.PDType[2][5]=="None")
				{
					if(m_Phasor.PShifter[2][5]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][5], 
							m_Phasor.PSCap[2][5], m_Phasor.PSInd[2][5], m_Phasor.PSCurrent[2][5], 
							m_Phasor.PSVoltage[2][5], "Zero Degree Phase Shifter for Tower 5 Mode 2", 
							PShifterDesigned[2][5],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][5],
       						m_Phasor.PShifter[2][5], 50.0, m_Phasor.PSCap[2][5],
							m_Phasor.PSInd[2][5],m_Phasor.PSCurrent[2][5],
							m_Phasor.PSVoltage[2][5],m_Phasor.PSReactance[2][5],"Phase Shifter for Tower 5 Mode 2", 
							PShifterDesigned[2][5],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][5]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][5], m_Phasor.TowerPower[2][5],
						m_Phasor.PDCap[2][5], m_Phasor.PDInd[2][5], m_Phasor.PDCurrent[2][5],
						m_Phasor.PDVoltage[2][5],m_Phasor.PDReactance[2][5],"Power Divider Pi Design for Tower 5 Mode 2", 
						PShifterDesigned[2][5]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][5]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][5],
       						m_Phasor.PDPhase[2][5], 50.0, m_Phasor.PDCap[2][5],
							m_Phasor.PDInd[2][5],m_Phasor.PDCurrent[2][5],
							m_Phasor.PDVoltage[2][5],m_Phasor.PDReactance[2][5],"Power Divider for Tower 5 Mode 2", 
							PShifterDesigned[2][5],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][5]=TRUE;
			break;
		
		case 41:
			if (m_Phasor.FieldRatio[2][5]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][5]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][5]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[5][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][5]=FALSE;
						ACUDesigned[3][5]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][5], m_Phasor.TowerPower[3][5],
						m_Phasor.ACU[2][5], m_Phasor.ACU[3][5],
						m_Phasor.DriveImpedance[2][5], m_Phasor.DriveImpedance[3][5],
						m_Phasor.ACUCap[2][5], m_Phasor.ACUCap[3][5],
						m_Phasor.ACUInd[2][5], m_Phasor.ACUInd[3][5],
						m_Phasor.ACUCurrent[2][5], m_Phasor.ACUCurrent[3][5],
						m_Phasor.ACUVoltage[2][5], m_Phasor.ACUVoltage[3][5], 
						m_Phasor.ACUReactance[2][5], m_Phasor.ACUReactance[3][5], 
						ACUDesigned[2][5], ACUDesigned[3][5],
						"Common Component ACU Design for Tower 5 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][5]=TRUE;
						ACUDesigned[3][5]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[5][1] || m_Phasor.CommonComponents[5][3])//design regular ACU alone for tower 5 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][5]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][5],
       					m_Phasor.ACU[2][5], m_Phasor.DriveImpedance[2][5], m_Phasor.ACUCap[2][5],
						m_Phasor.ACUInd[2][5],m_Phasor.ACUCurrent[2][5],
						m_Phasor.ACUVoltage[2][5],m_Phasor.ACUReactance[2][5],"ACU for Tower 5 Mode 2", ACUDesigned[2][5],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][5]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][5]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][5].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][5]/m_Phasor.DriveImpedance[1][5].getre()));
                    if(m_Phasor.FieldRatio[3][5]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][5].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][5]/m_Phasor.DriveImpedance[3][5].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][5]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 42: //cases 41 and 42 design tower 6 mode 2
			if(i>=0)
				PShifterDesigned[2][6]=FALSE;
			if (m_Phasor.FieldRatio[2][6]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][6]=="Shunt" || m_Phasor.PDType[2][6]=="None")
				{
					if(m_Phasor.PShifter[2][6]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][6], 
							m_Phasor.PSCap[2][6], m_Phasor.PSInd[2][6], m_Phasor.PSCurrent[2][6], 
							m_Phasor.PSVoltage[2][6], "Zero Degree Phase Shifter for Tower 6 Mode 2", 
							PShifterDesigned[2][6],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][6],
       						m_Phasor.PShifter[2][6], 50.0, m_Phasor.PSCap[2][6],
							m_Phasor.PSInd[2][6],m_Phasor.PSCurrent[2][6],
							m_Phasor.PSVoltage[2][6],m_Phasor.PSReactance[2][6],"Phase Shifter for Tower 6 Mode 2", 
							PShifterDesigned[2][6],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][6]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][6], m_Phasor.TowerPower[2][6],
						m_Phasor.PDCap[2][6], m_Phasor.PDInd[2][6], m_Phasor.PDCurrent[2][6],
						m_Phasor.PDVoltage[2][6],m_Phasor.PDReactance[2][6],"Power Divider Pi Design for Tower 6 Mode 2", 
						PShifterDesigned[2][6]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][6]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][6],
       						m_Phasor.PDPhase[2][6], 50.0, m_Phasor.PDCap[2][6],
							m_Phasor.PDInd[2][6],m_Phasor.PDCurrent[2][6],
							m_Phasor.PDVoltage[2][6],m_Phasor.PDReactance[2][6],"Power Divider for Tower 6 Mode 2", 
							PShifterDesigned[2][6],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][6]=TRUE;
			break;
		
		case 43:
			if (m_Phasor.FieldRatio[2][6]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][6]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][6]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[6][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][6]=FALSE;
						ACUDesigned[3][6]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][6], m_Phasor.TowerPower[3][6],
						m_Phasor.ACU[2][6], m_Phasor.ACU[3][6],
						m_Phasor.DriveImpedance[2][6], m_Phasor.DriveImpedance[3][6],
						m_Phasor.ACUCap[2][6], m_Phasor.ACUCap[3][6],
						m_Phasor.ACUInd[2][6], m_Phasor.ACUInd[3][6],
						m_Phasor.ACUCurrent[2][6], m_Phasor.ACUCurrent[3][6],
						m_Phasor.ACUVoltage[2][6], m_Phasor.ACUVoltage[3][6], 
						m_Phasor.ACUReactance[2][6], m_Phasor.ACUReactance[3][6], 
						ACUDesigned[2][6], ACUDesigned[3][6],
						"Common Component ACU Design for Tower 6 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][6]=TRUE;
						ACUDesigned[3][6]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[6][1] || m_Phasor.CommonComponents[7][3])//design regular ACU alone for tower 6 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][6]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][6],
       					m_Phasor.ACU[2][6], m_Phasor.DriveImpedance[2][6], m_Phasor.ACUCap[2][6],
						m_Phasor.ACUInd[2][6],m_Phasor.ACUCurrent[2][6],
						m_Phasor.ACUVoltage[2][6],m_Phasor.ACUReactance[2][6],"ACU for Tower 6 Mode 2", ACUDesigned[2][6],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][6]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][6]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][6].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][6]/m_Phasor.DriveImpedance[1][6].getre()));
                    if(m_Phasor.FieldRatio[3][6]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][6].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][6]/m_Phasor.DriveImpedance[3][6].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][6]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 44: //cases 43 and 44 design tower 7 mode 2
			if(i>=0)
				PShifterDesigned[2][7]=FALSE;
			if (m_Phasor.FieldRatio[2][7]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][7]=="Shunt" || m_Phasor.PDType[2][7]=="None")
				{
					if(m_Phasor.PShifter[2][7]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][7], 
							m_Phasor.PSCap[2][7], m_Phasor.PSInd[2][7], m_Phasor.PSCurrent[2][7], 
							m_Phasor.PSVoltage[2][7], "Zero Degree Phase Shifter for Tower 7 Mode 2", 
							PShifterDesigned[2][7],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][7],
       						m_Phasor.PShifter[2][7], 50.0, m_Phasor.PSCap[2][7],
							m_Phasor.PSInd[2][7],m_Phasor.PSCurrent[2][7],
							m_Phasor.PSVoltage[2][7],m_Phasor.PSReactance[2][7],"Phase Shifter for Tower 7 Mode 2", 
							PShifterDesigned[2][7],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][7]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][7], m_Phasor.TowerPower[2][7],
						m_Phasor.PDCap[2][7], m_Phasor.PDInd[2][7], m_Phasor.PDCurrent[2][7],
						m_Phasor.PDVoltage[2][7],m_Phasor.PDReactance[2][7],"Power Divider Pi Design for Tower 7 Mode 2", 
						PShifterDesigned[2][7]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][7]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][7],
       						m_Phasor.PDPhase[2][7], 50.0, m_Phasor.PDCap[2][7],
							m_Phasor.PDInd[2][7],m_Phasor.PDCurrent[2][7],
							m_Phasor.PDVoltage[2][7],m_Phasor.PDReactance[2][7],"Power Divider for Tower 7 Mode 2", 
							PShifterDesigned[2][7],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][7]=TRUE;
			break;
		
		case 45:
			if (m_Phasor.FieldRatio[2][7]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][7]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][7]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[7][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][7]=FALSE;
						ACUDesigned[3][7]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][7], m_Phasor.TowerPower[3][7],
						m_Phasor.ACU[2][7], m_Phasor.ACU[3][7],
						m_Phasor.DriveImpedance[2][7], m_Phasor.DriveImpedance[3][7],
						m_Phasor.ACUCap[2][7], m_Phasor.ACUCap[3][7],
						m_Phasor.ACUInd[2][7], m_Phasor.ACUInd[3][7],
						m_Phasor.ACUCurrent[2][7], m_Phasor.ACUCurrent[3][7],
						m_Phasor.ACUVoltage[2][7], m_Phasor.ACUVoltage[3][7], 
						m_Phasor.ACUReactance[2][7], m_Phasor.ACUReactance[3][7], 
						ACUDesigned[2][7], ACUDesigned[3][7],
						"Common Component ACU Design for Tower 7 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][7]=TRUE;
						ACUDesigned[3][7]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[7][1] || m_Phasor.CommonComponents[7][3])//design regular ACU alone for tower 7 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][7]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][7],
       					m_Phasor.ACU[2][7], m_Phasor.DriveImpedance[2][7], m_Phasor.ACUCap[2][7],
						m_Phasor.ACUInd[2][7],m_Phasor.ACUCurrent[2][7],
						m_Phasor.ACUVoltage[2][7],m_Phasor.ACUReactance[2][7],"ACU for Tower 7 Mode 2", ACUDesigned[2][7],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][7]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][7]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][7].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][7]/m_Phasor.DriveImpedance[1][7].getre()));
                    if(m_Phasor.FieldRatio[3][7]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][7].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][7]/m_Phasor.DriveImpedance[3][7].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][7]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 46: //cases 45 and 46 design tower 8 mode 2
			if(i>=0)
				PShifterDesigned[2][8]=FALSE;
			if (m_Phasor.FieldRatio[2][8]!=0 && !m_Phasor.SingleTower[2] && m_Phasor.Modes>=2)
			{
				if (m_Phasor.PDType[2][8]=="Shunt" || m_Phasor.PDType[2][8]=="None")
				{
					if(m_Phasor.PShifter[2][8]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[2][8], 
							m_Phasor.PSCap[2][8], m_Phasor.PSInd[2][8], m_Phasor.PSCurrent[2][8], 
							m_Phasor.PSVoltage[2][8], "Zero Degree Phase Shifter for Tower 8 Mode 2", 
							PShifterDesigned[2][8],m_Phasor.uh[2]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][8],
       						m_Phasor.PShifter[2][8], 50.0, m_Phasor.PSCap[2][8],
							m_Phasor.PSInd[2][8],m_Phasor.PSCurrent[2][8],
							m_Phasor.PSVoltage[2][8],m_Phasor.PSReactance[2][8],"Phase Shifter for Tower 8 Mode 2", 
							PShifterDesigned[2][8],m_Phasor.uh[2]);
					}
				}
				else if (m_Phasor.PDType[2][8]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[2], m_Phasor.BusImped[2],
						m_Phasor.PDPhase[2][8], m_Phasor.TowerPower[2][8],
						m_Phasor.PDCap[2][8], m_Phasor.PDInd[2][8], m_Phasor.PDCurrent[2][8],
						m_Phasor.PDVoltage[2][8],m_Phasor.PDReactance[2][8],"Power Divider Pi Design for Tower 8 Mode 2", 
						PShifterDesigned[2][8]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[2]*(pow(m_Phasor.BusImped[2].getre(),2)
						+pow(m_Phasor.BusImped[2].getim(),2))/m_Phasor.BusImped[2].getre()/
						fabs(m_Phasor.TowerPower[2][8]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][8],
       						m_Phasor.PDPhase[2][8], 50.0, m_Phasor.PDCap[2][8],
							m_Phasor.PDInd[2][8],m_Phasor.PDCurrent[2][8],
							m_Phasor.PDVoltage[2][8],m_Phasor.PDReactance[2][8],"Power Divider for Tower 8 Mode 2", 
							PShifterDesigned[2][8],m_Phasor.uh[2],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[2][8]=TRUE;
			break;
		
		case 47:
			if (m_Phasor.FieldRatio[2][8]!=0 && m_Phasor.Modes>=2)
			{
                if(i==-1 && m_Phasor.FieldRatio[1][8]==0)
                {
                    m_Phasor.Pop();
                    if(m_Phasor.FieldRatio[3][8]==0 && m_Phasor.Modes>2)
                        m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[8][4])//design Common acu tee with modes 2 and 3
				{
					if(i>=0)
					{
						ACUDesigned[2][8]=FALSE;
						ACUDesigned[3][8]=FALSE;
					}
					i=DoDlg10(dlg10, m_Phasor.TowerPower[2][8], m_Phasor.TowerPower[3][8],
						m_Phasor.ACU[2][8], m_Phasor.ACU[3][8],
						m_Phasor.DriveImpedance[2][8], m_Phasor.DriveImpedance[3][8],
						m_Phasor.ACUCap[2][8], m_Phasor.ACUCap[3][8],
						m_Phasor.ACUInd[2][8], m_Phasor.ACUInd[3][8],
						m_Phasor.ACUCurrent[2][8], m_Phasor.ACUCurrent[3][8],
						m_Phasor.ACUVoltage[2][8], m_Phasor.ACUVoltage[3][8], 
						m_Phasor.ACUReactance[2][8], m_Phasor.ACUReactance[3][8], 
						ACUDesigned[2][8], ACUDesigned[3][8],
						"Common Component ACU Design for Tower 8 Modes 2 and 3");
					if(i>0)
					{
						ACUDesigned[2][8]=TRUE;
						ACUDesigned[3][8]=TRUE;
					}
				}
				else if(m_Phasor.CommonComponents[8][1] || m_Phasor.CommonComponents[8][3])//design regular ACU alone for tower 8 mode 2
				{
					if(i>=0)
					{
						ACUDesigned[2][8]=FALSE;
					}
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[2][8],
       					m_Phasor.ACU[2][8], m_Phasor.DriveImpedance[2][8], m_Phasor.ACUCap[2][8],
						m_Phasor.ACUInd[2][8],m_Phasor.ACUCurrent[2][8],
						m_Phasor.ACUVoltage[2][8],m_Phasor.ACUReactance[2][8],"ACU for Tower 8 Mode 2", ACUDesigned[2][8],m_Phasor.uh[2]);
					if(i>0)
						ACUDesigned[2][8]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][8]==0)
                {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][8].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][8]/m_Phasor.DriveImpedance[1][8].getre()));
                    if(m_Phasor.FieldRatio[3][8]==0 && m_Phasor.Modes>2)
                    {
				        RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[3][8].getim()/omega,
					        sqrt(m_Phasor.TowerPower[3][8]/m_Phasor.DriveImpedance[3][8].getre()));
                    }                    
                }
			}
			else
			{
				ACUDesigned[2][8]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 48:
			if(!m_Phasor.SingleTower[3])
			{
				if(i>=0)
					CPTeeDesigned[3]=FALSE;
				if(m_Phasor.Modes>2)
				{
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.SystemPower[3],
						m_Phasor.CPTeePhase[3], m_Phasor.BusImped[3], m_Phasor.CPTeeCap[3],
						m_Phasor.CPTeeInd[3],m_Phasor.CPTeeCurrent[3],m_Phasor.CPTeeVoltage[3],
						m_Phasor.CPTeeReactance[3], "Common Point Tee Design for Mode 3", CPTeeDesigned[3],m_Phasor.uh[3]);
					if(i>0)
						CPTeeDesigned[3]=TRUE;
				}
			}
			position+=i; UpdateAllViews(NULL);
			break;
		case 49: //case 47 and 48 design Tower 1 Mode 3
			if(i>=0)
				PShifterDesigned[3][1]=FALSE;
			if (m_Phasor.FieldRatio[3][1]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][1]=="Shunt" || m_Phasor.PDType[3][1]=="None")
				{
					if(m_Phasor.PShifter[3][1]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][1], 
							m_Phasor.PSCap[3][1], m_Phasor.PSInd[3][1], m_Phasor.PSCurrent[3][1], 
							m_Phasor.PSVoltage[3][1], "Zero Degree Phase Shifter for Tower 1 Mode 3", PShifterDesigned[3][1],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][1],
       						m_Phasor.PShifter[3][1], 50.0, m_Phasor.PSCap[3][1],
							m_Phasor.PSInd[3][1],m_Phasor.PSCurrent[3][1],
							m_Phasor.PSVoltage[3][1],m_Phasor.PSReactance[3][1],"Phase Shifter for Tower 1 Mode 3", PShifterDesigned[3][1],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][1]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][1], m_Phasor.TowerPower[3][1],
						m_Phasor.PDCap[3][1], m_Phasor.PDInd[3][1], m_Phasor.PDCurrent[3][1],
						m_Phasor.PDVoltage[3][1],m_Phasor.PDReactance[3][1],"Power Divider Pi Design for Tower 1 Mode 3", PShifterDesigned[3][1]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][1]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][1],
       						m_Phasor.PDPhase[3][1], 50.0, m_Phasor.PDCap[3][1],
							m_Phasor.PDInd[3][1],m_Phasor.PDCurrent[3][1],
							m_Phasor.PDVoltage[3][1],m_Phasor.PDReactance[3][1],"Power Divider for Tower 1 Mode 3", PShifterDesigned[3][1],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][1]=TRUE;
			break;
		
		case 50:
			if (m_Phasor.FieldRatio[3][1]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][1]==0 && m_Phasor.FieldRatio[2][1]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
                if(m_Phasor.CommonComponents[1][1] || m_Phasor.CommonComponents[1][2])//design regular ACU alone for tower 1 mode 3
				{
					if(i>=0)
						ACUDesigned[3][1]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][1],
       					m_Phasor.ACU[3][1], m_Phasor.DriveImpedance[3][1], m_Phasor.ACUCap[3][1],
						m_Phasor.ACUInd[3][1],m_Phasor.ACUCurrent[3][1],
						m_Phasor.ACUVoltage[3][1],m_Phasor.ACUReactance[3][1],"ACU for Tower 1 Mode 3", ACUDesigned[3][1],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][1]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][1]==0 && m_Phasor.FieldRatio[2][1]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][1].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][1]/m_Phasor.DriveImpedance[1][1].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][1].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][1]/m_Phasor.DriveImpedance[2][1].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][1]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	
		
		case 51: //cases 49 and 50 design tower 2 mode 3
			if(i>=0)
				PShifterDesigned[3][2]=FALSE;
			if (m_Phasor.FieldRatio[3][2]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][2]=="Shunt" || m_Phasor.PDType[3][2]=="None")
				{
					if(m_Phasor.PShifter[3][2]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][2], 
							m_Phasor.PSCap[3][2], m_Phasor.PSInd[3][2], m_Phasor.PSCurrent[3][2], 
							m_Phasor.PSVoltage[3][2], "Zero Degree Phase Shifter for Tower 2 Mode 3", 
							PShifterDesigned[3][2],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][2],
       						m_Phasor.PShifter[3][2], 50.0, m_Phasor.PSCap[3][2],
							m_Phasor.PSInd[3][2],m_Phasor.PSCurrent[3][2],
							m_Phasor.PSVoltage[3][2],m_Phasor.PSReactance[3][2],"Phase Shifter for Tower 2 Mode 3", 
							PShifterDesigned[3][2],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][2]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][2], m_Phasor.TowerPower[3][2],
						m_Phasor.PDCap[3][2], m_Phasor.PDInd[3][2], m_Phasor.PDCurrent[3][2],
						m_Phasor.PDVoltage[3][2],m_Phasor.PDReactance[3][2],"Power Divider Pi Design for Tower 2 Mode 3", 
						PShifterDesigned[3][2]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][2]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][2],
       						m_Phasor.PDPhase[3][2], 50.0, m_Phasor.PDCap[3][2],
							m_Phasor.PDInd[3][2],m_Phasor.PDCurrent[3][2],
							m_Phasor.PDVoltage[3][2],m_Phasor.PDReactance[3][2],"Power Divider for Tower 2 Mode 3", 
							PShifterDesigned[3][2],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][2]=TRUE;
			break;
		
		case 52:
			if (m_Phasor.FieldRatio[3][2]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][2]==0 && m_Phasor.FieldRatio[2][2]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[2][1] || m_Phasor.CommonComponents[2][2]) //design regular ACU alone for tower 2 mode 3
				{
					if(i>=0)
						ACUDesigned[3][2]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][2],
       					m_Phasor.ACU[3][2], m_Phasor.DriveImpedance[3][2], m_Phasor.ACUCap[3][2],
						m_Phasor.ACUInd[3][2],m_Phasor.ACUCurrent[3][2],
						m_Phasor.ACUVoltage[3][2],m_Phasor.ACUReactance[3][2],"ACU for Tower 2 Mode 3", ACUDesigned[3][2],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][2]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][2]==0 && m_Phasor.FieldRatio[2][2]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][2].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][2]/m_Phasor.DriveImpedance[1][2].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][2].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][2]/m_Phasor.DriveImpedance[2][2].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][2]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 53: //cases 51 and 52 design tower 3 mode 3
			if(i>=0)
				PShifterDesigned[3][3]=FALSE;
			if (m_Phasor.FieldRatio[3][3]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][3]=="Shunt" || m_Phasor.PDType[3][3]=="None")
				{
					if(m_Phasor.PShifter[3][3]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][3], 
							m_Phasor.PSCap[3][3], m_Phasor.PSInd[3][3], m_Phasor.PSCurrent[3][3], 
							m_Phasor.PSVoltage[3][3], "Zero Degree Phase Shifter for Tower 3 Mode 3", 
							PShifterDesigned[3][3],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][3],
       						m_Phasor.PShifter[3][3], 50.0, m_Phasor.PSCap[3][3],
							m_Phasor.PSInd[3][3],m_Phasor.PSCurrent[3][3],
							m_Phasor.PSVoltage[3][3],m_Phasor.PSReactance[3][3],"Phase Shifter for Tower 3 Mode 3", 
							PShifterDesigned[3][3],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][3]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][3], m_Phasor.TowerPower[3][3],
						m_Phasor.PDCap[3][3], m_Phasor.PDInd[3][3], m_Phasor.PDCurrent[3][3],
						m_Phasor.PDVoltage[3][3],m_Phasor.PDReactance[3][3],"Power Divider Pi Design for Tower 3 Mode 3", 
						PShifterDesigned[3][3]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][3]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][3],
       						m_Phasor.PDPhase[3][3], 50.0, m_Phasor.PDCap[3][3],
							m_Phasor.PDInd[3][3],m_Phasor.PDCurrent[3][3],
							m_Phasor.PDVoltage[3][3],m_Phasor.PDReactance[3][3],"Power Divider for Tower 3 Mode 3", 
							PShifterDesigned[3][3],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][3]=TRUE;
			break;
		
		case 54:
			if (m_Phasor.FieldRatio[3][3]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][3]==0 && m_Phasor.FieldRatio[2][3]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[3][1] || m_Phasor.CommonComponents[3][2])//design regular ACU alone for tower 3 mode 3
				{
					if(i>=0)
						ACUDesigned[3][3]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][3],
       					m_Phasor.ACU[3][3], m_Phasor.DriveImpedance[3][3], m_Phasor.ACUCap[3][3],
						m_Phasor.ACUInd[3][3],m_Phasor.ACUCurrent[3][3],
						m_Phasor.ACUVoltage[3][3],m_Phasor.ACUReactance[3][3],"ACU for Tower 3 Mode 3", ACUDesigned[3][3],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][3]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][3]==0 && m_Phasor.FieldRatio[2][3]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][3].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][3]/m_Phasor.DriveImpedance[1][3].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][3].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][3]/m_Phasor.DriveImpedance[2][3].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][3]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 55: //cases 53 and 54 design tower 4 mode 3
			if(i>=0)
				PShifterDesigned[3][4]=FALSE;
			if (m_Phasor.FieldRatio[3][4]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][4]=="Shunt" || m_Phasor.PDType[3][4]=="None")
				{
					if(m_Phasor.PShifter[3][4]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][4], 
							m_Phasor.PSCap[3][4], m_Phasor.PSInd[3][4], m_Phasor.PSCurrent[3][4], 
							m_Phasor.PSVoltage[3][4], "Zero Degree Phase Shifter for Tower 4 Mode 3", 
							PShifterDesigned[3][4],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][4],
       						m_Phasor.PShifter[3][4], 50.0, m_Phasor.PSCap[3][4],
							m_Phasor.PSInd[3][4],m_Phasor.PSCurrent[3][4],
							m_Phasor.PSVoltage[3][4],m_Phasor.PSReactance[3][4],"Phase Shifter for Tower 4 Mode 3", 
							PShifterDesigned[3][4],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][4]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][4], m_Phasor.TowerPower[3][4],
						m_Phasor.PDCap[3][4], m_Phasor.PDInd[3][4], m_Phasor.PDCurrent[3][4],
						m_Phasor.PDVoltage[3][4],m_Phasor.PDReactance[3][4],"Power Divider Pi Design for Tower 4 Mode 3", 
						PShifterDesigned[3][4]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][4]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][4],
       						m_Phasor.PDPhase[3][4], 50.0, m_Phasor.PDCap[3][4],
							m_Phasor.PDInd[3][4],m_Phasor.PDCurrent[3][4],
							m_Phasor.PDVoltage[3][4],m_Phasor.PDReactance[3][4],"Power Divider for Tower 4 Mode 3", 
							PShifterDesigned[3][4],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][4]=TRUE;
			break;
		
		case 56:
			if (m_Phasor.FieldRatio[3][4]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][4]==0 && m_Phasor.FieldRatio[2][4]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[4][1] || m_Phasor.CommonComponents[4][2])//design regular ACU alone for tower 4 mode 3
				{
					if(i>=0)
						ACUDesigned[3][4]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][4],
       					m_Phasor.ACU[3][4], m_Phasor.DriveImpedance[3][4], m_Phasor.ACUCap[3][4],
						m_Phasor.ACUInd[3][4],m_Phasor.ACUCurrent[3][4],
						m_Phasor.ACUVoltage[3][4],m_Phasor.ACUReactance[3][4],"ACU for Tower 4 Mode 3", ACUDesigned[3][4],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][4]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][4]==0 && m_Phasor.FieldRatio[2][4]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][4].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][4]/m_Phasor.DriveImpedance[1][4].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][4].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][4]/m_Phasor.DriveImpedance[2][4].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][4]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 57: //cases 55 and 56 design tower 5 mode 3
			if(i>=0)
				PShifterDesigned[3][5]=FALSE;
			if (m_Phasor.FieldRatio[3][5]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][5]=="Shunt" || m_Phasor.PDType[3][5]=="None")
				{
					if(m_Phasor.PShifter[3][5]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][5], 
							m_Phasor.PSCap[3][5], m_Phasor.PSInd[3][5], m_Phasor.PSCurrent[3][5], 
							m_Phasor.PSVoltage[3][5], "Zero Degree Phase Shifter for Tower 5 Mode 3", 
							PShifterDesigned[3][5],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][5],
       						m_Phasor.PShifter[3][5], 50.0, m_Phasor.PSCap[3][5],
							m_Phasor.PSInd[3][5],m_Phasor.PSCurrent[3][5],
							m_Phasor.PSVoltage[3][5],m_Phasor.PSReactance[3][5],"Phase Shifter for Tower 5 Mode 3", 
							PShifterDesigned[3][5],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][5]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][5], m_Phasor.TowerPower[3][5],
						m_Phasor.PDCap[3][5], m_Phasor.PDInd[3][5], m_Phasor.PDCurrent[3][5],
						m_Phasor.PDVoltage[3][5],m_Phasor.PDReactance[3][5],"Power Divider Pi Design for Tower 5 Mode 3", 
						PShifterDesigned[3][5]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][5]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][5],
       						m_Phasor.PDPhase[3][5], 50.0, m_Phasor.PDCap[3][5],
							m_Phasor.PDInd[3][5],m_Phasor.PDCurrent[3][5],
							m_Phasor.PDVoltage[3][5],m_Phasor.PDReactance[3][5],"Power Divider for Tower 5 Mode 3", 
							PShifterDesigned[3][5],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][5]=TRUE;
			break;
		
		case 58:
			if (m_Phasor.FieldRatio[3][5]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][5]==0 && m_Phasor.FieldRatio[2][5]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[5][1] || m_Phasor.CommonComponents[5][2])//design regular ACU alone for tower 5 mode 3
				{
					if(i>=0)
						ACUDesigned[3][5]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][5],
       					m_Phasor.ACU[3][5], m_Phasor.DriveImpedance[3][5], m_Phasor.ACUCap[3][5],
						m_Phasor.ACUInd[3][5],m_Phasor.ACUCurrent[3][5],
						m_Phasor.ACUVoltage[3][5],m_Phasor.ACUReactance[3][5],"ACU for Tower 5 Mode 3", ACUDesigned[3][5],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][5]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][5]==0 && m_Phasor.FieldRatio[2][5]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][5].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][5]/m_Phasor.DriveImpedance[1][5].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][5].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][5]/m_Phasor.DriveImpedance[2][5].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][5]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 59: //cases 57 and 58 design tower 6 mode 3
			if(i>=0)
				PShifterDesigned[3][6]=FALSE;
			if (m_Phasor.FieldRatio[3][6]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][6]=="Shunt" || m_Phasor.PDType[3][6]=="None")
				{
					if(m_Phasor.PShifter[3][6]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][6], 
							m_Phasor.PSCap[3][6], m_Phasor.PSInd[3][6], m_Phasor.PSCurrent[3][6], 
							m_Phasor.PSVoltage[3][6], "Zero Degree Phase Shifter for Tower 6 Mode 3", 
							PShifterDesigned[3][6],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][6],
       						m_Phasor.PShifter[3][6], 50.0, m_Phasor.PSCap[3][6],
							m_Phasor.PSInd[3][6],m_Phasor.PSCurrent[3][6],
							m_Phasor.PSVoltage[3][6],m_Phasor.PSReactance[3][6],"Phase Shifter for Tower 6 Mode 3", 
							PShifterDesigned[3][6],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][6]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][6], m_Phasor.TowerPower[3][6],
						m_Phasor.PDCap[3][6], m_Phasor.PDInd[3][6], m_Phasor.PDCurrent[3][6],
						m_Phasor.PDVoltage[3][6],m_Phasor.PDReactance[3][6],"Power Divider Pi Design for Tower 6 Mode 3", 
						PShifterDesigned[3][6]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][6]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][6],
       						m_Phasor.PDPhase[3][6], 50.0, m_Phasor.PDCap[3][6],
							m_Phasor.PDInd[3][6],m_Phasor.PDCurrent[3][6],
							m_Phasor.PDVoltage[3][6],m_Phasor.PDReactance[3][6],"Power Divider for Tower 6 Mode 3", 
							PShifterDesigned[3][6],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][6]=TRUE;
			break;
		
		case 60:
			if (m_Phasor.FieldRatio[3][6]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][6]==0 && m_Phasor.FieldRatio[2][6]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[6][1] || m_Phasor.CommonComponents[6][2])//design regular ACU alone for tower 6 mode 3
				{
				if(i>=0)
					ACUDesigned[3][6]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][6],
       					m_Phasor.ACU[3][6], m_Phasor.DriveImpedance[3][6], m_Phasor.ACUCap[3][6],
						m_Phasor.ACUInd[3][6],m_Phasor.ACUCurrent[3][6],
						m_Phasor.ACUVoltage[3][6],m_Phasor.ACUReactance[3][6],"ACU for Tower 6 Mode 3", ACUDesigned[3][6],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][6]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][6]==0 && m_Phasor.FieldRatio[2][6]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][6].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][6]/m_Phasor.DriveImpedance[1][6].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][6].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][6]/m_Phasor.DriveImpedance[2][6].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][6]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 61: //cases 59 and 60 design tower 7 mode 3
			if(i>=0)
				PShifterDesigned[3][7]=FALSE;
			if (m_Phasor.FieldRatio[3][7]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][7]=="Shunt" || m_Phasor.PDType[3][7]=="None")
				{
					if(m_Phasor.PShifter[3][7]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][7], 
							m_Phasor.PSCap[3][7], m_Phasor.PSInd[3][7], m_Phasor.PSCurrent[3][7], 
							m_Phasor.PSVoltage[3][7], "Zero Degree Phase Shifter for Tower 7 Mode 3", 
							PShifterDesigned[3][7],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][7],
       						m_Phasor.PShifter[3][7], 50.0, m_Phasor.PSCap[3][7],
							m_Phasor.PSInd[3][7],m_Phasor.PSCurrent[3][7],
							m_Phasor.PSVoltage[3][7],m_Phasor.PSReactance[3][7],"Phase Shifter for Tower 7 Mode 3", 
							PShifterDesigned[3][7],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][7]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][7], m_Phasor.TowerPower[3][7],
						m_Phasor.PDCap[3][7], m_Phasor.PDInd[3][7], m_Phasor.PDCurrent[3][7],
						m_Phasor.PDVoltage[3][7],m_Phasor.PDReactance[3][7],"Power Divider Pi Design for Tower 7 Mode 3", 
						PShifterDesigned[3][7]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][7]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][7],
       						m_Phasor.PDPhase[3][7], 50.0, m_Phasor.PDCap[3][7],
							m_Phasor.PDInd[3][7],m_Phasor.PDCurrent[3][7],
							m_Phasor.PDVoltage[3][7],m_Phasor.PDReactance[3][7],"Power Divider for Tower 7 Mode 3", 
							PShifterDesigned[3][7],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][7]=TRUE;
			break;
		
		case 62:
			if (m_Phasor.FieldRatio[3][7]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][7]==0 && m_Phasor.FieldRatio[2][7]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[7][1] || m_Phasor.CommonComponents[7][2])//design regular ACU alone for tower 7 mode 3
				{
					if(i>=0)
						ACUDesigned[3][7]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][7],
       					m_Phasor.ACU[3][7], m_Phasor.DriveImpedance[3][7], m_Phasor.ACUCap[3][7],
						m_Phasor.ACUInd[3][7],m_Phasor.ACUCurrent[3][7],
						m_Phasor.ACUVoltage[3][7],m_Phasor.ACUReactance[3][7],"ACU for Tower 7 Mode 3", ACUDesigned[3][7],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][7]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][7]==0 && m_Phasor.FieldRatio[2][7]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][7].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][7]/m_Phasor.DriveImpedance[1][7].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][7].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][7]/m_Phasor.DriveImpedance[2][7].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][7]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	

		case 63: //cases 61 and 62 design tower 8 mode 3
			if(i>=0)
				PShifterDesigned[3][8]=FALSE;
			if (m_Phasor.FieldRatio[3][8]!=0 && !m_Phasor.SingleTower[3] && m_Phasor.Modes>=3)
			{
				if (m_Phasor.PDType[3][8]=="Shunt" || m_Phasor.PDType[3][8]=="None")
				{
					if(m_Phasor.PShifter[3][8]==0)//design zero degree PShifter
					{
						i=DoDlg11(dlg11, m_Phasor.Frequency, m_Phasor.TowerPower[3][8], 
							m_Phasor.PSCap[3][8], m_Phasor.PSInd[3][8], m_Phasor.PSCurrent[3][8], 
							m_Phasor.PSVoltage[3][8], "Zero Degree Phase Shifter for Tower 8 Mode 3", 
							PShifterDesigned[3][8],m_Phasor.uh[3]);
					}
					else //design Tee network for shunt divider
					{
						i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][8],
       						m_Phasor.PShifter[3][8], 50.0, m_Phasor.PSCap[3][8],
							m_Phasor.PSInd[3][8],m_Phasor.PSCurrent[3][8],
							m_Phasor.PSVoltage[3][8],m_Phasor.PSReactance[3][8],"Phase Shifter for Tower 8 Mode 3", 
							PShifterDesigned[3][8],m_Phasor.uh[3]);
					}
				}
				else if (m_Phasor.PDType[3][8]=="PI")//design pi network power divider
				{
					i=DoDlg9(dlg9,m_Phasor.SystemPower[3], m_Phasor.BusImped[3],
						m_Phasor.PDPhase[3][8], m_Phasor.TowerPower[3][8],
						m_Phasor.PDCap[3][8], m_Phasor.PDInd[3][8], m_Phasor.PDCurrent[3][8],
						m_Phasor.PDVoltage[3][8],m_Phasor.PDReactance[3][8],"Power Divider Pi Design for Tower 8 Mode 3", 
						PShifterDesigned[3][8]);
				}
				else //design tee network power divider
				{
					rrin = m_Phasor.SystemPower[3]*(pow(m_Phasor.BusImped[3].getre(),2)
						+pow(m_Phasor.BusImped[3].getim(),2))/m_Phasor.BusImped[3].getre()/
						fabs(m_Phasor.TowerPower[3][8]);
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][8],
       						m_Phasor.PDPhase[3][8], 50.0, m_Phasor.PDCap[3][8],
							m_Phasor.PDInd[3][8],m_Phasor.PDCurrent[3][8],
							m_Phasor.PDVoltage[3][8],m_Phasor.PDReactance[3][8],"Power Divider for Tower 8 Mode 3", 
							PShifterDesigned[3][8],m_Phasor.uh[3],rrin);
				}
			}
			position+=i; UpdateAllViews(NULL);
			if(i>0) 
				PShifterDesigned[3][8]=TRUE;
			break;
		
		case 64:
			if (m_Phasor.FieldRatio[3][8]!=0 && m_Phasor.Modes>=3)
			{
				if(i==-1 && m_Phasor.FieldRatio[1][8]==0 && m_Phasor.FieldRatio[2][8]==0)
                {
                    m_Phasor.Pop();
                    m_Phasor.Pop();
                }
				if(m_Phasor.CommonComponents[8][1] || m_Phasor.CommonComponents[8][2])//design regular ACU alone for tower 8 mode 3
				{
					if(i>=0)
						ACUDesigned[3][8]=FALSE;
					i=DoDlg8(dlg8, m_Phasor.Frequency, m_Phasor.TowerPower[3][8],
       					m_Phasor.ACU[3][8], m_Phasor.DriveImpedance[3][8], m_Phasor.ACUCap[3][8],
						m_Phasor.ACUInd[3][8],m_Phasor.ACUCurrent[3][8],
						m_Phasor.ACUVoltage[3][8],m_Phasor.ACUReactance[3][8],"ACU for Tower 8 Mode 3", ACUDesigned[3][8],m_Phasor.uh[3]);
					if(i>0)
						ACUDesigned[3][8]=TRUE;
				}
                if(i==1 && m_Phasor.FieldRatio[1][8]==0 && m_Phasor.FieldRatio[2][8]==0)
			    {
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[1][8].getim()/omega,
					    sqrt(m_Phasor.TowerPower[1][8]/m_Phasor.DriveImpedance[1][8].getre()));
				    RealizeTowerCoil(1.5*-m_Phasor.DriveImpedance[2][8].getim()/omega,
					    sqrt(m_Phasor.TowerPower[2][8]/m_Phasor.DriveImpedance[2][8].getre()));
			    }
			}
			else
			{
				ACUDesigned[3][8]=FALSE;
			}
			position+=i; UpdateAllViews(NULL);
			break;	
		
		case 65: 
			if(HARRIS)
			{
				//do TLine Adjustments
				i = DoDlg13(dlg13);
				position+=i;
				break;
			}
			if(i==0) i=1;
			position+=i;
			break;

		case 66: //do analysis frequency
			dlg12.m_AnalysisFrequency = m_Phasor.AnalysisFrequency;
			i = dlg12.DoModal();
			if(i == IDOK)
			{
				i = 1;
				m_Phasor.AnalysisFrequency = dlg12.m_AnalysisFrequency;
			}
			else if(i == IDCANCEL)
			{
				i = 0;
			}
			else
			{
				i = -1;
			}
			position += i;
			break;

		case 67: //do system analysis
			BeginWaitCursor();
			m_Phasor.MmaDrive(pView->GetParentFrame()->m_hWnd);
			m_Phasor.FileBuild();
			m_Phasor.RunWCAP();
			//calculate the QMatrix = YMatrix cross HMatrix
			m_Phasor.CalcQMatrix();
			EndWaitCursor();
			m_Phasor.CalcPlots();
			PhasorCompleted=TRUE;
			position+=i;
			break;

		default:
			i=0;
			position=66;
			break;
		}//end switch
		
		if(i==0)
			cont=FALSE;

		if(m_currentView == 1 || m_currentView == 6)
			((CDataView*)((CFrameWnd*)AfxGetMainWnd())->GetActiveView())->Refresh();

	}//end while
	m_currentView=1;
	UpdateAllViews(NULL);//draw the views when we exit the wizard
}

int CPhasorDoc::DoDlg9(CDialogPiDesign & dlg9, double SystemPower, Cmplx BusImped, double PDPhase, double TowerPower,
					   double PDCap[], double PDInd[], double PDCurrent[], double PDVoltage[], double PDReactance[], CString title, BOOL designed)
{
	dlg9.Frequency = m_Phasor.Frequency;
	dlg9.SystemPower = SystemPower;
	dlg9.BusImped = Cmplx(fabs(BusImped.getre()), BusImped.getim());
	dlg9.PiPhase = PDPhase;
	dlg9.Power = fabs(TowerPower);
	dlg9.MinCoilReactance = 50;
	dlg9.designed = designed;
	for(int i=1;i<=3;i++)
	{
		dlg9.PiCap[i] = PDCap[i];
		dlg9.PiInd[i] = PDInd[i];
		dlg9.PiCurrent[i] = PDCurrent[i];
		dlg9.PiVoltage[i] = PDVoltage[i];
		dlg9.PiReactance[i] = PDReactance[i];
	}
	dlg9.title = title;
	dlg9.p_Phasor = &m_Phasor;

	int j=dlg9.DoModal();
	if(j!=IDCANCEL)
	{
		for(int i=1;i<=3;i++)
		{
			PDCap[i] = dlg9.PiCap[i];
			PDInd[i] = dlg9.PiInd[i];
			PDCurrent[i] = dlg9.PiCurrent[i];
			PDVoltage[i] = dlg9.PiVoltage[i];
			PDReactance[i] = dlg9.PiReactance[i];
		}
		if(j==IDOK)
			return 1;
		else
			return -1;
	}
	else
		return 0;
}

int CPhasorDoc::DoDlg10(CDialogCommonTeeDesign &dlg10, double TowerPower1, double TowerPower2, double ACU1, 
						double ACU2, Cmplx DriveImpedance1, Cmplx DriveImpedance2, double ACUCap1[], 
						double ACUCap2[], double ACUInd1[], double ACUInd2[], double ACUCurrent1[], 
						double ACUCurrent2[], double ACUVoltage1[], double ACUVoltage2[], double ACUReactance1[],
						double ACUReactance2[], BOOL done1, 
						BOOL done2,CString title)
{
int i;
	dlg10.done = done1 & done2;
	dlg10.Frequency = m_Phasor.Frequency;
	dlg10.TowerPower[1]=fabs(TowerPower1);
	dlg10.TowerPower[2]=fabs(TowerPower2);
	dlg10.ACU[1]=ACU1;
	dlg10.ACU[2]=ACU2;
	dlg10.DriveImpedance[1]=Cmplx(fabs(DriveImpedance1.getre()), DriveImpedance1.getim());
	dlg10.DriveImpedance[2]=Cmplx(fabs(DriveImpedance2.getre()), DriveImpedance2.getim());
	dlg10.ACUCap[1]=ACUCap1[1];
	dlg10.ACUCap[2]=ACUCap1[2];
	dlg10.ACUCap[3]=ACUCap1[3];
	dlg10.ACUCap[4]=ACUCap2[1];
	dlg10.ACUCap[5]=ACUCap2[2];
	dlg10.ACUCap[6]=ACUCap2[3];

	dlg10.ACUInd[1]=ACUInd1[1];
	dlg10.ACUInd[2]=ACUInd1[2];
	dlg10.ACUInd[3]=ACUInd1[3];
	dlg10.ACUInd[4]=ACUInd2[1];
	dlg10.ACUInd[5]=ACUInd2[2];
	dlg10.ACUInd[6]=ACUInd2[3];

	dlg10.ACUCurrent[1]=ACUCurrent1[1];
	dlg10.ACUCurrent[2]=ACUCurrent1[2];
	dlg10.ACUCurrent[3]=ACUCurrent1[3];
	dlg10.ACUCurrent[4]=ACUCurrent2[1];
	dlg10.ACUCurrent[5]=ACUCurrent2[2];
	dlg10.ACUCurrent[6]=ACUCurrent2[3];

	dlg10.ACUVoltage[1]=ACUVoltage1[1];
	dlg10.ACUVoltage[2]=ACUVoltage1[2];
	dlg10.ACUVoltage[3]=ACUVoltage1[3];
	dlg10.ACUVoltage[4]=ACUVoltage2[1];
	dlg10.ACUVoltage[5]=ACUVoltage2[2];
	dlg10.ACUVoltage[6]=ACUVoltage2[3];

	dlg10.ACUReactance[1]=ACUReactance1[1];
	dlg10.ACUReactance[2]=ACUReactance1[2];
	dlg10.ACUReactance[3]=ACUReactance1[3];
	dlg10.ACUReactance[4]=ACUReactance2[1];
	dlg10.ACUReactance[5]=ACUReactance2[2];
	dlg10.ACUReactance[6]=ACUReactance2[3];
	dlg10.p_Phasor = &m_Phasor;

	dlg10.MinCoilReactance = 40.0;
	dlg10.title = title;

	i=dlg10.DoModal();
	if(i!=IDCANCEL)
		if(i==IDOK)
		{
			ACUCap1[1]=dlg10.ACUCap[1];
			ACUCap1[2]=dlg10.ACUCap[2];
			ACUCap1[3]=dlg10.ACUCap[3];
			ACUCap2[1]=dlg10.ACUCap[4];
			ACUCap2[2]=dlg10.ACUCap[5];
			ACUCap2[3]=dlg10.ACUCap[6];

			ACUInd1[1]=dlg10.ACUInd[1];
			ACUInd1[2]=dlg10.ACUInd[2];
			ACUInd1[3]=dlg10.ACUInd[3];
			ACUInd2[1]=dlg10.ACUInd[4];
			ACUInd2[2]=dlg10.ACUInd[5];
			ACUInd2[3]=dlg10.ACUInd[6];

			ACUCurrent1[1]=dlg10.ACUCurrent[1];
			ACUCurrent1[2]=dlg10.ACUCurrent[2];
			ACUCurrent1[3]=dlg10.ACUCurrent[3];
			ACUCurrent2[1]=dlg10.ACUCurrent[4];
			ACUCurrent2[2]=dlg10.ACUCurrent[5];
			ACUCurrent2[3]=dlg10.ACUCurrent[6];

			ACUVoltage1[1]=dlg10.ACUVoltage[1];
			ACUVoltage1[2]=dlg10.ACUVoltage[2];
			ACUVoltage1[3]=dlg10.ACUVoltage[3];
			ACUVoltage2[1]=dlg10.ACUVoltage[4];
			ACUVoltage2[2]=dlg10.ACUVoltage[5];
			ACUVoltage2[3]=dlg10.ACUVoltage[6];

			ACUReactance1[1]=dlg10.ACUReactance[1];
			ACUReactance1[2]=dlg10.ACUReactance[2];
			ACUReactance1[3]=dlg10.ACUReactance[3];
			ACUReactance2[1]=dlg10.ACUReactance[4];
			ACUReactance2[2]=dlg10.ACUReactance[5];
			ACUReactance2[3]=dlg10.ACUReactance[6];
			return 1;
		}
		else
			return -1;
	else
		return 0;
	
}

int CPhasorDoc::DoDlg11(CDialogZeroDegPhaseDesign &dlg11, double Frequency, 
						double TowerPower, double PSCap[], double PSInd[], 
						double PSCurrent[], double PSVoltage[], 
						CString title, BOOL designed,int uh)
{
	dlg11.uh=uh;
	dlg11.Frequency = Frequency;
	dlg11.TowerPower = fabs(TowerPower);
	dlg11.Cap = PSCap[1];
	dlg11.Ind = PSInd[1];
	dlg11.Current = PSCurrent[1];
	dlg11.Voltage = PSVoltage[1];
	dlg11.designed = designed;
	dlg11.p_Phasor = &m_Phasor;
	dlg11.title = title;
	
	int i=dlg11.DoModal();
	if(i!=IDCANCEL)
		if(i==IDOK)
		{
			PSCap[1] = dlg11.Cap;
			PSInd[1] = dlg11.Ind;
			PSCurrent[1] = dlg11.Current;
			PSVoltage[1] = dlg11.Voltage;
			return 1;
		}
		else
			return -1;
	else
		return 0;
}

int CPhasorDoc::DoDlg13(CDialogTLineAdjust &dlg13)
{
	dlg13.m_TLinePhase1 = m_Phasor.TLineAdjustment[1];
	dlg13.m_TLinePhase2 = m_Phasor.TLineAdjustment[2];
	dlg13.m_TLinePhase3 = m_Phasor.TLineAdjustment[3];
	dlg13.p_Phasor = &m_Phasor;
	
	int i=dlg13.DoModal();
	if(i!=IDCANCEL)
		if(i==IDOK)
		{
			m_Phasor.TLineAdjustment[1] = dlg13.m_TLinePhase1;
			m_Phasor.TLineAdjustment[2] = dlg13.m_TLinePhase2;
			m_Phasor.TLineAdjustment[3] = dlg13.m_TLinePhase3;
			return 1;
		}
		else
			return -1;
	else
		return 0;
}
void CPhasorDoc::RealizeTowerCoil(double ind, double cur)
{
int i;
int IndIndex=0;
	if(m_Phasor.getDatabase()==2) //pick one from Kintronics/Harris
	{
		for(i=(HARRIS?235:356);i<=(HARRIS?240:416);i++)//pick inleg inductor
		{
			if(m_Phasor.m_ComponentList[i].Inductance>ind &&
				m_Phasor.m_ComponentList[i].Current[1][1]>cur*m_Phasor.getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	else if (m_Phasor.getDatabase()==3) //pick from Phasetek
	{
		for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)//pick inleg inductor
		{
			if(m_Phasor.m_ComponentList[i].Inductance>ind &&
				m_Phasor.m_ComponentList[i].Current[1][1]>cur*m_Phasor.getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	else //pick from LBA
	{
		for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)//pick inleg inductor
		{
			if(m_Phasor.m_ComponentList[i].Inductance>ind &&
				m_Phasor.m_ComponentList[i].Current[1][1]>cur*m_Phasor.getSafetyCurrent())
			{
				IndIndex=i;
				break;
			}
		}
	}
	if(IndIndex==0)
		IndIndex=999;

	if(IndIndex==999)
		m_Phasor.PushUnrealized(-1,ind,cur,-1);
	m_Phasor.Push(IndIndex,TRUE);
}

void CPhasorDoc::OnWcap() 
{
int i,j;
OPENFILENAME sfn;       // common dialog box structure
char szFile[260];       // buffer for filename
char str[260];
char s[5];
//HWND hwnd;              // owner window
FILE *f;				// file pointer for saved files

sprintf_s(szFile,"%s",m_Phasor.Call + ".CIR");
// Initialize OPENFILENAME
ZeroMemory(&sfn, sizeof(OPENFILENAME));
sfn.lStructSize = sizeof(OPENFILENAME);
sfn.hwndOwner = AfxGetMainWnd()->m_hWnd;
sfn.lpstrFile = szFile;
sfn.nMaxFile = sizeof(szFile);
sfn.lpstrFilter = "Circuit File (*.CIR)\0*.CIR\0";
sfn.nFilterIndex = 1;
sfn.lpstrFileTitle = NULL;
sfn.nMaxFileTitle = 0;
sfn.lpstrInitialDir = NULL;
sfn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
sfn.lpstrDefExt = ".cir";
// Display the Open dialog box. 

	if (GetSaveFileName(&sfn)==TRUE) 
	{
		sprintf_s(str,"%s",szFile);
		for(i=1;i<=m_Phasor.Modes;i++)
		{
			j=0;
			sprintf_s(szFile,"%s",str);
			szFile[strlen(szFile)-4]=0;
			_itoa_s(i,s,5,10);
			strcat_s(szFile,260,s);
			strcat_s(szFile,260,".CIR");
			fopen_s(&f, szFile,"w");
			while(m_Phasor.WCAP[i][j][0]!=0)//while not at the end
			{
				fprintf(f,"%s\n",m_Phasor.WCAP[i][j]);
				j++;
			}
			fclose(f);
		}
	}
}

void CPhasorDoc::OnUpdateWcap(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted)
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

void CPhasorDoc::OnPlist() 
{
int j;
OPENFILENAME sfn;       // common dialog box structure
char szFile[260];       // buffer for filename
char str[260];
//HWND hwnd;              // owner window
FILE *f;				// file pointer for saved files

sprintf_s(szFile,"%s",m_Phasor.Call + ".TXT");
// Initialize OPENFILENAME
ZeroMemory(&sfn, sizeof(OPENFILENAME));
sfn.lStructSize = sizeof(OPENFILENAME);
sfn.hwndOwner = AfxGetMainWnd()->m_hWnd;
sfn.lpstrFile = szFile;
sfn.nMaxFile = sizeof(szFile);
sfn.lpstrFilter = "Parts File (*.TXT)\0*.TXT\0";
sfn.nFilterIndex = 1;
sfn.lpstrFileTitle = NULL;
sfn.nMaxFileTitle = 0;
sfn.lpstrInitialDir = NULL;
sfn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
sfn.lpstrDefExt = ".txt";
// Display the Open dialog box. 

	if (GetSaveFileName(&sfn)==TRUE) 
	{
		sprintf_s(str,"%s",szFile);
		j=0;
		sprintf_s(szFile,"%s",str);
		szFile[strlen(szFile)-4]=0;
		strcat_s(szFile,260,".TXT");
		fopen_s(&f,szFile,"w");
		while(PLIST[j][0]!=0)//while not at the end
		{
			fprintf(f,"%s\n",PLIST[j]);
			j++;
		}
		fclose(f);
	}
}

void CPhasorDoc::OnUpdatePlist(CCmdUI* pCmdUI) 
{
	if(PLIST[0][0]!=0)
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

void CPhasorDoc::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	if(PhasorCompleted && (m_currentView==2 || 
						   m_currentView==3 ||
						   m_currentView==4 ||
						   m_currentView==5))
	{
		pCmdUI->Enable(TRUE);
	}
	else
	{
		pCmdUI->Enable(FALSE);
	}
}

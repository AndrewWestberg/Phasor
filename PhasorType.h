// PhasorType.h: interface for the CPhasorType class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PHASORTYPE_H__B791CCE1_DCC8_11D0_9CB7_4C4307C10000__INCLUDED_)
#define AFX_PHASORTYPE_H__B791CCE1_DCC8_11D0_9CB7_4C4307C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "Cmplx.h"
#include "PhasorComponent.h"

class CPhasorType  
{
private:
	void Calz(int n,int n1,int l[],double al[],double bk,int lr[],double rad2[10][72],
					   double xx[],double xy[],double xz[],double tx[],
					   double ty[],double tz[],Cmplx z[], HWND hwndPB);
	void Lineq(int n, Cmplx z[], HWND hwndPB,BOOL progress=TRUE);
	

public:
	CPhasorComponent m_ComponentList[696]; // capacitors start at 1-210. 
										   // fixed inductors start at 211-355 for Kintronic
										   // variable inductors start at 356-416 for Kintronic
										   // fixed inductors start at 417-524 for Phasetek
										   // variable inductors start at 525-596 for Phasetek
										   // fixed ind start at 597-663 for LBA
										   // variable ind start at 664-695 for LBA
//Harris component list
//	CPhasorComponent m_ComponentList[520]; // capacitors start at 1-210. 
//										   // fixed inductors start at 211-234 for Harris
//										   // variable inductors start at 235-240 for Harris
//										   // fixed inductors start at 241-348 for Phasetek
//										   // variable inductors start at 349-420 for Phasetek
//										   // fixed ind start at 421-487 for LBA
//										   // variable ind start at 488-519 for LBA
//

	int PartsList[500]; //list starts at zero
	int CurrentPart;
    BOOL towercoilFlags[500]; //list of which parts in the partslist are tower coils
	BOOL ExcludePart[500];
    struct unrealized{
        double cap;
        double ind;
        double current;
        double voltage;
    }UnrealizedParts[500];
	//property sheet vars
	int m_ImpedVariation;
	int m_CoilDBase;
	int m_PosModulation;
	int m_Safety;
	int m_Choke;
	int m_PwrDiv;
	int m_Metering;
	int m_Sampling;
	BOOL m_CommonPoint;
	BOOL m_CommonPointBridge;
	BOOL m_CommonPointTee; //after common point tee
	BOOL m_MainAux;
	BOOL m_TLines;
	BOOL m_PhaseShifters;

	BOOL CommonComponents[9][5];
	BOOL BeenCalculated[4];
	void TLine();
	double FieldPhase[4][9];
	double FieldRatio[4][9];
	double TlineLength[4][9];
	double TlineVelocity[4][9];
	double TlinePhase[4][9];
	double SystemPower[4];
	double TLineAdjustment[4]; //adjustment for Harris
	int Modes;
	CString ModeName[4];
	CString Call;
	int Towers;
	double Frequency;
	double Height[9];
	double Spacing[9];
	double Orientation[9];
	double FaceWidth[9];
	double TopFaceWidth[9];
	double VelocityFactor[9];
	double TowerPower[4][9];    //first is for each mode
	Cmplx DriveCurrent[4][9];   //first subscript is for each mode
	Cmplx DriveImpedance[4][9]; //first subscript is for each mode
	Cmplx YMatrix[14][9][9];//first is for thirteen frequencies.
	
	Cmplx (*ZMatrix)[9][9];//[14][9][9];//first is for thirteen frequencies.
	Cmplx (*TMatrix)[9][9];//[14][9][9];
	Cmplx (*HMatrix)[9][9];//[14][9][9];
	Cmplx (*QMatrix)[9][9];//[14][9][9]; //the old H-Matrix
	Cmplx (*TowerCurrent)[601];//[4][301];
	Cmplx (*PrintedTowerCurrent)[601];//[4][301];
	Cmplx *DetunedTowerCurrent;//[301];
	int NumberTriangles[9];

	Cmplx DriveVoltage[4][9];
	CString PDType[4][9];
	double ACU[4][9];
	double PShifter[4][9];
	double PDPhase[4][9];
	double CPTeePhase[4];
	double BusPhase[4];
	Cmplx BusImped[4];
	double CPTeeCap[4][4];//first is mode, second is legs
	double CPTeeInd[4][4];
	double CPTeeCurrent[4][4];
	double CPTeeVoltage[4][4];
	double CPTeeReactance[4][4];
	Cmplx CPImped[4][4];//modes and frequency
	double PDCap[4][9][4];//modes towers, and legs
	double PDInd[4][9][4];
	double PDCurrent[4][9][4];
	double PDVoltage[4][9][4];
	double PDReactance[4][9][4];
	double PSCap[4][9][4];//modes towers, and legs
	double PSInd[4][9][4];
	double PSCurrent[4][9][4];
	double PSVoltage[4][9][4];
	double PSReactance[4][9][4];
	double ACUCap[4][9][4];
	double ACUInd[4][9][4];
	double ACUCurrent[4][9][4];
	double ACUVoltage[4][9][4];
	double ACUReactance[4][9][4];
	char WCAP[4][650][255]; //three files 350 lines each.  Each line is 255 characters.
	int hipower[4];
	float xval[4][4][361]; //changed to float in 2.1.1.11
	float yval[4][4][361]; //changed to float in 2.1.1.11
	double uhtop[4][9];
	double uhbottom[4][9];
	double uhmutual[4][9];
	Cmplx PDImped[4][9];
	Cmplx lambda[14][9][9]; //freq towers towers
	Cmplx FreqFieldRatio[4][4][9];//modes freq towers
	double vswr[4][4];//modes freq
	BOOL SingleTower[4];
	int uh[4];
	int AnalysisFrequency;
	void MmaDrive(HWND hwndParent);
	CPhasorType();
	virtual ~CPhasorType();
	void CalcPlots();
	void RunWCAP();
	void CalcQMatrix();
	void FileBuild();
    void PushUnrealized(double cap, double ind, double current, double voltage);
	void Push(int index, BOOL towercoil=FALSE, BOOL exclude=FALSE);
	void Pop();
	int Top();
	int getDatabase();
	double getSafetyCurrent();
	double getSafetyVoltage();
	void Initialize();
	void Destroy();
	friend int Round(double x);
};

#endif // !defined(AFX_PHASORTYPE_H__B791CCE1_DCC8_11D0_9CB7_4C4307C10000__INCLUDED_)

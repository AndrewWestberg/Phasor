// PhasorComponent.h: interface for the CPhasorComponent class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PHASORCOMPONENT_H__96ECF1B3_9CF7_11D2_BFB5_00600806E94D__INCLUDED_)
#define AFX_PHASORCOMPONENT_H__96ECF1B3_9CF7_11D2_BFB5_00600806E94D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CPhasorComponent  
{
public:
	double Capacitance[4];
	double Current[4][4]; //component, and then which frequency: [1][1] holds indcurrent for inductors
	double Voltage[4];    
	BOOL Series;    //are the capacitors in Series??? FALSE means parallel.
	double Inductance;
	BOOL Variable;  //is it a variable inductor???
	CString Description[4]; //this is the part description.

public:
	CPhasorComponent();
	CPhasorComponent(CPhasorComponent &p);
	virtual ~CPhasorComponent();
	double getCurrent(double freq); //returns the given current for the whole component at a given frequency
	double getVoltage(); //returns the capacitor voltage by looking at "Series" variable.
	double getCapacitance();
};


#endif // !defined(AFX_PHASORCOMPONENT_H__96ECF1B3_9CF7_11D2_BFB5_00600806E94D__INCLUDED_)

// PhasorComponent.cpp: implementation of the CPhasorComponent class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Phasor.h"
#include "PhasorComponent.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CPhasorComponent::CPhasorComponent()
{
int i,j;

	for (i=0;i<4;i++)
	{
		Capacitance[i]=0;
		Voltage[i]=0;
		Description[i]="";
		for(j=0;j<4;j++)
			Current[i][j]=0;
	}
	Inductance=0;
	Series=TRUE;
	Variable=FALSE;
}

CPhasorComponent::CPhasorComponent(CPhasorComponent &p)//copy constructor
{
int i,j;

	for(i=0;i<4;i++)
	{
		Capacitance[i]=p.Capacitance[i];
		Voltage[i]=p.Voltage[i];
		Description[i]=p.Description[i];
		for(j=0;j<4;j++)
			Current[i][j]=p.Current[i][j];
	}
	Inductance=p.Inductance;
	Series=p.Series;
	Variable=p.Variable;
}

CPhasorComponent::~CPhasorComponent()
{

}


/*---------------------------------------------------------------------------------*/ 
//	returns the given current for the whole component at a given frequency
/*---------------------------------------------------------------------------------*/
double CPhasorComponent::getCurrent(double freq)
{
	if(freq>=1)
	{
		return(((Capacitance[1]+Capacitance[2]+Capacitance[3])/Capacitance[1])*
			(((freq-1)/2)*(Current[1][1]-Current[1][2])+Current[1][2]));
	}
	else
	{
		return(((Capacitance[1]+Capacitance[2]+Capacitance[3])/Capacitance[1])*
			(((freq-0.3)/0.7)*(Current[1][2]-Current[1][3])+Current[1][3]));
	}
}


/*---------------------------------------------------------------------------------*/ 
//returns the vacuum capacitor voltage by looking at "Series" variable.
/*---------------------------------------------------------------------------------*/ 
double CPhasorComponent::getVoltage()
{
	if(Series)
	{
		return(((Capacitance[1]+Capacitance[2]+Capacitance[3])/Capacitance[1])*Voltage[1]);
	}
	else
	{
		return(Voltage[1]);
	}
}

double CPhasorComponent::getCapacitance()
{
	if(!Series)
	{
		return(Capacitance[1]+Capacitance[2]+Capacitance[3]);
	}
	else if(Capacitance[2]==0) //one cap series
	{
		return(Capacitance[1]);
	}
	else if(Capacitance[3]==0)//2 cap series
	{
		return(1/(1/Capacitance[1]+1/Capacitance[2]));
	}
	else //3 cap series
	{
		return(1/(1/Capacitance[1]+1/Capacitance[2]+1/Capacitance[3]));
	}
}

// PhasorType.cpp: implementation of the CPhasorType class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Phasor.h"
#include <fstream>
#include "PhasorType.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

using namespace std;

long progresscount=0;
extern BOOL HARRIS;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CPhasorType::~CPhasorType()
{
	Destroy();
}

void CPhasorType::Destroy()
{
	delete [] ZMatrix;
	delete [] TMatrix;
	delete [] HMatrix;
	delete [] QMatrix;
	delete [] TowerCurrent;
	delete [] PrintedTowerCurrent;
	delete [] DetunedTowerCurrent;
}

CPhasorType::CPhasorType()
{
	Initialize();
}

void CPhasorType::Initialize()
{
int i,j,k;
ifstream infile;
char str[300];

	sprintf_s(str,"%s",AfxGetApp()->m_pszHelpFilePath);
	str[strlen(AfxGetApp()->m_pszHelpFilePath)-10]=0;
	strcat_s(str,300,HARRIS?"parts_h.dat":"parts.dat");
	infile.open(str);
	for(i=1;i<=210;i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[2]=str;
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[3]=str;
		infile >> m_ComponentList[i].Capacitance[1];
		infile >> m_ComponentList[i].Capacitance[2];
		infile >> m_ComponentList[i].Capacitance[3];
		infile >> m_ComponentList[i].Voltage[1];
		infile >> m_ComponentList[i].Voltage[2];
		infile >> m_ComponentList[i].Voltage[3];
		infile >> m_ComponentList[i].Current[1][1];
		infile >> m_ComponentList[i].Current[1][2];
		infile >> m_ComponentList[i].Current[1][3];
		infile >> m_ComponentList[i].Current[2][1];
		infile >> m_ComponentList[i].Current[2][2];
		infile >> m_ComponentList[i].Current[2][3];
		infile >> m_ComponentList[i].Current[3][1];
		infile >> m_ComponentList[i].Current[3][2];
		infile >> m_ComponentList[i].Current[3][3];
		infile >> m_ComponentList[i].Series;
		infile.getline(str,100,'\n');
		m_ComponentList[i].Inductance=0;
		m_ComponentList[i].Variable=FALSE;
	}
	for(i=211;i<=(HARRIS?234:355);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=FALSE;
	}
	for(i=(HARRIS?234:356);i<=(HARRIS?240:416);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=TRUE;
	}
	for(i=(HARRIS?241:417);i<=(HARRIS?348:524);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=FALSE;
	}
	for(i=(HARRIS?349:525);i<=(HARRIS?420:596);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=TRUE;
	}
	for(i=(HARRIS?421:597);i<=(HARRIS?487:663);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=FALSE;
	}
	for(i=(HARRIS?488:664);i<=(HARRIS?519:695);i++)
	{
		infile.getline(str,100,'\n');
		m_ComponentList[i].Description[1]=str;
		infile >> m_ComponentList[i].Inductance;
		infile >> m_ComponentList[i].Current[1][1];
		infile.getline(str,100,'\n');
		m_ComponentList[i].Variable=TRUE;
	}
	infile.close();
	
	Call = "";
	Frequency = 0.0;
	Towers = 1;
	CurrentPart=0;
	AnalysisFrequency=1;
	for (i=0;i<=8;i++)
	{
		Height[i]=0;
		Spacing[i]=0;
		Orientation[i]=0;
		FaceWidth[i]=0;
		TopFaceWidth[i]=0;
		VelocityFactor[i]=0.925925925925925925925925925925925;
		for(j=0;j<=4;j++)
			if(j!=1)
				CommonComponents[i][j]=FALSE;
			else
				CommonComponents[i][j]=TRUE;
	}
	for(i=0;i<=3;i++)
	{
		SystemPower[i]=0.0;
		CPTeePhase[i]=-90;
		BeenCalculated[i]=FALSE;
		SingleTower[i]=FALSE;
		BusPhase[i]=0.0;
		BusImped[i].Setcomplex(0.0,0.0);
		hipower[i]=0;
		uh[i]=35;
		if(HARRIS) TLineAdjustment[i] = 0;
		for(j=0;j<=3;j++)
		{
			CPTeeCap[i][j]=0.0;
			CPTeeInd[i][j]=0.0;
			CPTeeCurrent[i][j]=0.0;
			CPTeeVoltage[i][j]=0.0;
			CPTeeReactance[i][j]=0.0;
			CPImped[i][j].Setcomplex(0.0,0.0);
			vswr[i][j]=0.0;
			for(k=0;k<=8;k++)
				FreqFieldRatio[i][j][k]=0;
			for(k=0;k<=360;k++)
			{
				xval[i][j][k]=0;
				yval[i][j][k]=0;
			}
		}
		for(j=0;j<=349;j++)
			WCAP[i][j][0]=0;
		for(j=0;j<=8;j++)
		{
			FieldPhase[i][j]=0.0;
			FieldRatio[i][j]=0.0;
			TowerPower[i][j]=0.0;
			DriveCurrent[i][j]=0;
			DriveImpedance[i][j].Setcomplex(0.0,0.0);
			DriveVoltage[i][j].Setcomplex(0.0,0.0);
			TlineLength[i][j]=0.0;
			TlineVelocity[i][j]=0.0;
			TlinePhase[i][j]=0.0;
			PDType[i][j]="";
			ACU[i][j]=0.0;
			PShifter[i][j]=0.0;
			PDPhase[i][j]=0.0;
			uhtop[i][j]=0.0;
			uhbottom[i][j]=0.0;
			uhmutual[i][j]=0.0;
			for(k=0;k<=3;k++)
			{
				PDCap[i][j][k]=0.0;
				PDInd[i][j][k]=0.0;
				PDCurrent[i][j][k]=0.0;
				PDVoltage[i][j][k]=0.0;
				PDReactance[i][j][k]=0.0;
				PSCap[i][j][k]=0.0;
				PSInd[i][j][k]=0.0;
				PSCurrent[i][j][k]=0.0;
				PSVoltage[i][j][k]=0.0;
				PSReactance[i][j][k]=0.0;
				ACUCap[i][j][k]=0.0;
				ACUInd[i][j][k]=0.0;
				ACUCurrent[i][j][k]=0.0;
				ACUVoltage[i][j][k]=0.0;
				ACUReactance[i][j][k]=0.0;
			}
			for(k=0;k<=8;k++)
			{
				YMatrix[i][j][k].Setcomplex(0.0,0.0);
				lambda[i][j][k].Setcomplex(0.0,0.0);
			}
		}
	}
	Modes=1;
	ModeName[1]="Day";
	ModeName[2]="Night";
	ModeName[3]="NDA";
	
	for(i=0;i<=499;i++)
    {
		PartsList[i]=-1;
        towercoilFlags[i]=FALSE;
        UnrealizedParts[i].cap=-1;
        UnrealizedParts[i].ind=-1;
        UnrealizedParts[i].current=-1;
        UnrealizedParts[i].voltage=-1;
		ExcludePart[i]=FALSE;
    }

	//new matrices stuff
	ZMatrix = new Cmplx[14][9][9];
	TMatrix = new Cmplx[14][9][9];
	HMatrix = new Cmplx[14][9][9];
	QMatrix = new Cmplx[14][9][9];
	TowerCurrent = new Cmplx[4][601];
	PrintedTowerCurrent = new Cmplx[4][601];
	DetunedTowerCurrent = new Cmplx[601];

	for(i=0;i<14;i++)
		for(j=0;j<9;j++)
			for(k=0;k<9;k++)
			{
				ZMatrix[i][j][k].Setcomplex(0.0,0.0);
				TMatrix[i][j][k].Setcomplex(0.0,0.0);
				HMatrix[i][j][k].Setcomplex(0.0,0.0);
				QMatrix[i][j][k].Setcomplex(0.0,0.0);
			}

	for(i=0;i<4;i++)
		for(j=0;j<301;j++)
		{
			TowerCurrent[i][j].Setcomplex(0.0,0.0);
			PrintedTowerCurrent[i][j].Setcomplex(0.0,0.0);
		}

	for(i=0;i<301;i++)
		DetunedTowerCurrent[i].Setcomplex(0.0,0.0);

}

void CPhasorType::Lineq(int n, Cmplx z[], HWND hwndPB,BOOL progress)
{
int la[601]/*[150]*/;
int i,m1,m,k,k1,k2,ls,j1,j,laj,j2;
Cmplx stor,sto,st,s;

	for(i=1;i<=n;i++)
		la[i] = i;	
	m1=0;
	for(m=1;m<=n;m++) // begin for loop 18
	{
		k=m;
		for(i=m;i<=n;i++) // begin loop 2
		{
			k1=m1+i;
			k2=m1+k;
			if((abs(z[k1])-abs(z[k2]))>0)
				k=i;
		}//end loop 2
		ls=la[m];
		la[m]=la[k];
		la[k]=ls;
		k2=m1+k;
		stor=z[k2];
		j1=0;
		for(j=1;j<=n;j++) //begin loop 7
		{
			k1=j1+k;
			k2=j1+m;
			sto=z[k1];
			z[k1]=z[k2];
			z[k2]=sto/stor;
			j1=j1+n;
		}//end loop 7
		k1=m1+m;
		z[k1]=1./stor;
		for(i=1;i<=n;i++) //begin loop 11
		{
			if(i!=m)
			{
				k1=m1+i;
				st=z[k1];
				z[k1]=0;
				j1=0;
				for (j=1;j<=n;j++)//begin loop 10
				{
					k2=j1+m;
					k1=j1+i;
					z[k1]=z[k1]-z[k2]*st;
					j1=j1+n;
				}//end loop 10
			}
		}//end loop 11
		m1=m1+n;
	}//end for loop 18
	j1=0;
	for (j=1;j<=n;j++)//begin loop 9
	{
		while(j!=la[j])//begin while
		{
			laj=la[j];
			j2=(laj-1)*n;
			for (i=1;i<=n;i++)//begin loop 13
			{
				k2=j2+i;
				k1=j1+i;
				s=z[k2];
				z[k2]=z[k1];
				z[k1]=s;
			}//end loop 13
			la[j]=la[laj];
			la[laj]=laj;
		}//end while
		j1=j1+n;
	}//end loop 9

	if(progress)
	{
		progresscount++;
		SendMessage(hwndPB, PBM_STEPIT, 0, 0);
	}
}//end lineq

void CPhasorType::MmaDrive(HWND hwndParent)
{
	RECT rcClient; //client area of parent window
	int cyVScroll; //height of scroll bar arrow
	HWND hwndPB;   //handle of progress bar

	double pi,bk,rad[10][72],tht=0,htmtr,xincr,rad2[10][72],xx[1201],xy[1201],xz[1201],
		tx[1201],ty[1201],tz[1201],s1,s2,s3,s4,al[1201],cm,cp,px[1201],py[1201],pz[1201],
		wt[9],highmag,pt,pr[4],drivecurrent[4][9];
	int nw,nr,ll[10],lr[10],l[10],i,j,k,lcv,ntri,npnt,tntri=0,loadpt[9],np=0,nl=0,nf,j1,j2,j3,n1,
		n,ifp[11],m,mm,reftower[4], progressmax, p;
	Cmplx *z/*[295938]*/,volt[9],hold[164],u[1090],u1,c[1090], l1[14][9][9],
		field[4][9],*yy/*[8001]*/, multiplier, temp;
	
	z = new Cmplx[350001];//[295938];
	yy = new Cmplx[8001];

	InitCommonControls();
	GetClientRect(hwndParent, &rcClient);
	cyVScroll = GetSystemMetrics(SM_CYVSCROLL);
	hwndPB=CreateWindowEx(0,PROGRESS_CLASS, (LPSTR) NULL,
		WS_CHILD | WS_VISIBLE, rcClient.left,
		rcClient.bottom - cyVScroll,
		rcClient.right, cyVScroll,
		hwndParent, (HMENU) 0, AfxGetInstanceHandle(), NULL);

	pi=4*atan(1.);
	nr=nw=Towers;
	ll[1]=lr[1]=1;

	for(i=1;i<=nw;i++)//begin loop 10022   ***8***
	{
		//ntri=int(Height[i]*(1/VelocityFactor)/scale+5.)/10*2-1;
		//ntri = 2*(int((Height[i]-4.99)/10.0)+1)+1;
		ntri =(int((Height[i] + 9.999)/10.0)-1)*2+1;
		npnt=ntri*2+3;
		tntri=tntri+ntri;
		loadpt[i]=(ntri+1)/2+tntri-ntri;
		htmtr=Height[i]*(1/VelocityFactor[i])*300/Frequency/360;
		xincr=htmtr/(ntri+1);
		np=np+npnt;
		ll[i+1]=np+1;
		lr[i+1]=np-i+1;
		for(j=1;j<=npnt;j++)//begin 1005
		{
			px[np-npnt+j]=Spacing[i]*300/Frequency/360*sin(pi/180*Orientation[i]);
			py[np-npnt+j]=Spacing[i]*300/Frequency/360*cos(pi/180*Orientation[i]);
			pz[np-npnt+j]=htmtr-(j-1)*xincr;
		}//end 1005

		for(j=1;j<=ntri;j++)
		{
			if(j <= (1+ntri)/2)
			{
				//above ground
				rad[i][j]=((j-1.0)/((1.0+ntri)/2.0-1.0)*(FaceWidth[i]-TopFaceWidth[i])+TopFaceWidth[i])*0.01173476;
			}
			else
			{
				//below ground
				rad[i][j]=(FaceWidth[i]-( (j-(ntri+1.0)/2.0)/((1+ntri)/2.0-1.0)*(FaceWidth[i]-TopFaceWidth[i])))*0.01173476;
			}
			rad2[i][j]=rad[i][j]*rad[i][j];
		}
	}//end loop 10022

	progresscount=0;
	progressmax=65;
	// set range and increment of the progress bar. 
	SendMessage(hwndPB, PBM_SETRANGE, 0, MAKELPARAM(0,progressmax));
	SendMessage(hwndPB, PBM_SETSTEP, (WPARAM) 1, 0);

	nf=nw;
	for (i=1;i<=nw;i++)		//***8***
		volt[i]=Cmplx(100.);
	m=0;
	for(j=1;j<=nw;j++)
	{
		wt[j]=pz[ll[j]]-pz[ll[j]+1];
		NumberTriangles[j]=(loadpt[j]-m)*2-1;
		m=m+NumberTriangles[j];
	}

	//this is where we will loop through thirteen times
	for(p=1;p<14;p++)
	{
		//evaluate at +-30kHz
		bk=pi*(Frequency+((p-7)*0.005))/150;
		lr[nr+1]=2000;
		ll[nw+1]=2000;
		j1=1;
		j2=2;
		n1=0;
		for(j=1;j<=np;j++)//loop 2
		{
			if(ll[j1]==j)
			{
				j2--;
				l[j1]=j2;
				j1++;
			}
			else
			{
				n1++;
				j3=j-1;
				if(n1/2*2==n1)
					j2++;
				xx[n1]=.5*(px[j]+px[j3]);
				xy[n1]=.5*(py[j]+py[j3]);
				xz[n1]=.5*(pz[j]+pz[j3]);
				s1=px[j]-px[j3];
				s2=py[j]-py[j3];
				s3=pz[j]-pz[j3];
				s4=sqrt(s1*s1+s2*s2+s3*s3);
				tx[n1]=s1/s4;
				ty[n1]=s2/s4;
				tz[n1]=s3/s4;
				al[n1]=s4;
			}
		}//end loop 2
		l[j1]=j2;
		n=j2-2;

		Calz(n,n1,l,al,bk,lr,rad2,xx,xy,xz,tx,ty,tz,z, hwndPB);
		Lineq(n,z,hwndPB);
		//function extmat
		for (i=1;i<=nw;i++)
			for(j=1;j<=nw;j++)
				YMatrix[p][i][j]=z[tntri*(loadpt[i]-1)+loadpt[j]];
		//end function extmat
		if(p==7) //if carrier frequency
		{
			for(i=1;i<=nw;i++)
				for(j=1;j<=n;j++)
					yy[(i-1)*n+j]=z[(loadpt[i]-1)*n+j];
		}
		for (i=1;i<=nf;i++)
			for(j=1;j<=nf;j++)
				hold[(i-1)*nf+j]=YMatrix[p][i][j];
		Lineq(nf,hold, hwndPB);
		for (i=1;i<=nf;i++)
			for(j=1;j<=nf;j++)
				ZMatrix[p][i][j]=hold[(i-1)*nf+j];
		for (i=1;i<=n;i++)
			u[i]=0.;
		for (i=1;i<=nf;i++)//begin loop 44
		{
			j1=loadpt[i];
			/*v=volt[i];
			u[j1]=v;*/
			u[j1]=volt[i];
			ifp[i]=j1;
		}//end loop 44
		j3=j1=0;
		do
		{
			j1++;
			u1=0;
			j2=0;
			do
			{
				j2++;
				j3++;
				u1=u1+z[j3]*u[j2];
			}while(j2<n);
			c[j1]=u1;
		}while(j1<n);
		for(i=1;i<=n;i++)//begin loop 9
		{
			u1=c[i];
			cm=abs(u1);
			cp=0;
			if(cm!=0)
				cp=atan2(u1.getim(),u1.getre())*180/pi;
		}//end loop 9

		/******** DRIVE ******/
		//new definition of yy here!!!!!!!!!!!!!!!!
		//Cmplx yy[
		for(j=1;j<=nw;j++)
		{
			mm=0;
			for (k=1;k<=nw;k++)
			{
				lambda[p][k][j]=0.;
				for(lcv=1;lcv<=NumberTriangles[k];lcv++)
					lambda[p][k][j]=lambda[p][k][j]+z[(loadpt[j]-1)*n+mm+lcv]*wt[k];
				mm=mm+NumberTriangles[k];
			}	
		}
		/*m=0;
		for(j=1;j<=nw;j++)
		for(k=1;k<=NumberTriangles[j];k++)
		{
		m++;
		FieldRatio[j]=FieldRatio[j]+c[m]*wt[j]
		}*/
		for(j=1;j<=nw;j++)
			for(k=1;k<=nw;k++)
				hold[(j-1)*nw+k]=lambda[p][j][k];
		Lineq(nw,hold, hwndPB);
		for(j=1;j<=nw;j++)
			for (k=1;k<=nw;k++)
				l1[p][j][k]=hold[(j-1)*nw+k];
		for(j=1;j<=nw;j++)
			for(k=1;k<=nw;k++)
				TMatrix[p][j][k]=0;
		for(j=1;j<=nw;j++)
			for(k=1;k<=nw;k++)
				for(lcv=1;lcv<=nw;lcv++)
					TMatrix[p][k][j]=TMatrix[p][k][j]+lambda[p][k][lcv]*ZMatrix[p][lcv][j];
		for(j=1;j<=nw;j++)
			for(k=1;k<=nw;k++)
				hold[(j-1)*nw+k]=TMatrix[p][j][k];
		Lineq(nw,hold, hwndPB);
		for(j=1;j<=nw;j++)
			for(k=1;k<=nw;k++)
				HMatrix[p][j][k]=hold[(j-1)*nw+k];


		/***************************************************************

		This is the end of the 6-low, middle 6-high loop. Must make the matrices
		of demension 13 freqs x 4 tables
		*************************************************************/

	}
	/* This will calculate the field in rectangular form from the field 
	ratios entered in polar form. The entered values for field ratios are
	FieldRatio[Modes][Tower] and FieldPhase[Modes][Tower]. This section will
	create a complex variable field[Modes][Tower]. This section will also determine
	the reference tower for each mode and place it in reftower[Modes]*/
	BOOL done;
	for(j=1;j<=Modes;j++)
	{
		done=FALSE;
		reftower[j]=0;
		i=0;
		lcv=0;
		highmag=0.;
		for(k=1;k<=nw;k++)
		{
			field[j][k]=Cmplx(FieldRatio[j][k]*cos(FieldPhase[j][k]*pi/180),
				FieldRatio[j][k]*sin(FieldPhase[j][k]*pi/180));
			if((FieldRatio[j][k]>highmag)&&(!done))
			{
				highmag=FieldRatio[j][k];
				lcv=k;
			}
			if((FieldRatio[j][k]==1.)&&(FieldPhase[j][k]==0.)&&(!done))
			{
				reftower[j]=k;
				done=TRUE;
			}
		}
		if(!done)reftower[j]=lcv;
	}

	if(nw > 1)
	{
		//calculate detuned tower currents
		Cmplx DetunedDriveCurrent[9];
		Cmplx DetunedDriveImpedance[9];
		Cmplx DetunedDriveVoltage[9];
		Cmplx DetunedTower1CurrentSave[601];
		Cmplx temphold;
		double DetunedTowerPower[9];
		double d_pr;


		//calculate detuned tower current for tower 1 by making 2 the reference tower
		for(j=1;j<=nw;j++)
		{
			DetunedDriveCurrent[j].Setcomplex(0,0);
			for(k=1;k<=nw;k++)
				DetunedDriveCurrent[j]=DetunedDriveCurrent[j]+HMatrix[7][j][k]*(k==2 ? Cmplx(1,0) : Cmplx(0,0));
		}
		temphold = DetunedDriveCurrent[2];
		for(j=1;j<=nw;j++)
			DetunedDriveCurrent[j]=DetunedDriveCurrent[j]/temphold;
		pt=0.;
		for(j=1;j<=nw;j++)
		{
			DetunedDriveImpedance[j].Setcomplex(0,0);
			for(k=1;k<=nw;k++)
				DetunedDriveImpedance[j]=DetunedDriveImpedance[j]+DetunedDriveCurrent[k]/
				DetunedDriveCurrent[j]*ZMatrix[7][j][k]/2;
			DetunedTowerPower[j]=DetunedDriveImpedance[j].getre()*pow(abs(DetunedDriveCurrent[j]),2);
			pt=pt+DetunedTowerPower[j];
		}
		d_pr=SystemPower[1]/pt;
		for(j=1;j<=nw;j++)
		{
			DetunedTowerPower[j]=DetunedTowerPower[j]*d_pr;
			drivecurrent[1][j]=abs(DetunedDriveCurrent[j]*sqrt(d_pr));// DriveCurrent * Sqrt(pr) is the actual drive current
			/*  drivecurrent is the magnatude of the drive current */
		}
		for(j=1;j<=nw;j++)
			DetunedDriveCurrent[j]=drivecurrent[1][2]*DetunedDriveCurrent[j];

		for(j=1;j<=nw;j++)
			DetunedDriveVoltage[j]=DetunedDriveCurrent[j]*DetunedDriveImpedance[j]*sqrt(d_pr);
		for(j=1;j<=n;j++)
		{
			DetunedTowerCurrent[j].Setcomplex(0,0);
			DetunedTower1CurrentSave[j].Setcomplex(0,0);
		}
		for(j=1;j<=nw;j++)
		{
			mm=0;
			for(k=1;k<=nw;k++)
			{
				for(lcv=1;lcv<=NumberTriangles[k];lcv++)
				{
					DetunedTowerCurrent[lcv+mm]=DetunedTowerCurrent[lcv+mm]+yy[(j-1)*n+mm+lcv]*DetunedDriveVoltage[j]*2;
				}
				mm=mm+NumberTriangles[k];
			}
		}
		mm=0;
		multiplier.Setcomplex(abs(DetunedDriveCurrent[2]), atan2(DetunedDriveCurrent[2].getim(), DetunedDriveCurrent[2].getre())*180/pi);
		multiplier = DetunedTowerCurrent[(NumberTriangles[2]+1)/2+NumberTriangles[1]] / multiplier;
		for(j=1;j<=nw;j++)
		{
			for(lcv=1;lcv<=NumberTriangles[j];lcv++)
			{
				DetunedTowerCurrent[lcv+mm] = DetunedTowerCurrent[lcv+mm] / multiplier;
				temp.setre(sqrt(DetunedTowerCurrent[lcv+mm].getre()*DetunedTowerCurrent[lcv+mm].getre()+DetunedTowerCurrent[lcv+mm].getim()*DetunedTowerCurrent[lcv+mm].getim()));
				DetunedTowerCurrent[lcv+mm].setim(atan2(DetunedTowerCurrent[lcv+mm].getim(), DetunedTowerCurrent[lcv+mm].getre())*180/pi);
				DetunedTowerCurrent[lcv+mm].setre(temp.getre());
	
				//save off info for tower 1
				if(j==1)
				{
					DetunedTower1CurrentSave[lcv+mm] = DetunedTowerCurrent[lcv+mm];
				}
			}
			mm=mm+NumberTriangles[j];
		}

		//now make tower 1 the reference and calculate detuned values for all other towers
		for(j=0;j<9;j++)
		{
			DetunedDriveCurrent[j] = 0.0;
			DetunedDriveImpedance[j] = 0.0;
			DetunedDriveVoltage[j] = 0.0;
		}

		for(j=1;j<=nw;j++)
		{
			DetunedDriveCurrent[j] = 0.0;
			for(k=1;k<=nw;k++)
				DetunedDriveCurrent[j]=DetunedDriveCurrent[j]+HMatrix[7][j][k]*(k==1 ? Cmplx(1,0) : Cmplx(0,0));
		}
		temphold = DetunedDriveCurrent[1];
		for(j=1;j<=nw;j++)
			DetunedDriveCurrent[j]=DetunedDriveCurrent[j]/temphold;
		pt=0.;
		for(j=1;j<=nw;j++)
		{
			DetunedDriveImpedance[j]=0.;
			for(k=1;k<=nw;k++)
				DetunedDriveImpedance[j]=DetunedDriveImpedance[j]+DetunedDriveCurrent[k]/
				DetunedDriveCurrent[j]*ZMatrix[7][j][k]/2;
			DetunedTowerPower[j]=DetunedDriveImpedance[j].getre()*pow(abs(DetunedDriveCurrent[j]),2);
			pt=pt+DetunedTowerPower[j];
		}
		d_pr=SystemPower[1]/pt;
		for(j=1;j<=nw;j++)
		{
			DetunedTowerPower[j]=DetunedTowerPower[j]*d_pr;
			drivecurrent[1][j]=abs(DetunedDriveCurrent[j]*sqrt(d_pr));// DriveCurrent * Sqrt(pr) is the actual drive current
			/*  drivecurrent is the magnatude of the drive current */
		}
		for(j=1;j<=nw;j++)
			DetunedDriveCurrent[j]=drivecurrent[1][1]*DetunedDriveCurrent[j];

		for(j=1;j<=nw;j++)
			DetunedDriveVoltage[j]=DetunedDriveCurrent[j]*DetunedDriveImpedance[j]*sqrt(d_pr);
		for(j=1;j<=n;j++)
		{
			DetunedTowerCurrent[j]=0.;
		}
		for(j=1;j<=nw;j++)
		{
			mm=0;
			for(k=1;k<=nw;k++)
			{
				for(lcv=1;lcv<=NumberTriangles[k];lcv++)
				{
					DetunedTowerCurrent[lcv+mm]=DetunedTowerCurrent[lcv+mm]+yy[(j-1)*n+mm+lcv]*DetunedDriveVoltage[j]*2;
				}
				mm=mm+NumberTriangles[k];
			}
		}
		mm=0;
		multiplier.Setcomplex(abs(DetunedDriveCurrent[1]), atan2(DetunedDriveCurrent[1].getim(), DetunedDriveCurrent[1].getre())*180/pi);
		multiplier = DetunedTowerCurrent[(NumberTriangles[1]+1)/2] / multiplier;
		for(j=1;j<=nw;j++)
		{
			for(lcv=1;lcv<=NumberTriangles[j];lcv++)
			{
				DetunedTowerCurrent[lcv+mm] = DetunedTowerCurrent[lcv+mm] / multiplier;
				temp.setre(sqrt(DetunedTowerCurrent[lcv+mm].getre()*DetunedTowerCurrent[lcv+mm].getre()+DetunedTowerCurrent[lcv+mm].getim()*DetunedTowerCurrent[lcv+mm].getim()));
				DetunedTowerCurrent[lcv+mm].setim(atan2(DetunedTowerCurrent[lcv+mm].getim(), DetunedTowerCurrent[lcv+mm].getre())*180/pi);
				DetunedTowerCurrent[lcv+mm].setre(temp.getre());
			}
			mm=mm+NumberTriangles[j];
		}

		//copy the saved values for detuned tower 1 back into the right variable
		for(lcv=1;lcv<=NumberTriangles[1];lcv++)
			DetunedTowerCurrent[lcv] = DetunedTower1CurrentSave[lcv];

	} //end nw>1


	//calculate tower currents
	for(p=1;p<=Modes;p++)
	{
		for(j=1;j<=nw;j++)
		{
			DriveCurrent[p][j]=0.;
			for(k=1;k<=nw;k++)
				DriveCurrent[p][j]=DriveCurrent[p][j]+HMatrix[7][j][k]*field[p][k];
		}
	}
	for(p=1;p<=Modes;p++)
	{
		hold[nw+1]=DriveCurrent[p][reftower[p]];
		for(j=1;j<=nw;j++)
			DriveCurrent[p][j]=DriveCurrent[p][j]/hold[nw+1];
		pt=0.;
		for(j=1;j<=nw;j++)
		{
			DriveImpedance[p][j]=0.;
			for(k=1;k<=nw;k++)
				DriveImpedance[p][j]=DriveImpedance[p][j]+DriveCurrent[p][k]/
				DriveCurrent[p][j]*ZMatrix[7][j][k]/2;
			TowerPower[p][j]=DriveImpedance[p][j].getre()*pow(abs(DriveCurrent[p][j]),2);
			pt=pt+TowerPower[p][j];
		}//end loop 45
		pr[p]=SystemPower[p]/pt;
		for(j=1;j<=nw;j++)
		{
			TowerPower[p][j]=TowerPower[p][j]*pr[p];
			drivecurrent[p][j]=abs(DriveCurrent[p][j]*sqrt(pr[p]));// DriveCurrent * Sqrt(pr) is the actual drive current
			/*  drivecurrent is the magnatude of the drive current */
		}
		for(j=1;j<=nw;j++)
			DriveCurrent[p][j]=drivecurrent[p][reftower[p]]*DriveCurrent[p][j];

		for(j=1;j<=nw;j++)
			DriveVoltage[p][j]=DriveCurrent[p][j]*DriveImpedance[p][j]*sqrt(pr[p]);
		for(j=1;j<=n;j++)
			TowerCurrent[p][j]=0.;
		for(j=1;j<=nw;j++)
		{
			mm=0;
			for(k=1;k<=nw;k++)
			{
				for(lcv=1;lcv<=NumberTriangles[k];lcv++)
				{
					TowerCurrent[p][lcv+mm]=TowerCurrent[p][lcv+mm]+yy[(j-1)*n+mm+lcv]*DriveVoltage[p][j]*2;
				}
				mm=mm+NumberTriangles[k];
			}
		}
		mm=0;
		multiplier.Setcomplex(abs(DriveCurrent[p][reftower[p]]), atan2(DriveCurrent[p][reftower[p]].getim(), DriveCurrent[p][reftower[p]].getre())*180/pi);
		for(j=1;j<reftower[p];j++)
		{
			mm += NumberTriangles[j];
		}
		multiplier = TowerCurrent[p][(NumberTriangles[reftower[p]]+1)/2+mm] / multiplier;

		mm=0;
		for(j=1;j<=nw;j++)
		{
			for(lcv=1;lcv<=NumberTriangles[j];lcv++)
			{
				PrintedTowerCurrent[p][lcv+mm] = TowerCurrent[p][lcv+mm] / multiplier;
				temp.setre(sqrt(PrintedTowerCurrent[p][lcv+mm].getre()*PrintedTowerCurrent[p][lcv+mm].getre()+PrintedTowerCurrent[p][lcv+mm].getim()*PrintedTowerCurrent[p][lcv+mm].getim()));
				PrintedTowerCurrent[p][lcv+mm].setim(atan2(PrintedTowerCurrent[p][lcv+mm].getim(), PrintedTowerCurrent[p][lcv+mm].getre())*180/pi);
				PrintedTowerCurrent[p][lcv+mm].setre(temp.getre());
			}
			mm=mm+NumberTriangles[j];
		}
	}
	DestroyWindow(hwndPB);

	delete[] z;
	delete[] yy;
}//end mmadrive

void CPhasorType::Calz(int n,int n1,int l[],double al[],/*double t[],
					   double tp[],*/double bk,int lr[],double rad2[10][72],
					   double xx[],double xy[],double xz[],double tx[],
					   double ty[],double tz[],Cmplx z[], HWND hwndPB)
{
	int j1=1,j2=-2,j,j3,j4,j5,j6,j7,j8,j9,k4,k5,k6,k7,n9=0,
		n2=1,n3=-2,n0=1,ns,kk,n4,nf,n5,n6,n7,n8,k1,js,jf,k;
	Cmplx u(0.,1.),u1,u2,u3,u4,u5,u6,*psi/*[1201]*/;
	double pi,eta=376.7307,c1,c2,s1,s2,s3,s4,bk2,bk3,aa,r2,r,rt,rt2,rh,
		alp,ar,ai1,ai2,ai3,ai4,ba,ba2,ar2,ar3,zr,zr2,zr3,zr4,
		h1,a0,a1,a2,a3,a4,*dc/*[1201]*/,t[2401]/*[601]*/,tp[2401]/*[601]*/;
	
	psi = new Cmplx[1440001];
	dc = (double*)malloc(1440001 * sizeof(double));

	pi = 4*atan(1.);
	c1 = .125/pi;
	c2 = 2.*c1;
	for (j=1;j<=n;j++)//begin loop 1
	{
		if(l[j1]==j)
		{
			j2=j2+2;
			j1++;
		}
		j3=(j-1)*4;
		j4=j3+1;
		j5=j4+1;
		j6=j5+1;
		j7=j6+1;
		k4=j2+1;
		k5=k4+1;
		k6=k5+1;
		k7=k6+1;
		s1=al[k4]+al[k5];
		s2=al[k6]+al[k7];
		t[j4]=al[k4]*.5*al[k4]/s1;
		t[j5]=al[k5]*(al[k4]+.5*al[k5])/s1;
		t[j6]=al[k6]*(al[k7]+.5*al[k6])/s2;
		t[j7]=al[k7]*.5*al[k7]/s2;
		tp[j4]=al[k4]/s1;
		tp[j5]=al[k5]/s1;
		tp[j6]=-al[k6]/s2;
		tp[j7]=-al[k7]/s2;
		j2=j2+2;
	}//end loop 1
	u3=u*bk*eta;
	u4=-1*u/bk*eta;
	bk2=bk*bk/2;
	bk3=bk2*bk/3;

	int tri_ctr = 1;
	int twr_ctr = 1;
	for (ns=1;ns<=n;ns++)//begin loop 10
	{
		if (ns==l[n2])
		{
			kk=1;
			n3=n3+2;
			n2++;
		}
		else
		{
			kk=3;
			for (nf=1;nf<=n1;nf++)//begin loop 14
			{
				n4=nf+n1;
				n5=n4+n1;
				n6=n5+n1;
				dc[nf]=dc[n5];
				dc[n4]=dc[n6];
				psi[nf]=psi[n5];
				psi[n4]=psi[n6];
			}//end loop 14
		}

		if(n3+1==lr[n0])
		{
			if(n0 > 1) //don't reset for the first tower since it was reset above
			{
				tri_ctr=1;
				twr_ctr++;
			}
			n0++;
		}

		aa=rad2[twr_ctr][tri_ctr];
		tri_ctr++;

		for (k=kk;k<5;k++)//begin loop 15
		{
			n7=n3+k;
			k1=(k-1)*n1;
			for (nf=1;nf<=n1;nf++)//begin loop 16
			{
				n8=nf+k1;
				s1=xx[n7]-xx[nf];
				s2=xy[n7]-xy[nf];
				s3=xz[n7]-xz[nf];
				r2=s1*s1+s2*s2+s3*s3+aa;
				r=sqrt(r2);
				rt=fabs(s1*tx[n7]+s2*ty[n7]+s3*tz[n7]);
				rt2=rt*rt;
				rh=r2-rt2;
				alp=.5*al[n7];
				ar=alp/r;
				s1=bk*r;
				u2=cos(s1)-u*sin(s1);
				if (ar>.1)
				{
					u2=u2*c1/alp;
					s1=rt-alp;
					s2=rt+alp;
					s3=sqrt(s1*s1+rh);
					s4=sqrt(s2*s2+rh);
					if (s1>0)
						ai1=log((s2+s4)*(-s1+s3)/rh);
					else
						ai1=log((s2+s4)/(s1+s3));
					ai2=al[n7];
					ai3=(s2*s4-s1*s3+rh*ai1)/2;
					ai4=ai2*(rh+alp*alp/3+rt2);
					s3=ai1*r;
					s1=ai1-bk2*(ai3-r*(2*ai2-s3));
					s2=-bk*(ai2-s3)+bk3*(ai4-3*ai3*r+r2*(3*ai2-s3));
				}
				else //label 22
				{
					u2=u2*c2/r;
					ba=bk*alp;
					ba2=ba*ba;
					ar2=ar*ar;
					ar3=ar2*ar;
					zr=rt/r;
					zr2=zr*zr;
					zr3=zr2*zr;
					zr4=zr3*zr;
					h1=(3-30*zr2+35*zr4)*ar3/40;
					a1=ar*(-1+3*zr2)/6+h1;
					a0=1+ar*a1;
					a2=-zr2/6-ar2*(1-12*zr2+15*zr4)/40;
					a3=ar*(3*zr2-5*zr4)/60;
					a4=zr4/120;
					s1=a0+ba2*(a2+ba2*a4);
					s2=ba*(a1+ba2*a3);
				}
				psi[n8]=u2*(s1+u*s2);
				dc[n8]=tx[nf]*tx[n7]+ty[nf]*ty[n7]+tz[nf]*tz[n7];
			}//end loop 16
		}//end loop 15
		n3=n3+2;
		j3=(ns-1)*4;
		j7=-2;
		j9=1;
		for (nf=1;nf<=n;nf++) //begin loop 25
		{
			j1=(nf-1)*4;
			if (l[j9]-nf==0)
			{
				j9++;
				j7=j7+2;
			}
			n9++;
			u5=0;
			u6=0;
			j5=0;
			for (js=1;js<5;js++)//begin loop 23
			{
				j4=j3+js;
				j8=j5+j7;
				for (jf=1;jf<5;jf++)//begin loop 24
				{
					j6=j8+jf;
					j2=j1+jf;
					u5=t[j2]*t[j4]*dc[j6]*psi[j6]+u5;
					u6=tp[j2]*tp[j4]*psi[j6]+u6;
				}
				j5=j5+n1;
			}//end loop 23
			z[n9]=u5*u3+u6*u4;
			j7=j7+2;
		}//end loop 25
	}//end loop 10

	progresscount++;
	SendMessage(hwndPB, PBM_STEPIT, 0, 0);

	free(dc);
	delete [] psi;
}//end calz


void CPhasorType::TLine()
{
	/*  This part of the program calculates the Phase Shifts associated with
		the different transmission lines    */
for(int p=1;p<=Modes;p++)
for(int i=1;i<=Towers;i++)
	TlinePhase[p][i]=-TlineLength[p][i]/(984/Frequency)*36000/TlineVelocity[p][i];
}

void CPhasorType::PushUnrealized(double cap, double ind, double current,double voltage)
{
    UnrealizedParts[CurrentPart].cap=cap;
    UnrealizedParts[CurrentPart].ind=ind;
    UnrealizedParts[CurrentPart].current=current;
    UnrealizedParts[CurrentPart].voltage=voltage;
}

void CPhasorType::Push(int index, BOOL towercoil,BOOL exclude)
{
	PartsList[CurrentPart]=index;
    if(towercoil)
        towercoilFlags[CurrentPart]=TRUE;
	if(exclude)
		ExcludePart[CurrentPart]=TRUE;
	CurrentPart++;
}

void CPhasorType::Pop()
{
	CurrentPart--;
	PartsList[CurrentPart]=-1;
    towercoilFlags[CurrentPart]=FALSE;
    UnrealizedParts[CurrentPart].cap=-1;
    UnrealizedParts[CurrentPart].ind=-1;
    UnrealizedParts[CurrentPart].current=-1;
    UnrealizedParts[CurrentPart].voltage=-1;
	ExcludePart[CurrentPart]=FALSE;
}

int CPhasorType::Top()
{
	return(PartsList[CurrentPart-1]);
}

int CPhasorType::getDatabase() // this function returns kintronics/Harris, phasetek, or Lba
{
	return(m_CoilDBase);
}

double CPhasorType::getSafetyCurrent()
{
		return(sqrt(1.5)*sqrt(1.0/(1.0-m_ImpedVariation/100.0)));
}

double CPhasorType::getSafetyVoltage()
{
	return(sqrt(2.0)*(1+m_PosModulation/100.0)*(1.0/0.6)*(1.0+m_Safety/100.0));
}

void CPhasorType::FileBuild()
{
int i,j,k,l,m,n,f; //f is the file pointer
double inc;
Cmplx tempimp;

//calculate tline lengths after adjustment
double tlinelen[4][9];

if(HARRIS)
{
	for(i=1;i<=Modes;i++)
	{
		for(j=1;j<=Towers;j++)
		{
			if(TowerPower[i][j] > 0) //add adjustment
			{
				tlinelen[i][j] = TlineLength[i][j] + (TLineAdjustment[i]/360)*(984/Frequency);
			}
			else //subtract adjustment
				tlinelen[i][j] = TlineLength[i][j] - (TLineAdjustment[i]/360)*(984/Frequency);
		}
	}
	//end adjustment of tline lengths
}
	
	for(i=0;i<=3;i++)
		for(j=0;j<=349;j++)
				WCAP[i][j][0]=0;

	for(i=1;i<=Modes;i++)
	{
		f=0;
		if(SingleTower[i])//do single tower
		{
			sprintf_s(WCAP[i][f],"%1.4f %1.3f 3",Frequency-0.005*(1+AnalysisFrequency),0.005*(1+AnalysisFrequency));f++;
			for(j=1;j<=Towers;j++)
			{
				if(FieldRatio[i][j]!=0)
				{
					sprintf_s(WCAP[i][f],"TL 50. 10 %d 100. 1.",j*100+50);f++;
					sprintf_s(WCAP[i][f],"TL 50.0 %d %d %1.4f %1.4f",j*100+50,j*100+75,
						TlineVelocity[i][j],HARRIS?tlinelen[i][j]:TlineLength[i][j]);f++;
				}
			}
			for(j=1;j<=Towers;j++)
			{
				if(FieldRatio[i][j]==0)
				{
					sprintf_s(WCAP[i][f],"R %1.8f %d 0 %1.8f",-DriveImpedance[i][j].getre(),
						j,-DriveImpedance[i][j].getim());f++;
				}
				else
				{
					if(ACUCap[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][1],j*100+75,j*100+77);f++;
					}
					else if(ACUInd[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][1],j*100+75,j*100+77);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][1],j*100+75,j*100+76);f++;
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][1],j*100+76,j*100+77);f++;
					}
					if(ACUCap[i][j][2]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d 0",ACUInd[i][j][2],j*100+77);f++;
					}
					else if(ACUInd[i][j][2]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d 0",ACUCap[i][j][2],j*100+77);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][2],j*100+77,j*100+78);f++;
						sprintf_s(WCAP[i][f],"C %1.8f %d 0",ACUCap[i][j][2],j*100+78);f++;
					}
					if(ACUCap[i][j][3]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][3],j*100+77,j);f++;
					}
					else if(ACUInd[i][j][3]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][3],j*100+77,j);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][3],j*100+77,j*100+79);f++;
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][3],j*100+79,j);f++;
					}
				}
			}
		}//end do single tower
		else //do normal tower array
		{
			sprintf_s(WCAP[i][f],"%1.4f %1.3f 3",Frequency-0.005*(1+AnalysisFrequency),0.005*(1+AnalysisFrequency));f++;
			sprintf_s(WCAP[i][f],"TL 50. 10 11 100. 1.");f++;
			for(j=1;j<=Towers;j++)
			{
				if(FieldRatio[i][j]!=0)
				{
					sprintf_s(WCAP[i][f],"TL 50.0 %d %d %1.4f %1.4f",j*100+50,j*100+75,
						TlineVelocity[i][j],HARRIS?tlinelen[i][j]:TlineLength[i][j]);f++;
				}
			}
			for(j=1;j<=Towers;j++)
			{
				if(FieldRatio[i][j]==0)
				{
					sprintf_s(WCAP[i][f],"R %1.8f %d 0 %1.8f",-DriveImpedance[i][j].getre(),
						j,-DriveImpedance[i][j].getim());f++;
				}
			}
			if(CPTeeCap[i][1]==0)
			{
				sprintf_s(WCAP[i][f],"L %1.8f 11 13",CPTeeInd[i][1]);f++;
			}
			else if(CPTeeInd[i][1]==0)
			{
				sprintf_s(WCAP[i][f],"C %1.8f 11 13",CPTeeCap[i][1]);f++;
			}
			else
			{
				sprintf_s(WCAP[i][f],"C %1.8f 11 12",CPTeeCap[i][1]);f++;
				sprintf_s(WCAP[i][f],"L %1.8f 12 13",CPTeeInd[i][1]);f++;
			}
			if(CPTeeCap[i][2]==0)
			{
				sprintf_s(WCAP[i][f],"L %1.8f 13 0",CPTeeInd[i][2]);f++;
			}
			else if(CPTeeInd[i][2]==0)
			{
				sprintf_s(WCAP[i][f],"C %1.8f 13 0",CPTeeCap[i][2]);f++;
			}
			else
			{
				sprintf_s(WCAP[i][f],"L %1.8f 13 14",CPTeeInd[i][2]);f++;
				sprintf_s(WCAP[i][f],"C %1.8f 14 0",CPTeeCap[i][2]);f++;
			}
			if(CPTeeCap[i][3]==0)
			{
				sprintf_s(WCAP[i][f],"L %1.8f 13 100",CPTeeInd[i][3]);f++;
			}
			else if(CPTeeInd[i][3]==0)
			{
				sprintf_s(WCAP[i][f],"C %1.8f 13 100",CPTeeCap[i][3]);f++;
			}
			else
			{
				sprintf_s(WCAP[i][f],"L %1.8f 13 15",CPTeeInd[i][3]);f++;
				sprintf_s(WCAP[i][f],"C %1.8f 15 100",CPTeeCap[i][3]);f++;
			}
			for(j=1;j<=Towers;j++)
			{
				if(FieldRatio[i][j]==0)
					continue;
				if(PDType[i][j]=="Shunt" || (HARRIS && PDType[i][j]=="None"))
				{
					if(hipower[i]==j)
					{
						if(PDType[i][j]!="None")
						{
							sprintf_s(WCAP[i][f],"L %d 100 0",uh[i]);f++;
						}
					}
					else
					{
						sprintf_s(WCAP[i][f],"L %1.8f 100 %d",uhtop[i][j],j*100+1);f++;
						sprintf_s(WCAP[i][f],"L %1.8f %d 0",uhbottom[i][j],j*100+1);f++;
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",-uhmutual[i][j],j*100+1,j*100+25);f++;//removed negative sign in front of uhmutual
					}
					if(PShifter[i][j]==0)//do zero degree phase shifter
					{
						if(PSCap[i][j][1]==0)
						{
							if(hipower[i]==j)
							{
								sprintf_s(WCAP[i][f],"R .001 100 %d",j*100+50);f++;
							}
							else
							{
								sprintf_s(WCAP[i][f],"R .001 %d %d",j*100+25,j*100+50);f++;
							}
						}
						else
						{
							if(hipower[i]==j)
							{
								sprintf_s(WCAP[i][f],"L %1.8f 100 %d",PSInd[i][j][1],j*100+26);f++;
								sprintf_s(WCAP[i][f],"C %1.8f %d %d",PSCap[i][j][1],j*100+26,j*100+50);f++;
							}
							else
							{
								sprintf_s(WCAP[i][f],"L %1.8f %d %d",PSInd[i][j][1],j*100+25,j*100+26);f++;
								sprintf_s(WCAP[i][f],"C %1.8f %d %d",PSCap[i][j][1],j*100+26,j*100+50);f++;
							}
						}
					}
					else//do tee phase shifter
					{
						//in leg
						if(hipower[i]==j)
						{
							if(PSCap[i][j][1]==0)
							{
								sprintf_s(WCAP[i][f],"L %1.8f 100 %d",PSInd[i][j][1],j*100+27);f++;
							}
							else if(PSInd[i][j][1]==0)
							{
								sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PSCap[i][j][1],j*100+27);f++;
							}
							else
							{
								sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PSCap[i][j][1],j*100+26);f++;
								sprintf_s(WCAP[i][f],"L %1.8f %d %d",PSInd[i][j][1],j*100+26,j*100+27);f++;
							}
						}
						else
						{
							if(PSCap[i][j][1]==0)
							{
								sprintf_s(WCAP[i][f],"L %1.8f %d %d",PSInd[i][j][1],j*100+25,j*100+27);f++;
							}
							else if(PSInd[i][j][1]==0)
							{
								sprintf_s(WCAP[i][f],"C %1.8f %d %d",PSCap[i][j][1],j*100+25,j*100+27);f++;
							}
							else
							{
								sprintf_s(WCAP[i][f],"C %1.8f %d %d",PSCap[i][j][1],j*100+25,j*100+26);f++;
								sprintf_s(WCAP[i][f],"L %1.8f %d %d",PSInd[i][j][1],j*100+26,j*100+27);f++;
							}
						}
						//shunt leg
						if(PSCap[i][j][2]==0)
						{
							sprintf_s(WCAP[i][f],"L %1.8f %d 0", PSInd[i][j][2],j*100+27);f++;
						}
						else if(PSInd[i][j][2]==0)
						{
							sprintf_s(WCAP[i][f],"C %1.8f %d 0", PSCap[i][j][2],j*100+27);f++;
						}
						else
						{
							sprintf_s(WCAP[i][f],"L %1.8f %d %d", PSInd[i][j][2],j*100+27,j*100+28);f++;
							sprintf_s(WCAP[i][f],"C %1.8f %d 0", PSCap[i][j][2],j*100+28);f++;
						}
						//out leg
						if(PSCap[i][j][3]==0)
						{
							sprintf_s(WCAP[i][f],"L %1.8f %d %d", PSInd[i][j][3],j*100+27,j*100+50);f++;
						}
						else if(PSInd[i][j][3]==0)
						{
							sprintf_s(WCAP[i][f],"C %1.8f %d %d", PSCap[i][j][3],j*100+27,j*100+50);f++;
						}
						else
						{
							sprintf_s(WCAP[i][f],"L %1.8f %d %d", PSInd[i][j][3],j*100+27,j*100+29);f++;
							sprintf_s(WCAP[i][f],"C %1.8f %d %d", PSCap[i][j][3],j*100+29,j*100+50);f++;
						}
					}
				}
				else if(PDType[i][j]=="Tee")
				{
					if(PDCap[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f 100 %d",PDInd[i][j][1],j*100+27);f++;
					}
					else if(PDInd[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PDCap[i][j][1],j*100+27);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PDCap[i][j][1],j*100+26);f++;
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][1],j*100+26,j*100+27);f++;
					}
					if(PDCap[i][j][2]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d 0",PDInd[i][j][2],j*100+27);f++;
					}
					else if(PDInd[i][j][2]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d 0",PDCap[i][j][2],j*100+27);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][2],j*100+27,j*100+28);f++;
						sprintf_s(WCAP[i][f],"C %1.8f %d 0",PDCap[i][j][2],j*100+28);f++;
					}
					if(PDCap[i][j][3]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][3],j*100+27,j*100+50);f++;
					}
					else if(PDInd[i][j][3]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",PDCap[i][j][3],j*100+27,j*100+50);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][3],j*100+27,j*100+29);f++;
						sprintf_s(WCAP[i][f],"C %1.8f %d %d",PDCap[i][j][3],j*100+29,j*100+50);f++;
					}
				}
				else // do PI
				{
					if(PDCap[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f 100 %d",PDInd[i][j][1],j*100+50);f++;
					}
					else if(PDInd[i][j][1]==0)
					{
						sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PDCap[i][j][1],j*100+50);f++;
					}
					else
					{
						sprintf_s(WCAP[i][f],"C %1.8f 100 %d",PDCap[i][j][1],j*100+26);f++;
						sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][1],j*100+26,j*100+50);f++;
					}
					if(PDCap[i][j][2]==0)
					{
						sprintf_s(WCAP[i][f],"L %1.8f %d 0",PDInd[i][j][2],j*100+50);f++;
					}
					else
					{
						double rtest=PDInd[i][j][2]*8*atan(1.)*Frequency-1/(PDCap[i][j][2]*8*atan(1.)*Frequency);
						if(fabs(rtest-PDReactance[i][j][2])<0.01)
						{
							if(PDInd[i][j][2]==0)
							{
								sprintf_s(WCAP[i][f],"C %1.8f %d 0",PDCap[i][j][2],j*100+50);f++;
							}
							else
							{
								sprintf_s(WCAP[i][f],"L %1.8f %d %d",PDInd[i][j][2],j*100+50,j*100+29);f++;
								sprintf_s(WCAP[i][f],"C %1.8f %d 0",PDCap[i][j][2],j*100+29);f++;
							}
						}
						else
						{
							sprintf_s(WCAP[i][f],"L %1.8f %d 0",PDInd[i][j][2],j*100+50);f++;
							sprintf_s(WCAP[i][f],"C %1.8f %d 0",PDCap[i][j][2],j*100+50);f++;
						}
					}
				}
				//do acu
				if(ACUCap[i][j][1]==0)
				{
					sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][1],j*100+75,j*100+77);f++;
				}
				else if(ACUInd[i][j][1]==0)
				{
					sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][1],j*100+75,j*100+77);f++;
				}
				else
				{
					sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][1],j*100+75,j*100+76);f++;
					sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][1],j*100+76,j*100+77);f++;
				}
				if(ACUCap[i][j][2]==0)
				{
					sprintf_s(WCAP[i][f],"L %1.8f %d 0",ACUInd[i][j][2],j*100+77);f++;
				}
				else if(ACUInd[i][j][2]==0)
				{
					sprintf_s(WCAP[i][f],"C %1.8f %d 0",ACUCap[i][j][2],j*100+77);f++;
				}
				else
				{
					sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][2],j*100+77,j*100+78);f++;
					sprintf_s(WCAP[i][f],"C %1.8f %d 0",ACUCap[i][j][2],j*100+78);f++;
				}
				if(ACUCap[i][j][3]==0)
				{
					sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][3],j*100+77,j);f++;
				}
				else if(ACUInd[i][j][3]==0)
				{
					sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][3],j*100+77,j);f++;
				}
				else
				{
					sprintf_s(WCAP[i][f],"L %1.8f %d %d",ACUInd[i][j][3],j*100+77,j*100+79);f++;
					sprintf_s(WCAP[i][f],"C %1.8f %d %d",ACUCap[i][j][3],j*100+79,j);f++;
				}
			}//end loop for towers
		}//end normal tower array
		sprintf_s(WCAP[i][f],"I %1.8f 0 10",sqrt(SystemPower[i]/50));f++;
		l=0;
		for(j=0;j<Towers;j++)
		{
			for(k=j+1;k<=Towers;k++)
			{
				l++;
				sprintf_s(WCAP[i][f],"TB %d %d %d",l,j,k);f++;
			}
		}
		sprintf_s(WCAP[i][f],"EX");f++;
		sprintf_s(WCAP[i][f],"13 %d",l);f++;
		for(j=0;j<Towers;j++)
		{
			for(k=j+1;k<=Towers;k++)
			{
				for(m=-6;m<=6;m++)//frequency
				{
					//set increment to frequencies so we eliminate
					//any divide by zero possibility during interpolation.
					if(m == -6)
						inc = -0.00000001;
					else if (m == 6)
						inc = 0.00000001;
					else
						inc = 0.0;
					if(j==0)
					{
						tempimp.Setcomplex(0,0);
						for(n=1;n<=Towers;n++)
						{
							tempimp=tempimp+YMatrix[m+7][k][n];
						}
						tempimp=Cmplx(1,0)/tempimp;
						sprintf_s(WCAP[i][f],"%1.8f %1.8f %1.8f",tempimp.getre()/2,tempimp.getim()/2,(Frequency+m*0.005)+inc);f++;
					}
					else
					{
						tempimp=-1*Cmplx(1,0)/YMatrix[m+7][j][k];
						sprintf_s(WCAP[i][f],"%1.8f %1.8f %1.8f",tempimp.getre()/2,tempimp.getim()/2,(Frequency+m*0.005)+inc);f++;
					}
				}
			}
		}
	}//end loop for modes
}

void CPhasorType::RunWCAP()
{
int f=0,i,j,nb,ib,node,ic,ii,k,nnn,q,iii,iiii,jjj;
int ie,nfreq,from[300],to[300],nf,ntable,kkkk,tabn;//,progressmax;
float Pi=float(4*atan(1.0)),table[61][21][4],cvrf,crfm,attt,alfax,bx,aaa;
float omega,freq[4],inc,val[300],vel[300],feet[300];
double a,b,c,d,e,rrr,xxx;
Cmplx z[22501],cur[300],yy,y11,y12,imped[61];
char inkey[30];
Cmplx NodeVoltage[4][300];//modes,frequencies,nodes
Cmplx TowerVoltage[4][4][9],gamma;
int order[300];//modes and nodenumbers
int no[300];
int nodes[300][3],ifcnt;

//RECT rcClient; //client area of parent window
//int cyVScroll; //height of scroll bar arrow
//HWND hwndPB;   //handle of progress bar

/*	InitCommonControls();
	GetClientRect(hwndParent, &rcClient);
	cyVScroll = GetSystemMetrics(SM_CYVSCROLL);
	hwndPB=CreateWindowEx(0,PROGRESS_CLASS, (LPSTR) NULL,
		WS_CHILD | WS_VISIBLE, rcClient.left,
		rcClient.bottom - cyVScroll,
		rcClient.right, cyVScroll,
		hwndParent, (HMENU) 0, AfxGetInstanceHandle(), NULL);

	progressmax=3*Modes*(j-3);//*node;
	// set range and increment of the progress bar. 
	SendMessage(hwndPB, PBM_SETRANGE, 0, MAKELPARAM(0,progressmax));
	SendMessage(hwndPB, PBM_SETSTEP, (WPARAM) 1, 0);
*/
	
	for(i=1;i<=Modes;i++)
	{
		node=0;
		f=0;
		ie=1;
		nb=0;

		sscanf_s(WCAP[i][f],"%f %f %d",&freq[1],&inc,&nfreq);f++;
		for(j=2;j<=nfreq;j++)
			freq[j]=freq[1]+(j-1)*inc;
		sscanf_s(WCAP[i][f],"%s",inkey, 30);
		while(inkey[0]!='E' && inkey[1] != 'X')
		{
			nb++;
			ie++;
			if(inkey[0]=='L' || inkey[0]=='C' || inkey[1]=='B' || inkey[0]=='I') //read in inductor/cap/tbl
				sscanf_s(WCAP[i][f],"%s %f %d %d",inkey,30,&val[nb],&from[nb],&to[nb]);
			else if(inkey[0]=='R')//read resistor
				sscanf_s(WCAP[i][f],"%s %f %d %d %f",inkey,30, &val[nb],&from[nb],&to[nb],&vel[nb]);
			else if(inkey[1]=='L') //read tline
				sscanf_s(WCAP[i][f],"%s %f %d %d %f %f",inkey,30,&val[nb],&from[nb],&to[nb],&vel[nb],&feet[nb]);
			
			f++;
			sscanf_s(WCAP[i][f],"%s",inkey,30);
		}

		for(ib=0;ib<=299;ib++)
			no[ib]=0;
		for(ib=1;ib<=nb;ib++)
		{
			if(from[ib]!=0)
			{
				if(node==0)
				{
					node++;
					no[node]=from[ib];
				}
				else
				{
					for(ic=1;ic<=node;ic++)
					{
						if(no[ic]==from[ib])
							break;
					}
					if(no[ic]!=from[ib])//if no match
					{
						node++;
						no[node]=from[ib];
					}
				}
			}
			if(to[ib]!=0)
			{
				if(node==0)
				{
					node++;
					no[node]=to[ib];
				}
				else
				{
					for(ic=1;ic<=node;ic++)
					{
						if(no[ic]==to[ib])
							break;
					}
					if(no[ic]!=to[ib])
					{
						node++;
						no[node]=to[ib];
					}
				}
			}
		}
		for(ib=1;ib<=nb;ib++)
		{
			nodes[ib][1]=0;
			nodes[ib][2]=0;
			for(ic=1;ic<=node;ic++)
			{
				if(from[ib]==no[ic])
					nodes[ib][1]=ic;
				if(to[ib]==no[ic])
					nodes[ib][2]=ic;
			}
		}
		order[1]=1;
		for(q=2;q<=node;q++)
		{
			nnn=0;
			for(j=1;j<=q-1;j++)
			{
				if(nnn==1)
					continue;
				if(no[q]>no[order[j]])
					continue;
				for(k=q-1;k>=j;k--)
				{
					order[k+1]=order[k];
				}
				order[j]=q;
				nnn=1;
			}
			if(nnn!=1)
				order[q]=q;
		}
		ie++;
		f++;
		sscanf_s(WCAP[i][f],"%d %d",&nf,&ntable);f++;
		for(q=1;q<=ntable;q++)
			for(j=1;j<=nf;j++)
			{
				ie++;
				sscanf_s(WCAP[i][f],"%f %f %f",&table[q][j][1],&table[q][j][2],&table[q][j][3]);f++;
			}
		for(ii=1;ii<=nfreq;ii++)
		{
			omega=2*Pi*freq[ii];
			cvrf=984/freq[ii];
			crfm=300/freq[ii];
			for(iii=1;iii<=node;iii++)
				for(iiii=1;iiii<=node;iiii++)
					z[(iii-1)*node+iiii]=0;
			for(jjj=1;jjj<=nb;jjj++)
			{
				cur[nodes[jjj][1]]=0;
				cur[nodes[jjj][2]]=0;
			}
			for(j=1;j<=nb;j++)
			{
				if(WCAP[i][j][0]=='L')
				{
					yy=1/Cmplx(0,omega*val[j]);
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
						z[(nodes[j][1]-1)*node+nodes[j][2]]=z[(nodes[j][1]-1)*node+nodes[j][2]]-yy;
						z[(nodes[j][2]-1)*node+nodes[j][1]]=z[(nodes[j][2]-1)*node+nodes[j][1]]-yy;
					}
					else if(nodes[j][1]==0)
					{
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
					}
					else if(nodes[j][2]==0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
					}
				}
				else if(WCAP[i][j][0]=='C')
				{
					yy=1/Cmplx(0,-1/(omega*val[j]));
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
						z[(nodes[j][1]-1)*node+nodes[j][2]]=z[(nodes[j][1]-1)*node+nodes[j][2]]-yy;
						z[(nodes[j][2]-1)*node+nodes[j][1]]=z[(nodes[j][2]-1)*node+nodes[j][1]]-yy;
					}
					else if(nodes[j][1]==0)
					{
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
					}
					else if(nodes[j][2]==0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
					}
				}
				else if(WCAP[i][j][0]=='R')
				{
					yy=1/Cmplx(val[j],vel[j]);
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
						z[(nodes[j][1]-1)*node+nodes[j][2]]=z[(nodes[j][1]-1)*node+nodes[j][2]]-yy;
						z[(nodes[j][2]-1)*node+nodes[j][1]]=z[(nodes[j][2]-1)*node+nodes[j][1]]-yy;
					}
					else if(nodes[j][1]==0)
					{
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
					}
					else if(nodes[j][2]==0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
					}
				}
				else if(WCAP[i][j][1]=='L')//tline
				{
					attt=0.0;
					alfax=float(tanh(attt*feet[j]/100));
					bx=feet[j]/(984/freq[ii])*2*Pi/(vel[j]/100);
					while(bx>Pi)
						bx=bx-2*Pi;
					kkkk=1;
					if(fabs(bx)<Pi/2)
						kkkk=-1;
					bx=float(tan(bx));
					d=(alfax*alfax+bx*bx)*val[j];
					y11=Cmplx((alfax+alfax*bx*bx)/d,(alfax*alfax*bx-bx)/d);
					y12=kkkk*Cmplx(sqrt((bx*bx+1)*(1-alfax*alfax))*alfax/d,-bx*sqrt((bx*bx+1)*(1-alfax*alfax))/d);
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+y11;
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+y11;
						z[(nodes[j][1]-1)*node+nodes[j][2]]=z[(nodes[j][1]-1)*node+nodes[j][2]]+y12;
						z[(nodes[j][2]-1)*node+nodes[j][1]]=z[(nodes[j][2]-1)*node+nodes[j][1]]+y12;
					}
					else if(nodes[j][1]==0)
					{
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+y11;
					}
					else if(nodes[j][2]==0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+y11;
					}
				}
				else if(WCAP[i][j][1]=='B')
				{
					ifcnt=0;
					tabn=int(val[j]+.01);
G8002:				ifcnt++;
					aaa=0.0;
					if(ifcnt > 1)
						aaa=(float)0.00001;
					if(ifcnt > nf)
						return; //frequency is greater than frequency in tables
					if(freq[ii] < table[tabn][ifcnt][3]+aaa)
					{
						if(ifcnt != 1)
						{
							a = table[tabn][ifcnt-1][1];
							b = table[tabn][ifcnt-1][3];
							c = table[tabn][ifcnt][3];
							d = table[tabn][ifcnt][1];
							e = table[tabn][ifcnt-1][1];
							rrr = a+(freq[ii]-b)/(c-b)*(d-e);
							a = table[tabn][ifcnt-1][2];
							d = table[tabn][ifcnt][2];
							e = table[tabn][ifcnt-1][2];
							xxx = a+(freq[ii]-b)/(c-b)*(d-e);
							imped[tabn] = Cmplx(rrr,xxx);
							yy = 1.0/imped[tabn];
						}
						else
							return; //frequency is less than frequency in tables
					}
					else
						goto G8002;

//					yy=1/Cmplx(table[tabn][ii][1],table[tabn][ii][2]);
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
						z[(nodes[j][1]-1)*node+nodes[j][2]]=z[(nodes[j][1]-1)*node+nodes[j][2]]-yy;
						z[(nodes[j][2]-1)*node+nodes[j][1]]=z[(nodes[j][2]-1)*node+nodes[j][1]]-yy;
					}
					else if(nodes[j][1]==0)
					{
						z[(nodes[j][2]-1)*node+nodes[j][2]]=z[(nodes[j][2]-1)*node+nodes[j][2]]+yy;
					}
					else if(nodes[j][2]==0)
					{
						z[(nodes[j][1]-1)*node+nodes[j][1]]=z[(nodes[j][1]-1)*node+nodes[j][1]]+yy;
					}
				}
				else if(WCAP[i][j][0]=='I')
				{
					if(nodes[j][1]!=0 && nodes[j][2]!=0)
					{
						cur[nodes[j][2]]=cur[nodes[j][2]]+val[j];
						cur[nodes[j][1]]=cur[nodes[j][1]]-val[j];
					}
					else if(nodes[j][1]==0)
					{
						cur[nodes[j][2]]=cur[nodes[j][2]]+val[j];
					}
					else if(nodes[j][2]==0)
					{
						cur[nodes[j][1]]=cur[nodes[j][1]]-val[j];
					}
				}
			}//for loop 7
			Lineq(node,z,0,FALSE);
			for(iii=1;iii<=node;iii++)
			{
				NodeVoltage[ii][iii]=0;
				for(j=1;j<=node;j++)
					NodeVoltage[ii][iii]=NodeVoltage[ii][iii]+z[(iii-1)*node+j]*cur[j];
			}
			for(j=1;j<=Towers;j++)
				TowerVoltage[i][ii][j]=NodeVoltage[ii][order[j]];
			CPImped[i][ii]=NodeVoltage[ii][order[j]]/sqrt(SystemPower[i]/50);
			gamma=(CPImped[i][ii]-50)/(CPImped[i][ii]+50);
			vswr[i][ii]=(abs(gamma)+1)/(1-abs(gamma));
			for(j=1;j<=Towers;j++)
			{
				FreqFieldRatio[i][ii][j]=0;
				for(k=1;k<=Towers;k++)
				{
					int sub = Round(((ii-2)*(inc*200))+7);
					FreqFieldRatio[i][ii][j]=FreqFieldRatio[i][ii][j]+lambda[sub][j][k]*TowerVoltage[i][ii][k];
				}
			}
			for(j=1;j<=Towers;j++)
			{
				if(j!=hipower[i])
					FreqFieldRatio[i][ii][j]=FreqFieldRatio[i][ii][j]/FreqFieldRatio[i][ii][hipower[i]];
			}
			FreqFieldRatio[i][ii][hipower[i]]=1;
		}//huge for loop 4 ii loop
	}//end modes for loop
//DestroyWindow(hwndPB);
}

void CPhasorType::CalcPlots()
{
int j,i,m,direction;
double area[4],fieldmag,fieldphase,Pi=4*atan(1.0),dummy,magcontribution,maximum;
Cmplx dumb,contribution;
	
	for(m=1;m<=Modes;m++)
	{
		maximum=0;
		for(j=1;j<=3;j++)
		{
			area[j]=0;
			for(direction=1;direction<=360;direction++)
			{
				contribution=0;
				for(i=1;i<=Towers;i++)
				{
					fieldmag=sqrt(pow(FreqFieldRatio[m][j][i].getre(),2)+
						pow(FreqFieldRatio[m][j][i].getim(),2));
					fieldphase=atan(FreqFieldRatio[m][j][i].getim()/
						FreqFieldRatio[m][j][i].getre());
					if(FreqFieldRatio[m][j][i].getre() < 0 && FreqFieldRatio[m][j][i].getim() < 0)
						fieldphase=fieldphase-Pi;
					if(FreqFieldRatio[m][j][i].getre() < 0 && FreqFieldRatio[m][j][i].getim() > 0)
						fieldphase=fieldphase+Pi;
					dumb.setre(fieldmag*cos(fieldphase+Spacing[i]*Pi/180*sin((90-direction+Orientation[i])*Pi/180)));
					dumb.setim(fieldmag*sin(fieldphase+Spacing[i]*Pi/180*sin((90-direction+Orientation[i])*Pi/180)));
					contribution=contribution+dumb;
				}//i loop
				magcontribution=sqrt(pow(contribution.getre(),2)+pow(contribution.getim(),2));
				if(j==2 && magcontribution > maximum)
					maximum=magcontribution;
				dummy=0.5*magcontribution*magcontribution*sin(Pi/180)/cos(Pi/180);
				area[j]=area[j]+dummy;
			}//direction loop
		}//j loop
		for(j=1;j<=3;j++)
		{
			for(direction=1;direction<=360;direction++)
			{
				contribution=0;
				for(i=1;i<=Towers;i++)
				{
					fieldmag=sqrt(pow(FreqFieldRatio[m][j][i].getre(),2)+
						pow(FreqFieldRatio[m][j][i].getim(),2));
					fieldphase=atan(FreqFieldRatio[m][j][i].getim()/
						FreqFieldRatio[m][j][i].getre());
					if(FreqFieldRatio[m][j][i].getre() < 0 && FreqFieldRatio[m][j][i].getim() < 0)
						fieldphase=fieldphase-Pi;
					if(FreqFieldRatio[m][j][i].getre() < 0 && FreqFieldRatio[m][j][i].getim() > 0)
						fieldphase=fieldphase+Pi;
					dumb.setre(fieldmag*cos(fieldphase+Spacing[i]*Pi/180*sin((90-direction+Orientation[i])*Pi/180)));
					dumb.setim(fieldmag*sin(fieldphase+Spacing[i]*Pi/180*sin((90-direction+Orientation[i])*Pi/180)));
					contribution=contribution+dumb;
				}//i loop
				magcontribution=sqrt(pow(contribution.getre(),2)+pow(contribution.getim(),2));
				xval[m][j][direction] =(float)     (1.1*cos((90-direction)*Pi/180)*magcontribution/maximum*200*sqrt(area[2]/area[j])+340);
				yval[m][j][direction] =(float) (-1*(1.1*sin((90-direction)*Pi/180)*magcontribution/maximum*200*sqrt(area[2]/area[j])+260));
				yval[m][j][direction]=yval[m][j][direction]-2*(260+yval[m][j][direction]);
			}
		}
	}//end modes
}

void CPhasorType::CalcQMatrix()
{
	int i,j,k,p;
	Cmplx value;
	for(p=1;p<14;p++)
	{
		for (i = 1 ; i < 9 ; i++)
		{
			for (j = 1 ; j < 9 ; j++)
			{
				value.Setcomplex(0.0,0.0);
				for (k = 1 ; k < 9 ; k++)
				{
					value = value + (YMatrix[p][i][k] * HMatrix[p][k][j]);
				}
				QMatrix[p][i][j] = value;
			}
		}
	}
}

int Round(double x)
{
	if(x-int(x)<0.5)
		return(int(x));
	else
		return(int(x)+1);
}

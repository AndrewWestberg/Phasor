// DataView.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DataView.h"
#include "PhasorDoc.h"

extern BOOL HARRIS;

// CDataView

IMPLEMENT_DYNCREATE(CDataView, CHtmlView)

CDataView::CDataView()
{

}

CDataView::~CDataView()
{
}

void CDataView::DoDataExchange(CDataExchange* pDX)
{
	CHtmlView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDataView, CHtmlView)
END_MESSAGE_MAP()


// CDataView diagnostics

#ifdef _DEBUG
void CDataView::AssertValid() const
{
	CHtmlView::AssertValid();
}

void CDataView::Dump(CDumpContext& dc) const
{
	CHtmlView::Dump(dc);
}
#endif //_DEBUG


// CDataView message handlers

void CDataView::OnInitialUpdate()
{
	CHtmlView::OnInitialUpdate();

	Refresh();
	Navigate2(fileName, 0x2|0x4|0x8);
}

void CDataView::Refresh()
{
	CPhasorDoc* pDoc = (CPhasorDoc*)GetDocument();
	ASSERT_VALID(pDoc);

	char filePath[500];

	if(strncmp(filePath, "phasor", 6) != 0)
	{
		GetTempPath(500, filePath);
		GetTempFileName(filePath, "phasor_", 0, fileName);
		strcat_s(fileName, 500, ".htm");
	}

	if(pDoc->m_currentView == 1)
	{
		//data view
		DrawView1(pDoc);
		Navigate2(fileName, 0x2|0x4|0x8);
	}
	else if(pDoc->m_currentView == 6)
	{
		//parts list
		DrawView6(pDoc);
		Navigate2(fileName, 0x2|0x4|0x8);
	}
}

void CDataView::DrawView1(CPhasorDoc *pDoc)
{
	int i,j,k,mm;
	double subtractor, twrht;
	double Pi=4.0*atan(1.0);
	char str[30];

	FILE *f;
	fopen_s(&f, fileName, "wtcS");

	fprintf(f, "<html>\n");
	fprintf(f, "<head>\n");
	fprintf(f, "<style type=\"text/css\">\n");
	fprintf(f, "table {\n");
	fprintf(f, "	font-family: 'Arial Unicode MS';\n");
	fprintf(f, "	font-size: 12px;\n");
	fprintf(f, "	border-width: 1px;\n");
	fprintf(f, "	border-style: solid;\n");
	fprintf(f, "	border-color: black;\n");
	fprintf(f, "	border-collapse: collapse;\n");
	fprintf(f, "	background-color: rgb(255, 255, 255);\n");
	fprintf(f, "}\n");
	fprintf(f, "table tr {\n");
	fprintf(f, "	vertical-align:center;\n");
	fprintf(f, "}\n");
	fprintf(f, "table th {\n");
	fprintf(f, "	text-align: center;\n");
	fprintf(f, "	border-width: 1px;\n");
	fprintf(f, "	padding: 2px;\n");
	fprintf(f, "	border-style: solid;\n");
	fprintf(f, "	border-color: gray;\n");
	fprintf(f, "	background-color: rgb(243, 243, 255);\n");
	fprintf(f, "}\n");
	fprintf(f, "table td {\n");
	fprintf(f, "	text-align: center;\n");
	fprintf(f, "	border-width: 1px;\n");
	fprintf(f, "	padding: 2px;\n");
	fprintf(f, "	border-style: solid;\n");
	fprintf(f, "	border-color: gray;\n");
	fprintf(f, "	background-color: rgb(255, 255, 255);\n");
	fprintf(f, "}\n");
	fprintf(f, "</style>\n");
	fprintf(f, "</head>\n");
	fprintf(f, "<body><div align=center>\n");
	if(pDoc->m_Phasor.Call != "")
	{
		//Station information
		fprintf(f, "<p><table>\n");
		fprintf(f, "<tr><th colspan=3>STATION INFORMATION</th></tr>\n");
		fprintf(f, "<tr><th>Call Letters</th><th>No. Towers</th><th>Frequency</th></tr>\n");
		fprintf(f, "<tr><td>%s</td><td>%d</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.Call, pDoc->m_Phasor.Towers, pDoc->m_Phasor.Frequency);
		fprintf(f, "</table></p>\n");

		//Tower information
		BOOL flag=TRUE;
		if(pDoc->m_Phasor.Towers>0)
		{
			for(i=1;i<=pDoc->m_Phasor.Towers;i++)
			{
				if(pDoc->m_Phasor.Height[i]==0 || pDoc->m_Phasor.FaceWidth[i]==0)
				{
					flag=FALSE;
					break;
				}
			}
			if(flag)//do Tower Information
			{
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=7>TOWER INFORMATION</th></tr>\n");
				fprintf(f, "<tr>\n");
				fprintf(f, "<th>&nbsp;</th>\n");
				fprintf(f, "<th>Tower Height (&#176;)</th>\n");
				fprintf(f, "<th>Spacing (&#176;)</th>\n");
				fprintf(f, "<th>Orientation</th>\n");
				fprintf(f, "<th>Face Width (in.)</th>\n");
				fprintf(f, "<th>Radius (in.)</th>\n");
				fprintf(f, "<th>Velocity Factor</th>\n");
				fprintf(f, "</tr>\n");
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					fprintf(f, "<tr>\n");
					fprintf(f, "<th>Tower %d</th>\n", i);
					fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.Height[i]);
					fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.Spacing[i]);
					fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.Orientation[i]);
					fprintf(f, "<td>%1.4f / %1.4f</td>\n", pDoc->m_Phasor.FaceWidth[i], pDoc->m_Phasor.TopFaceWidth[i]);
					fprintf(f, "<td>%1.4f / %1.4f</td>\n", pDoc->m_Phasor.FaceWidth[i]*0.4618802, pDoc->m_Phasor.TopFaceWidth[i]*0.4618802);
					fprintf(f, "<td>%1.6f</td>\n", pDoc->m_Phasor.VelocityFactor[i]);
					fprintf(f, "</tr>\n");
				}
				fprintf(f, "</table></p>\n");
			}//end printing tower information

			//print out the z-matrix
			flag = TRUE;
			for(i=1;i<=pDoc->m_Phasor.Towers;i++)
			{
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					if(i==j)
					{
						if(pDoc->m_Phasor.ZMatrix[7][i][j].getre() == 0 && pDoc->m_Phasor.ZMatrix[7][i][j].getim() == 0)
						{
							flag = FALSE;
							break;
						}
					}
				}
				if(!flag)
					break;
			}

			if(flag)
			{
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=3>MATRIX INFORMATION</th></tr>\n");
				fprintf(f, "<tr><th>&nbsp;</th><th>Impedance<br/>(other towers open)</th>\n");
				fprintf(f, "<th>Impedance<br/>(other towers shorted)</th></tr>\n");

				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					for(j=1;j<=pDoc->m_Phasor.Towers;j++)
					{
						if(i==j)
						{
							fprintf(f, "<tr>\n");
							fprintf(f, "<th>Tower %d</th>\n", i);
							fprintf(f, "<td>%s</td>\n", Cmplx(pDoc->m_Phasor.ZMatrix[7][i][j] / 2.0).getstring(str, 30));
							fprintf(f, "<td>%s</td>\n", Cmplx(1.0 / pDoc->m_Phasor.YMatrix[7][i][j] / 2.0).getstring(str, 30));
							fprintf(f, "</tr>\n");
						}
					}
				}
				fprintf(f, "</table></p>\n");
			}
			
			//detuned tower currents
			if(pDoc->m_Phasor.Towers > 1 && flag)
			{
				//print out the detuned tower currents
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th>DETUNED TOWER CURRENTS</th></tr>\n");
				mm = 0;
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					fprintf(f, "<tr><td></td></tr>\n");
					fprintf(f, "<tr>\n");
					fprintf(f, "<th>Tower %d</th>\n", j);
					fprintf(f, "</tr>\n");
					fprintf(f, "<tr>\n");
					fprintf(f, "<td>%12.6f > %12.6f      - %6.2f&#176 above ground</td>\n", 0.0, 0.0, pDoc->m_Phasor.Height[j]);
					fprintf(f, "</tr>\n");
					subtractor = pDoc->m_Phasor.Height[j] / ((pDoc->m_Phasor.NumberTriangles[j]+1)/2);
					twrht = pDoc->m_Phasor.Height[j] - subtractor;
					for(k=1;k<=(pDoc->m_Phasor.NumberTriangles[j]+1)/2;k++)
					{
						Cmplx tmp = pDoc->m_Phasor.DetunedTowerCurrent[k+mm];
						fprintf(f, "<tr>\n");
						fprintf(f, "<td>%12.6f > %12.6f      - %6.2f&#176 above ground</td>\n", tmp.getre(), tmp.getim(), twrht);
						fprintf(f, "</tr>\n");
						twrht = twrht - subtractor;
					}
					mm = mm + pDoc->m_Phasor.NumberTriangles[j];
				}
				fprintf(f, "</table></p>\n");
			}

			//print new matrix stuff
			if(flag)
			{
				//print new matrix stuff
				//print ZMatrix carrier
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=%d>ZMatrix</th></tr>\n", pDoc->m_Phasor.Towers);
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					fprintf(f, "<tr>\n");
					for(k=1;k<=pDoc->m_Phasor.Towers;k++)
					{
						fprintf(f, "<td>%s</td>\n", Cmplx(pDoc->m_Phasor.ZMatrix[7][j][k] / 2.0).getstring(str, 30));
					}
					fprintf(f, "</tr>\n");
				}
				fprintf(f, "</table></p>\n");

				//print YMatrix carrier
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=%d>YMatrix</th></tr>\n", pDoc->m_Phasor.Towers);
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					fprintf(f, "<tr>\n");
					for(k=1;k<=pDoc->m_Phasor.Towers;k++)
					{
						fprintf(f, "<td>%s</td>\n", Cmplx(pDoc->m_Phasor.YMatrix[7][j][k] * 2.0).getdetailedstring(str, 30));
					}
					fprintf(f, "</tr>\n");
				}
				fprintf(f, "</table></p>\n");

				//print HMatrix carrier
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=%d>HMatrix - [I] = [H] X [F]</th></tr>\n", pDoc->m_Phasor.Towers);
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					fprintf(f, "<tr>\n");
					for(k=1;k<=pDoc->m_Phasor.Towers;k++)
					{
						fprintf(f, "<td>%s</td>\n", pDoc->m_Phasor.HMatrix[7][j][k].getdetailedstring(str, 30));
					}
					fprintf(f, "</tr>\n");
				}
				fprintf(f, "</table></p>\n");

				//print HMatrix inverse carrier
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th colspan=%d>HMatrix-inverse - [F] = [H]<sup>-1</sup> X [I]</th></tr>\n", pDoc->m_Phasor.Towers);
				for(j=1;j<=pDoc->m_Phasor.Towers;j++)
				{
					fprintf(f, "<tr>\n");
					for(k=1;k<=pDoc->m_Phasor.Towers;k++)
					{
						fprintf(f, "<td>%s</td>\n", pDoc->m_Phasor.TMatrix[7][j][k].getdetailedstring(str, 30));
					}
					fprintf(f, "</tr>\n");
				}
				fprintf(f, "</table></p>\n");

				//print tower currents
				fprintf(f, "<p><table>\n");
				fprintf(f, "<tr><th>TOWER CURRENTS</th></tr>\n");
				for(i=1;i<=pDoc->m_Phasor.Modes;i++)
				{
					fprintf(f, "<tr><td></td></tr>\n");
					fprintf(f, "<tr><td><strong>Mode %d</strong></td></tr>\n", i);
					mm = 0;
					for(j=1;j<=pDoc->m_Phasor.Towers;j++)
					{
						fprintf(f, "<tr><td></td></tr>\n");
						fprintf(f, "<tr>\n");
						fprintf(f, "<td><strong>Tower %d</strong></td>\n", j);
						fprintf(f, "</tr>\n");
						fprintf(f, "<tr>\n");
						fprintf(f, "<td>%12.6f > %12.6f      - %6.2f&#176 above ground</td>\n", 0.0, 0.0, pDoc->m_Phasor.Height[j]);
						fprintf(f, "</tr>\n");
						subtractor = pDoc->m_Phasor.Height[j] / ((pDoc->m_Phasor.NumberTriangles[j]+1)/2);
						twrht = pDoc->m_Phasor.Height[j] - subtractor;
						for(k=1;k<=(pDoc->m_Phasor.NumberTriangles[j]+1)/2;k++)
						{
							Cmplx tmp = pDoc->m_Phasor.PrintedTowerCurrent[i][k+mm];
							fprintf(f, "<tr>\n");
							fprintf(f, "<td>%12.6f > %12.6f      - %6.2f&#176 above ground</td>\n", tmp.getre(), tmp.getim(), twrht);
							fprintf(f, "</tr>\n");
							twrht = twrht - subtractor;
						}
						mm = mm + pDoc->m_Phasor.NumberTriangles[j];
					}
				}
				fprintf(f, "</table></p>\n");
			} //end new matrix stuff

			//print field information
			for(j=1;j<=pDoc->m_Phasor.Modes;j++)
			{
				flag=FALSE;
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					if(pDoc->m_Phasor.FieldRatio[j][i] != 0)
					{
						flag=TRUE;
						break;
					}
				}
				if(flag)//do field information
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=3>FIELD INFORMATION - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>&nbsp;</th><th>Field Ratio</th><th>Field Phase</th>\n");
					for(i=1;i<=pDoc->m_Phasor.Towers;i++)
					{
						if(pDoc->m_Phasor.FieldRatio[j][i] != 0)
						{
							fprintf(f, "<tr>\n");
							fprintf(f, "<th>Tower %d</th>\n", i);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.FieldRatio[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.FieldPhase[j][i]);
							fprintf(f, "</tr>\n");
						}
					}
					fprintf(f, "</table></p>\n");
				}
			}//end modes loop

			//tower drive information
			for(j=1;j<=pDoc->m_Phasor.Modes;j++)
			{
				flag=FALSE;
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					if(pDoc->m_Phasor.TowerPower[j][i]!=0)
					{
						flag=TRUE;
						break;
					}
				}
				if(flag)
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=6>TOWER DRIVE INFORMATION - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>&nbsp;</th><th>Field Ratios</th><th>Field Phase</th><th>Drive Imped. (&#8486;)</th><th>Current</th><th>Power (W)</th></tr>\n");
					for(i=1;i<=pDoc->m_Phasor.Towers;i++)
					{
						if(pDoc->m_Phasor.FieldRatio[j][i]!=0)
						{
							fprintf(f, "<tr>\n");
							fprintf(f, "<th>Tower %d</th>\n", i);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.FieldRatio[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.FieldPhase[j][i]);
							fprintf(f, "<td>%s</td>\n", pDoc->m_Phasor.DriveImpedance[j][i].getstring(str, 30));
							fprintf(f, "<td>%1.2f &#8737; %1.2f</td>\n",abs(pDoc->m_Phasor.DriveCurrent[j][i]),
								atan2(pDoc->m_Phasor.DriveCurrent[j][i].getim(),
										pDoc->m_Phasor.DriveCurrent[j][i].getre())*180/Pi);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.TowerPower[j][i]);
							fprintf(f, "</tr>\n");
						}
					}
					fprintf(f, "</table></p>\n");
				}//end if flag
			}//end tower drive information

			for(j=1;j<=pDoc->m_Phasor.Modes;j++)//tline
			{
				flag=FALSE;
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					if(pDoc->m_Phasor.TlinePhase[j][i]!=0)
					{
						flag=TRUE;
						break;
					}
				}
				if(flag)
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=5>TRANSMISSION LINE INFORMATION - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					if(HARRIS)
					{
						if(pDoc->m_Phasor.TLineAdjustment[j] != 0)
						{
							fprintf(f, "<tr><td colspan=5>(Transmission Lines Adjusted %1.1f&#176;)</td></tr>\n",pDoc->m_Phasor.TLineAdjustment[j]);
						}
					}
					fprintf(f, "<tr><th>&nbsp;</th><th>Length (ft.)</th><th>% Velocity</th><th>Z<sub>0</sub></th><th>Phase</th></tr>\n");
					for(i=1;i<=pDoc->m_Phasor.Towers;i++)
					{
						if(pDoc->m_Phasor.FieldRatio[j][i]!=0)
						{
							fprintf(f, "<tr>\n");
							fprintf(f, "<th>Tower %d</th>\n", i);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.TlineLength[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.TlineVelocity[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", 50.0);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.TlinePhase[j][i]);
							fprintf(f, "</tr>\n");
						}
					}
					fprintf(f, "</table></p>\n");
				}
			}//end tline stuff

			//Do System Phasing Information
			for(j=1;j<=pDoc->m_Phasor.Modes;j++)//system phasing
			{
				flag=FALSE;
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					if(pDoc->m_Phasor.ACU[j][i]!=0)
					{
						flag=TRUE;
						break;
					}
				}
				if(flag)
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=6>SYSTEM PHASING INFORMATION - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>&nbsp;</th><th>PD Type</th><th>PD Phase</th><th>PShifter</th><th>ACU Phase</th><th>I Phase</th></tr>\n");
					for(i=1;i<=pDoc->m_Phasor.Towers;i++)
					{
						if(pDoc->m_Phasor.FieldRatio[j][i]!=0)
						{
							fprintf(f, "<tr>\n");
							fprintf(f, "<th>Tower %d</th>\n", i);
							fprintf(f, "<td>%s</td>\n", pDoc->m_Phasor.PDType[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.PDPhase[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.PShifter[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", pDoc->m_Phasor.ACU[j][i]);
							fprintf(f, "<td>%1.4f</td>\n", atan2(pDoc->m_Phasor.DriveCurrent[j][i].getim(),
								pDoc->m_Phasor.DriveCurrent[j][i].getre())*180/(4*atan(1.)));
							fprintf(f, "</tr>\n");
						}
					}
					fprintf(f, "</table></p>\n");
				}//end if(flag)
			}//end system phasing

			//Do Network Design Information
			for(j=1;j<=pDoc->m_Phasor.Modes;j++)//network design
			{
				if(pDoc->CPTeeDesigned[j])
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=4>COMMON POINT TEE - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>&nbsp;</th><th>Input Leg</th><th>Shunt Leg</th><th>Output Leg</th></tr>\n");
					fprintf(f, "<tr><th>Reactance(&#8486;)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.CPTeeReactance[j][1], pDoc->m_Phasor.CPTeeReactance[j][2], pDoc->m_Phasor.CPTeeReactance[j][3]);
					fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.CPTeeInd[j][1], pDoc->m_Phasor.CPTeeInd[j][2], pDoc->m_Phasor.CPTeeInd[j][3]);
					fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td><td>%1.6f</td><td>%1.6f</td></tr>\n", pDoc->m_Phasor.CPTeeCap[j][1], pDoc->m_Phasor.CPTeeCap[j][2], pDoc->m_Phasor.CPTeeCap[j][3]);
					fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.CPTeeCurrent[j][1], pDoc->m_Phasor.CPTeeCurrent[j][2], pDoc->m_Phasor.CPTeeCurrent[j][3]);
					fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.CPTeeVoltage[j][1], pDoc->m_Phasor.CPTeeVoltage[j][2], pDoc->m_Phasor.CPTeeVoltage[j][3]);
					fprintf(f, "</table></p>\n");
				}
				for(i=1;i<=pDoc->m_Phasor.Towers;i++)
				{
					if(pDoc->PShifterDesigned[j][i] && pDoc->m_Phasor.FieldRatio[j][i] != 0)
					{
						if(pDoc->m_Phasor.PDType[j][i]=="Shunt" && !pDoc->m_Phasor.SingleTower[j])
						{
							if(pDoc->m_Phasor.PShifter[j][i]==0) //zero degree pshifter
							{
								fprintf(f, "<p><table>\n");
								fprintf(f, "<tr><th colspan=2>ZERO DEGREE PHASE SHIFTER - Tower %d - %s</th></tr>\n", i, pDoc->m_Phasor.ModeName[j]);
								fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td></tr>\n", pDoc->m_Phasor.PSCap[j][i][1]);
								fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSInd[j][i][1]);
								fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSCurrent[j][i][1]);
								fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSVoltage[j][i][1]);
								fprintf(f, "</table></p>\n");
							}
							else //tee network for shunt divider
							{
								fprintf(f, "<p><table>\n");
								fprintf(f, "<tr><th colspan=4>PHASE SHIFTER - Tower %d - %s</th></tr>\n", i, pDoc->m_Phasor.ModeName[j]);
								fprintf(f, "<tr><th>&nbsp;</th><th>Input Leg</th><th>Shunt Leg</th><th>Output Leg</th></tr>\n");
								fprintf(f, "<tr><th>Reactance(&#8486;)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSReactance[j][i][1], pDoc->m_Phasor.PSReactance[j][i][2], pDoc->m_Phasor.PSReactance[j][i][3]);
								fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSInd[j][i][1], pDoc->m_Phasor.PSInd[j][i][2], pDoc->m_Phasor.PSInd[j][i][3]);
								fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td><td>%1.6f</td><td>%1.6f</td></tr>\n", pDoc->m_Phasor.PSCap[j][i][1], pDoc->m_Phasor.PSCap[j][i][2], pDoc->m_Phasor.PSCap[j][i][3]);
								fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSCurrent[j][i][1], pDoc->m_Phasor.PSCurrent[j][i][2], pDoc->m_Phasor.PSCurrent[j][i][3]);
								fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PSVoltage[j][i][1], pDoc->m_Phasor.PSVoltage[j][i][2], pDoc->m_Phasor.PSVoltage[j][i][3]);
								fprintf(f, "</table></p>\n");
							}
						}//end if shunt
						else if(pDoc->m_Phasor.PDType[j][i]=="PI")//pi network
						{
							fprintf(f, "<p><table>\n");
							fprintf(f, "<tr><th colspan=3>PI NETWORK - Tower %d - %s</th></tr>\n", i, pDoc->m_Phasor.ModeName[j]);
							fprintf(f, "<tr><th>&nbsp;</th><th>Input Leg</th><th>Output Leg</th></tr>\n");
							fprintf(f, "<tr><th>Reactance(&#8486;)</th><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDReactance[j][i][1], pDoc->m_Phasor.PDReactance[j][i][2]);
							fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDInd[j][i][1], pDoc->m_Phasor.PDInd[j][i][2]);
							fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td><td>%1.6f</td></tr>\n", pDoc->m_Phasor.PDCap[j][i][1], pDoc->m_Phasor.PDCap[j][i][2]);
							fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDCurrent[j][i][1], pDoc->m_Phasor.PDCurrent[j][i][2]);
							fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDVoltage[j][i][1], pDoc->m_Phasor.PDVoltage[j][i][2]);
							fprintf(f, "</table></p>\n");
						}
						else if(!pDoc->m_Phasor.SingleTower[j])//do a regular tee network
						{
								fprintf(f, "<p><table>\n");
								fprintf(f, "<tr><th colspan=4>TEE POWER DIVIDER - Tower %d - %s</th></tr>\n", i, pDoc->m_Phasor.ModeName[j]);
								fprintf(f, "<tr><th>&nbsp;</th><th>Input Leg</th><th>Shunt Leg</th><th>Output Leg</th></tr>\n");
								fprintf(f, "<tr><th>Reactance(&#8486;)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDReactance[j][i][1], pDoc->m_Phasor.PDReactance[j][i][2], pDoc->m_Phasor.PDReactance[j][i][3]);
								fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDInd[j][i][1], pDoc->m_Phasor.PDInd[j][i][2], pDoc->m_Phasor.PDInd[j][i][3]);
								fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td><td>%1.6f</td><td>%1.6f</td></tr>\n", pDoc->m_Phasor.PDCap[j][i][1], pDoc->m_Phasor.PDCap[j][i][2], pDoc->m_Phasor.PDCap[j][i][3]);
								fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDCurrent[j][i][1], pDoc->m_Phasor.PDCurrent[j][i][2], pDoc->m_Phasor.PDCurrent[j][i][3]);
								fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.PDVoltage[j][i][1], pDoc->m_Phasor.PDVoltage[j][i][2], pDoc->m_Phasor.PDVoltage[j][i][3]);
								fprintf(f, "</table></p>\n");
						}
					}//end if pshifter is designed
					if(pDoc->ACUDesigned[j][i])
					{
						fprintf(f, "<p><table>\n");
						fprintf(f, "<tr><th colspan=4>ACU - Tower %d - %s</th></tr>\n", i, pDoc->m_Phasor.ModeName[j]);
						fprintf(f, "<tr><th>&nbsp;</th><th>Input Leg</th><th>Shunt Leg</th><th>Output Leg</th></tr>\n");
						fprintf(f, "<tr><th>Reactance(&#8486;)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.ACUReactance[j][i][1], pDoc->m_Phasor.ACUReactance[j][i][2], pDoc->m_Phasor.ACUReactance[j][i][3]);
						fprintf(f, "<tr><th>Inductance(&#181;H)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.ACUInd[j][i][1], pDoc->m_Phasor.ACUInd[j][i][2], pDoc->m_Phasor.ACUInd[j][i][3]);
						fprintf(f, "<tr><th>Capacitance(&#181;F)</th><td>%1.6f</td><td>%1.6f</td><td>%1.6f</td></tr>\n", pDoc->m_Phasor.ACUCap[j][i][1], pDoc->m_Phasor.ACUCap[j][i][2], pDoc->m_Phasor.ACUCap[j][i][3]);
						fprintf(f, "<tr><th>Current(RMS Amps)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.ACUCurrent[j][i][1], pDoc->m_Phasor.ACUCurrent[j][i][2], pDoc->m_Phasor.ACUCurrent[j][i][3]);
						fprintf(f, "<tr><th>Cap. Volts(RMS)</th><td>%1.4f</td><td>%1.4f</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.ACUVoltage[j][i][1], pDoc->m_Phasor.ACUVoltage[j][i][2], pDoc->m_Phasor.ACUVoltage[j][i][3]);
						fprintf(f, "</table></p>\n");
					}
				}//end for(i)
			}//end network design

			if(pDoc->PhasorCompleted)
			{
				//Do Impedance Bandwidth
				for(j=1;j<=pDoc->m_Phasor.Modes;j++)
				{
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=3>IMPEDANCE BANDWIDTH - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>Frequency</th><th>Common Point Impedance</th><th>VSWR</th></tr>\n");
					fprintf(f, "<tr><td>%1.4f</td><td>%s</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.Frequency-0.005*(1+pDoc->m_Phasor.AnalysisFrequency), pDoc->m_Phasor.CPImped[j][1].getstring(str, 30), pDoc->m_Phasor.vswr[j][1]);
					fprintf(f, "<tr><td>%1.4f</td><td>%s</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.Frequency, pDoc->m_Phasor.CPImped[j][2].getstring(str, 30), pDoc->m_Phasor.vswr[j][2]);
					fprintf(f, "<tr><td>%1.4f</td><td>%s</td><td>%1.4f</td></tr>\n", pDoc->m_Phasor.Frequency+0.005*(1+pDoc->m_Phasor.AnalysisFrequency), pDoc->m_Phasor.CPImped[j][3].getstring(str, 30), pDoc->m_Phasor.vswr[j][3]);
					fprintf(f, "</table></p>\n");

					//Do Frequency Field Ratio Information
					fprintf(f, "<p><table>\n");
					fprintf(f, "<tr><th colspan=4>FIELD RATIOS - %s</th></tr>\n", pDoc->m_Phasor.ModeName[j]);
					fprintf(f, "<tr><th>&nbsp;</th><th>-%1.3f MHz</th><th>Carrier</th><th>+%1.3f MHz</th></tr>\n",0.005*(1+pDoc->m_Phasor.AnalysisFrequency), 0.005*(1+pDoc->m_Phasor.AnalysisFrequency)); 

					for(i=1;i<=pDoc->m_Phasor.Towers;i++)
					{
						fprintf(f, "<tr><th>Tower %d</th><td>%1.2f &#8737; %1.2f</td><td>%1.2f &#8737; %1.2f</td><td>%1.2f &#8737; %1.2f</td></tr>\n",
							i,
							abs(pDoc->m_Phasor.FreqFieldRatio[j][1][i]),
							atan2(pDoc->m_Phasor.FreqFieldRatio[j][1][i].getim(),
								  pDoc->m_Phasor.FreqFieldRatio[j][1][i].getre())*180/Pi,
							abs(pDoc->m_Phasor.FreqFieldRatio[j][2][i]),
							atan2(pDoc->m_Phasor.FreqFieldRatio[j][2][i].getim(),
								  pDoc->m_Phasor.FreqFieldRatio[j][2][i].getre())*180/Pi,
							abs(pDoc->m_Phasor.FreqFieldRatio[j][3][i]),
							atan2(pDoc->m_Phasor.FreqFieldRatio[j][3][i].getim(),
								  pDoc->m_Phasor.FreqFieldRatio[j][3][i].getre())*180/Pi);
					}//end i
					fprintf(f, "</table></p>\n");
				}//end j loop
			}//end phasor completed
		} //end towers > 0
	} //end call letters defined
	fprintf(f, "</div></body>\n");
	fprintf(f, "</html>\n");

	fflush(f);
	fclose(f);
}

/*
	if(pDoc->m_Phasor.Call != "")
	{
	}//end printing call letters
	maxX = pDC->GetCurrentPosition().x;
}
*/
void CDataView::DrawView6(CPhasorDoc *pDoc)
{
	FILE *f;
	fopen_s(&f, fileName, "wtcS");

	fprintf(f, "<html>\n");
	fprintf(f, "<head>\n");
	fprintf(f, "<style type=\"text/css\">\n");
	fprintf(f, "h3 {\n");
	fprintf(f, "	font-family: 'Arial Unicode MS';\n");
	fprintf(f, "	font-size: 16px;\n");
	fprintf(f, "}\n");
	fprintf(f, "body {\n");
	fprintf(f, "	font-family: 'Arial Unicode MS';\n");
	fprintf(f, "	font-size: 12px;\n");
	fprintf(f, "}\n");
	fprintf(f, "</style>\n");
	fprintf(f, "</head>\n");
	fprintf(f, "<body>\n");

    RealizeTowerCoilLabels();//label all parts that are tower coils
    part=0; //reset the parts list
    char str[400];
    int i,p=0,x;
    BOOL flag;
    getC(label,0,TRUE);
    getL(label,TRUE);

    for(i=0;i<=695;i++)
    {
        partcount[i].count=0;//reset the part counter
        partcount[i].Description="";
		pDoc->PLIST[i][0]=0;
    }

	fprintf(f, "<p>\n");
	fprintf(f, "<h3>Bill of Materials for %s</h3>\n", pDoc->m_Phasor.Call);
    sprintf_s(str,400,"Bill of Materials for %s",pDoc->m_Phasor.Call);
	sprintf_s(pDoc->PLIST[p],str);p++;
    part=0;
    while(!(pDoc->m_Phasor.PartsList[part] == -1 
		&& pDoc->m_Phasor.PartsList[part+1] == -1
		&& pDoc->m_Phasor.PartsList[part+2] == -1
		&& pDoc->m_Phasor.PartsList[part+3] == -1
		&& pDoc->m_Phasor.PartsList[part+4] == -1
		&& pDoc->m_Phasor.PartsList[part+5] == -1)) //continue until no parts left
    {
        x=pDoc->m_Phasor.PartsList[part];
        if(x>0 && x<=210 && !pDoc->m_Phasor.ExcludePart[part])//print capacitor
        {
            flag=FALSE;
            if(pDoc->m_Phasor.m_ComponentList[x].Capacitance[2]!=0)
            {
                flag=TRUE;
            }
            for(i=1;i<=3;i++)
            {
                if(pDoc->m_Phasor.m_ComponentList[x].Capacitance[i]!=0)
                {
                    if(flag && i!=3 && pDoc->m_Phasor.m_ComponentList[x].Capacitance[i+1]!=0)//if we have another cap to go
                    {
                        sprintf_s(str,400,"%s  %s",
                            getC(label,i,FALSE,FALSE),
                            pDoc->m_Phasor.m_ComponentList[x].Description[i]);
						fprintf(f, "%s<br/>\n", str);
						sprintf_s(pDoc->PLIST[p],str);p++;
                        CountPart(pDoc,x,i);
                    }
                    else if(flag)//if last parallel cap
                    {
                        sprintf_s(str,400,"%s  %s",
                            getC(label,i,FALSE,TRUE),
                            pDoc->m_Phasor.m_ComponentList[x].Description[i]);
						fprintf(f, "%s<br/>\n", str);
						sprintf_s(pDoc->PLIST[p],str);p++;
                        CountPart(pDoc,x,i);
                    }
                    else//single cap
                    {
                        sprintf_s(str,400,"%s  %s",
                            getC(label),
                            pDoc->m_Phasor.m_ComponentList[x].Description[i]);
						fprintf(f, "%s<br/>\n", str);
						sprintf_s(pDoc->PLIST[p],str);p++;
                        CountPart(pDoc,x,i);
                    }
                }
                else
                    break;
            }
        }
        if(x==999 && pDoc->m_Phasor.UnrealizedParts[part].ind<0 && !pDoc->m_Phasor.ExcludePart[part]) //do capacitor
        {
            sprintf_s(str,400,"%s  User Defined Capacitor %1.6fµF %1.3f Amps %1.3f Volts",getC(label),
                pDoc->m_Phasor.UnrealizedParts[part].cap,
                pDoc->m_Phasor.UnrealizedParts[part].current,
                pDoc->m_Phasor.UnrealizedParts[part].voltage);
			fprintf(f, "%s<br/>\n", str);
			sprintf_s(pDoc->PLIST[p],str);p++;
			CountPart(pDoc,0,0,str);
        }
		if(x==-1 && !pDoc->m_Phasor.ExcludePart[part])//do variable cap
		{
			sprintf_s(str,400,"%s  User Defined Variable Capacitor %1.6fµF %1.3f Amps %1.3f Volts",getC(label),
                pDoc->m_Phasor.UnrealizedParts[part].cap,
                pDoc->m_Phasor.UnrealizedParts[part].current,
                pDoc->m_Phasor.UnrealizedParts[part].voltage);
			fprintf(f, "%s<br/>\n", str);
			sprintf_s(pDoc->PLIST[p],str);p++;
			CountPart(pDoc,0,0,str);
		}
        part++;
    }
    part=0;
    while(!(pDoc->m_Phasor.PartsList[part] == -1 
		&& pDoc->m_Phasor.PartsList[part+1] == -1
		&& pDoc->m_Phasor.PartsList[part+2] == -1
		&& pDoc->m_Phasor.PartsList[part+3] == -1
		&& pDoc->m_Phasor.PartsList[part+4] == -1
		&& pDoc->m_Phasor.PartsList[part+5] == -1)) //continue until no parts left
    {
        x=pDoc->m_Phasor.PartsList[part];
        if(x > 210 && x != 999 && pDoc->m_Phasor.towercoilFlags[part]==FALSE) //print inductor
        {
            sprintf_s(str,400,"%s  %s",
                getL(label),
                pDoc->m_Phasor.m_ComponentList[x].Description[1]);
			fprintf(f, "%s<br/>\n", str);
			sprintf_s(pDoc->PLIST[p],str);p++;
            CountPart(pDoc,x);
        }
        if(x==999 && pDoc->m_Phasor.towercoilFlags[part]==FALSE)
        {
            if(pDoc->m_Phasor.UnrealizedParts[part].cap<0)//do inductor
            {
                sprintf_s(str,400,"%s  User Defined Inductor %1.3fµH %1.3f Amps",getL(label),
                    pDoc->m_Phasor.UnrealizedParts[part].ind,
                    pDoc->m_Phasor.UnrealizedParts[part].current);
				fprintf(f, "%s<br/>\n", str);
				sprintf_s(pDoc->PLIST[p],str);p++;
				CountPart(pDoc,0,0,str);
            }
        }
        part++;
    }

    part=0;
    int ptr=0;
    while(!(pDoc->m_Phasor.PartsList[part] == -1 
		&& pDoc->m_Phasor.PartsList[part+1] == -1
		&& pDoc->m_Phasor.PartsList[part+2] == -1
		&& pDoc->m_Phasor.PartsList[part+3] == -1
		&& pDoc->m_Phasor.PartsList[part+4] == -1
		&& pDoc->m_Phasor.PartsList[part+5] == -1)) //continue until no parts left
    {
        x=pDoc->m_Phasor.PartsList[part];
        if(x > 210 && pDoc->m_Phasor.towercoilFlags[part]==TRUE)
        {
            //do tower coil parts
            if(x!=999)
            {
                sprintf_s(str,400,"%s  %s",towercoilLabels[ptr],
                    pDoc->m_Phasor.m_ComponentList[x].Description[1]);
				fprintf(f, "%s<br/>\n", str);
				sprintf_s(pDoc->PLIST[p],str);p++;
                CountPart(pDoc,x);
                ptr++;
            }
            else//do unrealized tower coil
            {
                sprintf_s(str,400,"%s  User Defined Inductor %1.3fµH %1.3f Amps",towercoilLabels[ptr],
                    pDoc->m_Phasor.UnrealizedParts[part].ind,
                    pDoc->m_Phasor.UnrealizedParts[part].current);
				fprintf(f, "%s<br/>\n", str);
				sprintf_s(pDoc->PLIST[p],str);p++;
				CountPart(pDoc,0,0,str);
                ptr++;
            }
        }
        part++;
    }
	fprintf(f, "</p>\n");

	fprintf(f, "<p>\n");
	fprintf(f, "<h3>Part Inventory Count</h3>\n");
	sprintf_s(pDoc->PLIST[p],"Part Inventory Count");p++;

    i=0;
    while(partcount[i].Description!="")
    {
        sprintf_s(str,400,"%d  %s",partcount[i].count,
            partcount[i].Description);
		fprintf(f, "%s<br/>\n", str);
		sprintf_s(pDoc->PLIST[p],str);p++;
	    i++;
    }//while
	fprintf(f, "</p>\n");

	fprintf(f, "</body>\n");
	fprintf(f, "</html>\n");
	fflush(f);
	fclose(f);
}

void CDataView::RealizeTowerCoilLabels()
{
CPhasorDoc *pDoc=(CPhasorDoc*)GetDocument();
ASSERT_VALID(pDoc);
int i,j,towercoilptr,y;
    for(i=0;i<=15;i++)
        towercoilLabels[i][0]=0;//nullify labels

    towercoilptr=0;
    for(i=1;i<=pDoc->m_Phasor.Modes;i++)
    {
        for(j=1;j<=pDoc->m_Phasor.Towers;j++)
        {
            if(pDoc->m_Phasor.FieldRatio[i][j]!=0)
            {
                switch(i)
                {
                case 1:
                    y=1;
                    if(pDoc->m_Phasor.FieldRatio[2][j]==0 && pDoc->m_Phasor.Modes>=2)
                    {
                        sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+y);
                        towercoilptr++;
                        y++;
                    }
                    if(pDoc->m_Phasor.FieldRatio[3][j]==0 && pDoc->m_Phasor.Modes==3)
                    {
                        sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+y);
                        towercoilptr++;
                    }
                    break;
                case 2:
                    if(pDoc->m_Phasor.FieldRatio[1][j]==0)
                    {
                        sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+1);
                        towercoilptr++;
                        if(pDoc->m_Phasor.FieldRatio[3][j]==0 && pDoc->m_Phasor.Modes==3)
                        {
                            sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+2);
                            towercoilptr++;
                        }
                    }
                    break;
                case 3:
                    if(pDoc->m_Phasor.FieldRatio[1][j]==0 && pDoc->m_Phasor.FieldRatio[2][j]==0)
                    {
                        sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+1);
                        towercoilptr++;
                        sprintf_s(towercoilLabels[towercoilptr],"L%d",j*100+2);
                        towercoilptr++;
                    }
                    break;
                }
            }
        }//end towers
    }//end modes
}

CString & CDataView::getL(CString &label, BOOL flag)
{
static int i=0;
char str[5];
	if(flag)
		i=0;
	sprintf_s(str,5,"L%d",i);
	i++;
	label=str;
	return label;
}

CString & CDataView::getC(CString &label, int x, BOOL resetflag,BOOL incflag)
{
static int i=0;
char str[5];
	if(resetflag)
		i=0;
	switch(x)
	{
	case 0:
		sprintf_s(str,5,"C%d",i);
		break;
	case 1:
		sprintf_s(str,5,"C%dA",i);
		break;
	case 2:
		sprintf_s(str,5,"C%dB",i);
		break;
	case 3:
		sprintf_s(str,5,"C%dC",i);
		break;
	}
	if(incflag) i++;
	label=str;
	return label;
}

void CDataView::CountPart(CPhasorDoc *pDoc,int x, int num,char *comp)
{
    int i=0;
	if(comp)//if we're working with an unrealized component
	{
		while(comp[i+4]!=0)
		{
			comp[i]=comp[i+4];
			i++;
		}
		comp[i]=comp[i+4];
		i=0;
		while(partcount[i].Description!="" && 
			partcount[i].Description != comp)
		{
			i++;
		}
		if(partcount[i].Description=="")
			partcount[i].Description=comp;
		partcount[i].count++;
	}
	else
	{
		while(partcount[i].Description!="" && 
			partcount[i].Description != pDoc->m_Phasor.m_ComponentList[x].Description[num])
		{
			i++;
		}
		if(partcount[i].Description=="")
			partcount[i].Description=pDoc->m_Phasor.m_ComponentList[x].Description[num];
		partcount[i].count++;
	}
}

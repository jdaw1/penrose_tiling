// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// smalls_SVG.c, in PenroseC

#include "penrose.h"

#define almostZero 5E-10  // consistent with %.9lf

char * svgTransform(
	int const numDecimalPlaces,
	double const x,
	double const y,
	double const angDeg,
	short int const angMod
)
{
	double angDegNew = angDeg;
	int8_t i;
	extern char scratchString[];

	for( i = 0  ;  i < 5  ; i++ )  // Finitely many in case a DBL_MAX has somehow crept in. Shouldn't happen, but...
		if( angDegNew < 0 )
			angDegNew += angMod;
		else
			break;

	for( i = 0  ;  i < 5  ; i++ )
		if( angDegNew + almostZero >= angMod )
			angDegNew -= angMod;
		else
			break;


	// Six cases: {Ang != 0,  Ang == 0}  *  {Y != 0,  Y == 0 but X != 0,  both == 0}
	if( fabs(y) <= almostZero )
	{
		if( fabs(angDegNew) <= almostZero )
		{
			if( fabs(x) <= almostZero )
				scratchString[0] = 0;
			else
				snprintf(scratchString, scratchStringLength, " transform='translate(%.*lf)'",  numDecimalPlaces, x);
		}  // angDegNew == 0
		else
		{
			if( fabs(x) <= almostZero )
				snprintf(scratchString, scratchStringLength, " transform='rotate(%.*lf)'",  numDecimalPlaces, angDegNew);
			else
				snprintf(scratchString, scratchStringLength, " transform='translate(%.*lf) rotate(%.*lf)'",  numDecimalPlaces, x,  numDecimalPlaces, angDegNew);
		}  // angDegNew != 0
	}  // y == 0
	else
	{
		if( fabs(angDegNew) <= almostZero )
			snprintf(scratchString, scratchStringLength, " transform='translate(%.*lf,%.*lf)'",  numDecimalPlaces, x,  numDecimalPlaces, y);
		else
			snprintf(scratchString, scratchStringLength, " transform='translate(%.*lf,%.*lf) rotate(%.*lf)'",  numDecimalPlaces, x,  numDecimalPlaces, y,  numDecimalPlaces, angDegNew);
	}  // y != 0

	stringClean(scratchString);
	return scratchString;
}  // svgTransform()



// A is 'long' string; B is 'short' string.
void exportColourSVG(
	char * const strA,
	char * const strB,
	bool * const isWhiteP,
	bool   const isFat,
	const bool pathClosed,
	const long int pathLength,
	const bool pointy
)
{
	strA[0] = 0;  // default
	strB[0] = 0;  // default
	*isWhiteP = false;  // default

	if( ! isFat )
	{
		snprintf(strB, colourStr_lengthMax, "#CCC");
		snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Thins: light grey -->", strB);
		return ;
	}

	if( pathClosed )  // Fat and closed
	{
		if( pathLength == 5  &&  pointy )
		{
			snprintf(strB, colourStr_lengthMax, "#9F9");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed PathLength=5 pointy: light green -->", strB);
			return ;
		}  // 5 pointy

		if( pathLength == 5 ) // so round
		{
			*isWhiteP = true;
			snprintf(strB, colourStr_lengthMax, "#FFF");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed PathLength=5 round: white -->", strB);
			return ;
		}  // 5 round

		if( pathLength == 15 )
		{
			snprintf(strB, colourStr_lengthMax, "#004C00");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=15: very dark green -->", strB);
			return ;
		}  // 15 closed

		if( pathLength == 25 )
		{
			snprintf(strB, colourStr_lengthMax, "#009");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=25: dark blue -->", strB);
			return ;
		}  // 25 closed

		if( pathLength == 55 )
		{
			snprintf(strB, colourStr_lengthMax, "#00F");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=55: blue -->", strB);
			return ;
		}  // 55 closed

		if( pathLength == 105 )
		{
			snprintf(strB, colourStr_lengthMax, "#F6F");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=105: pink -->", strB);
			return ;
		}  // 105 closed

		if( pathLength == 215 )
		{
			snprintf(strB, colourStr_lengthMax, "#600000");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=215: maroon -->", strB);
			return ;
		}  // 215 closed

		if( pathLength == 425 )
		{
			snprintf(strB, colourStr_lengthMax, "#090");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=425: dark green -->", strB);
			return ;
		}  // 425 closed

		if( pathLength == 855 )
		{
			snprintf(strB, colourStr_lengthMax, "#09F");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=855: light blue -->", strB);
			return ;
		}  // 855 closed

		if( pathLength == 1705 )
		{
			snprintf(strB, colourStr_lengthMax, "#F60");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength=1705: orange -->", strB);
			return ;
		}  // 1705 closed

		if( pathLength >= 3415 )
		{
			snprintf(strB, colourStr_lengthMax, "#191919");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, closed, PathLength>=3415: very dark grey -->", strB);
			return ;
		}  // >=3415 closed
	}  // Closed
	else
	{
		if( pathLength >= 84 )
		{
			snprintf(strB, colourStr_lengthMax, "#%2X0000", 128  +  ( 73 * ((int)floor(log2(pathLength) + 0.5)) ) % 128 );  // The +0.5 distinguishes the likes of 128 and 253.
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, open, PathLength=%li: shades of red -->", strB, pathLength);
			return ;
		}  // Open and long

		if( pathLength == 3  ||  pathLength == 4 )
		{
			snprintf(strB, colourStr_lengthMax, "#333");
			snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1' stroke='#000'>  <!-- Fats, open, PathLength=%li: dark grey, to give whole tiling appearance of a serrated edge -->", strB, pathLength);
			return ;
		}  // Open, 3 or 4, to give whole tiling appearance of a serrated edge.

		*isWhiteP = true;
		snprintf(strB, colourStr_lengthMax, "#FFF");
		snprintf(strA, gStr_lengthMax, "fill='%s' opacity='1'>  <!-- Fats, open PathLength=%li: white -->", strB, pathLength);
		return ;  // Open, neither long nor 3 nor 4, boringly white.

	} // Open
}  // exportColourSVG()

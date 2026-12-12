// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// exportTilings.c, in PenroseC

#include "penrose.h"
#define indentationString "\t"  // Could be replaced with something like "    ".

int fIndent(FILE* const fp, int8_t const indentDepth)
{
	int indentNum, numChars;
	for(numChars=indentNum=0;  indentNum < indentDepth;  indentNum++)
		numChars += fprintf(fp, indentationString);
	return numChars;
}


void tilings_export(
	FILE              * const fp,
	ExportFormat        const exportFormat,
	bool exportQ(ExportWhat const exprtWhat, ExportFormat const exportFormat, const Tiling * const tlngP, const unsigned long int numLinesThisFile),
	Tiling            * const tlngs,
	int8_t              const indentDepth,
	long int            const numTilings,
	unsigned long int * const numLinesThisFileP,
	unsigned long long int * const numCharsThisFileP
)
{
	long int i;
	TilingId tilingId;
	extern char scratchString[];

	for( i = 0  ;  i < scratchStringLength  ;  i++ )
		scratchString[i] = 0 ;

	if( JSON == exportFormat )
	{
		(*numCharsThisFileP) += fIndent(fp, indentDepth);  (*numCharsThisFileP) += fprintf(fp, "[\n\n\n");
		(*numLinesThisFileP) += 3;
	}


	for( tilingId = 0  ;  tilingId < numTilings;  tilingId++ )
	{
		if( tlngs[tilingId].populated  &&  exportQ(anything, exportFormat, &(tlngs[tilingId]), *numLinesThisFileP) )
		{
			tiling_export(
				fp,
				exportFormat,
				exportQ,
				&(tlngs[tilingId]),
				1 + indentDepth,
				(tilingId < numTilings - 1)  &&  tlngs[1 + tilingId].populated,  // notLast
				tilingId,
				numLinesThisFileP,
				numCharsThisFileP
			);  // tiling_export()
			(*numCharsThisFileP) += fprintf(fp, "\n\n\n");
			(*numLinesThisFileP) += 3;
		}  // export Anything
		else
			break ;
	}  // tilingId


	if( JSON == exportFormat )
	{
		(*numCharsThisFileP) += fIndent(fp, indentDepth);
		(*numCharsThisFileP) += fprintf(fp, "]\n");
		(*numLinesThisFileP) ++;
	}

	fflush(fp);
}  // tilings_export()

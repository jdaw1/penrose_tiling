// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// exportTiling.c, in PenroseC

#include "penrose.h"

void tiling_export(
	FILE* const fp,
	ExportFormat        const exportFormat,
	bool exportQ(ExportWhat const exprtWhat, ExportFormat const exportFormat, const Tiling * const tlngP, const unsigned long int numLinesThisFileP),
	Tiling            * const tlngP,
	int8_t              const indentDepth,
	bool                const notLast,
	TilingId            const tilingId,
	unsigned long int * const numLinesThisFileP,
	unsigned long long int * const numCharsThisFileP
)
{
	RhombId rhId;
	PathId pathId;
	PathStatId pathStatId;
	extern char scratchString[];
	char tempStr[128];

	if( ! exportQ(anything, exportFormat, tlngP, *numLinesThisFileP) )
		return;

	switch(exportFormat)
	{
	case PS_rhomb:
	case PS_arcs:
	case SVG_rhomb:
	case SVG_arcs:
		break;  // Not applicable here.

	case JSON:
		(*numCharsThisFileP) += fIndent(fp, indentDepth);
		(*numCharsThisFileP) += fprintf(fp, "{\n" );
		(*numLinesThisFileP) ++;

		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		seed_type_name(tempStr,  tlngP->seedType);

		snprintf(scratchString, scratchStringLength,
			"\"TilingId\":%" PRIi8   // Time local, not necessarily UTC, hence no trailing Z.
			",   \"SeedType\":\"%s\",   \"AxisAligned\":%s,     \"EdgeLength\":1,\n",
			tilingId,  tempStr,  tlngP->axisAligned ? "true" : "false"
		);  // snprintf()
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);
		(*numLinesThisFileP) += newlinesInString(scratchString);

		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		snprintf(scratchString, scratchStringLength,
			"\"NumFats\":%li,   \"NumThins\":%li,   \"NumThins_0T4F\":%li,   \"NumThins_1T3F\":%li"
			",   \"NumPathsClosed\":%li,   \"NumPathsOpen\":%li,   \"NumPathStats\":%hi,   \"BoundingPathNumVertices\":%lli,"   "\n",
			tlngP->numFats,  tlngP->numThins,  tlngP->numThins_0T4F,  tlngP->numThins_1T3F,
			tlngP->numPathsClosed,  tlngP->numPathsOpen,  tlngP->numPathStats,  tlngP->boundingPathNumVertices
		);  // snprintf()
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);
		(*numLinesThisFileP) += newlinesInString(scratchString);

		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		(*numCharsThisFileP) += fprintf(fp,
			"\"MinX_RhId\":%li,"   "  \"MaxX_RhId\":%li,"   "  \"MinY_RhId\":%li,"   "  \"MaxY_RhId\":%li,"   "\n",
			tlngP->xMin_rhId,  tlngP->xMax_rhId,  tlngP->yMin_rhId,  tlngP->yMax_rhId
		);  // fprintf()
		(*numLinesThisFileP) ++;

		snprintf(scratchString, scratchStringLength,
			"\"MinX\":%.9lf,   \"MaxX\":%.9lf,   \"MinY\":%.9lf,   \"MaxY\":%.9lf,   \"RadiusMax\":%.9lf,   \"RadiusShortOpen\":%.9lf,"  "\n",
			tlngP->rhombi[ tlngP->xMin_rhId ].xMin / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->xMax_rhId ].xMax / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->yMin_rhId ].yMin / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->yMax_rhId ].yMax / tlngP->edgeLength,
			tlngP->radiusMax                       / tlngP->edgeLength,
			tlngP->radiusShortOpen                 / tlngP->edgeLength
		);  // snprintf()
		stringClean(scratchString);
		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);
		(*numLinesThisFileP) += newlinesInString(scratchString);

		snprintf(scratchString, scratchStringLength,
			"\"DataAsOf\":\"%04d-%02d-%02dT%02d:%02d:%02d\""   // Time local, not necessarily UTC, hence no trailing Z.
			",   \"SecondsToStartExportFromStartFirstTiling\":%0.6lf,   \"SecondsToStartExportFromStartThisTiling\":%0.6lf,   \"InternalToC_EdgeLength\":%.16E"
			",   \"FileTimeString\":\"%s\",\n",
			(1900 + tlngP->timeData->tm_year),  (1 + tlngP->timeData->tm_mon),  tlngP->timeData->tm_mday,
			tlngP->timeData->tm_hour,  tlngP->timeData->tm_min,  tlngP->timeData->tm_sec,
			tlngP->SecondsToStartExportFromStartFirstTiling,  tlngP->SecondsToStartExportFromStartThisTiling,   tlngP->edgeLength,
			tlngP->timeString
		);  // snprintf()
		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);
		(*numLinesThisFileP) += newlinesInString(scratchString);

		snprintf(scratchString, scratchStringLength,
			"\"Licence\":\"%s\",   \"URL\":\"%s\",  \"Author\":\"%s\",\n",
			TextLicence, TextURL, TextAuthor
		);  // snprintf()
		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);
		(*numLinesThisFileP) += newlinesInString(scratchString);

		(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
		(*numCharsThisFileP) += fprintf(fp,
			"\"InternalToC_NumForWhichMallocd_Rhombi\":%li,   \"InternalToC_NumForWhichMallocd_Paths\":%li,   \"InternalToC_NumForWhichMallocd_PathStats\":%hi,"
			"   \"InternalToC_sizeof_Rhombus\":%zu,   \"InternalToC_sizeof_Path\":%zu,   \"InternalToC_sizeof_PathStats\":%zu,"
			"   \"PersistentSumSimple_malloc\":%zu,\n",
			tlngP->rhombi_NumMax,  tlngP->path_NumMax,  tlngP->pathStats_NumMax,
			sizeof(Rhombus),  sizeof(Path),  sizeof(PathStats),
			tlngP->mallocsPersistentSumSimple
		);  // fprintf()
		(*numLinesThisFileP) ++;

		if( exportQ(pathStats, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "\"PathStats\":[\n");
			(*numLinesThisFileP) ++;
			for( pathStatId = 0  ;  pathStatId < tlngP->numPathStats  ;  pathStatId++ )
				pathStat_export(fp,
					exportFormat,
					tlngP,
					&(tlngP->pathStat[pathStatId]),
					indentDepth,
					(pathStatId < tlngP->numPathStats - 1),
					numLinesThisFileP,
					numCharsThisFileP
				);  // pathStat_export()
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "]");
		}  // if export pathStats

		if( exportQ(paths, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, ",\n");
			(*numLinesThisFileP) ++;
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "\"Paths\":[\n");
			(*numLinesThisFileP) ++;
			for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
			{
				(*numCharsThisFileP) += fIndent(fp, 2 + indentDepth);
				path_export(fp,
					exportFormat, tlngP, &(tlngP->path[pathId]),
					(pathId < tlngP->numPathsClosed + tlngP->numPathsOpen - 1),
					numLinesThisFileP, numCharsThisFileP
				);  // path_export()
				(*numCharsThisFileP) += fprintf(fp, "\n");
				(*numLinesThisFileP) ++;
			}  // pathId
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "]");
		}  // if export Paths

		if( exportQ(rhombi, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, ",\n");
			(*numLinesThisFileP) ++;
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "\"Rhombi\":[\n");
			(*numLinesThisFileP) ++;
			for(rhId=0;  rhId < tlngP->numFats + tlngP->numThins;  rhId++)
			{
				(*numCharsThisFileP) += fIndent(fp, 2 + indentDepth);
				rhombus_export( fp, exportFormat, tlngP,  &(tlngP->rhombi[rhId]),  (rhId < tlngP->numFats + tlngP->numThins - 1), numCharsThisFileP);
				(*numCharsThisFileP) += fprintf(fp, "\n");
				(*numLinesThisFileP) ++;
			}  // rhId

			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "]");
		}  // if exportRhombi

		if( exportQ(boundingPath, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, ",\n");
			(*numLinesThisFileP) ++;
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "\"RhombiBoundingPath\":[\n");
			(*numLinesThisFileP) ++;
			tiling_export_PaintBoundary(fp,
				JSON,
				tlngP,
				2 + indentDepth,
				numLinesThisFileP,
				numCharsThisFileP
			);  // tiling_export_PaintBoundary()
			(*numCharsThisFileP) += fIndent(fp, 1 + indentDepth);
			(*numCharsThisFileP) += fprintf(fp, "]");
		}  // if boundingPath

		(*numCharsThisFileP) += fprintf(fp, "\n");
		(*numLinesThisFileP) ++;

		(*numCharsThisFileP) += fIndent(fp, indentDepth);
		(*numCharsThisFileP) += fprintf(fp, notLast ? "},\n" : "}\n");
		(*numLinesThisFileP) ++;

		break;  // from JSON  (inside tiling_export)


	case TSV:
		// These strings are intended to be unique range names for creation and use within Excel (Formula > Defined Names > Create from Selection).
		(*numCharsThisFileP) += fprintf(fp,
			"T_%02"   PRIi8 ".TilingId"       "\tT_%02" PRIi8 ".SeedType"     "\tT_%02" PRIi8 ".AxisAligned"    "\tT_%02" PRIi8 ".EdgeLength"
			"\tT_%02" PRIi8 ".NumFats"        "\tT_%02" PRIi8 ".NumThins"     "\tT_%02" PRIi8 ".NumThins_0T4F"  "\tT_%02" PRIi8 ".NumThins_1T3F"
			"\tT_%02" PRIi8 ".NumPathsClosed" "\tT_%02" PRIi8 ".NumPathsOpen" "\tT_%02" PRIi8 ".NumPathStats"   "\tT_%02" PRIi8 ".BoundingPathNumVertices"
			"\tT_%02" PRIi8 ".MinX_RhId"      "\tT_%02" PRIi8 ".MaxX_RhId"    "\tT_%02" PRIi8 ".MinY_RhId"      "\tT_%02" PRIi8 ".MaxY_RhId"
			"\tT_%02" PRIi8 ".MinX"           "\tT_%02" PRIi8 ".MaxX"         "\tT_%02" PRIi8 ".MinY"           "\tT_%02" PRIi8 ".MaxY"      "\tT_%02" PRIi8 ".RadiusMax"      "\tT_%02" PRIi8 ".RadiusShortOpen"
			"\tT_%02" PRIi8 ".DataAsOf"                "\tT_%02" PRIi8 ".SecondsToStartExportFromStartFirstTiling" "\tT_%02" PRIi8 ".SecondsToStartExportFromStartThisTiling" "\tT_%02" PRIi8 ".FileTimeString"
			"\tT_%02" PRIi8 ".InternalToC_EdgeLength"  "\tT_%02" PRIi8 ".Licence"                    "\tT_%02" PRIi8 ".URL"                        "\tT_%02" PRIi8 ".Author"
			"\tT_%02" PRIi8 ".InternalToC_NumForWhichMallocd_Rhombi"  "\tT_%02" PRIi8 ".InternalToC_NumForWhichMallocd_Paths"  "\tT_%02" PRIi8 ".InternalToC_NumForWhichMallocd_PathStats"
			"\tT_%02" PRIi8 ".InternalToC_sizeof_Rhombus"  "\tT_%02" PRIi8 ".InternalToC_sizeof_Path"  "\tT_%02" PRIi8 ".InternalToC_sizeof_PathStats"
			"\tT_%02" PRIi8 ".PersistentSumSimple_malloc"
			"\n",
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,
			tlngP->tilingId
		);  // fprintf()
		(*numLinesThisFileP) ++;

		seed_type_name(tempStr,  tlngP->seedType);
		(*numCharsThisFileP) += fprintf(fp,
			"%" PRIi8 "\t%s"  "\t%s"  "\t1",
			tilingId,
			tempStr,
			tlngP->axisAligned ? "TRUE" : "FALSE"
		);  // fprintf()
		(*numCharsThisFileP) += fprintf(fp,
			"\t%li"    "\t%li"    "\t%li"    "\t%li"
			"\t%li"    "\t%li"    "\t%hi"    "\t%lli"
			"\t%li"    "\t%li"    "\t%li"    "\t%li",
			tlngP->numFats,  tlngP->numThins,  tlngP->numThins_0T4F,  tlngP->numThins_1T3F,
			tlngP->numPathsClosed,  tlngP->numPathsOpen,  tlngP->numPathStats,  tlngP->boundingPathNumVertices,
			tlngP->xMin_rhId,  tlngP->xMax_rhId,  tlngP->yMin_rhId,  tlngP->yMax_rhId
		);  // fprintf()
		snprintf(scratchString, scratchStringLength,
			"\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf",
			tlngP->rhombi[ tlngP->xMin_rhId ].xMin / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->xMax_rhId ].xMax / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->yMin_rhId ].yMin / tlngP->edgeLength,
			tlngP->rhombi[ tlngP->yMax_rhId ].yMax / tlngP->edgeLength,
			tlngP->radiusMax                       / tlngP->edgeLength,
			tlngP->radiusShortOpen                 / tlngP->edgeLength
		);  // snprintf()
		stringClean(scratchString);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);

		(*numCharsThisFileP) += fprintf(fp,
			"\t%04d-%02d-%02dT%02d:%02d:%02d"
			"\t%0.6lf"  "\t%0.6lf"   "\t%s"
			"\t%.16E"   "\t%s"    "\t%s"    "\t%s",
			(1900 + tlngP->timeData->tm_year),  (1 + tlngP->timeData->tm_mon),  tlngP->timeData->tm_mday,
			tlngP->timeData->tm_hour,  tlngP->timeData->tm_min,  (int)(tlngP->timeData->tm_sec),
			tlngP->SecondsToStartExportFromStartFirstTiling,  tlngP->SecondsToStartExportFromStartThisTiling,  tlngP->timeString,
			tlngP->edgeLength,  TextLicence,  TextURL,  TextAuthor
		);  // fprintf()

		(*numCharsThisFileP) += fprintf(fp,
			"\t%li"   "\t%li"   "\t%hi"   "\t%zu"   "\t%zu"   "\t%zu"   "\t%zu",
			tlngP->rhombi_NumMax,  tlngP->path_NumMax,  tlngP->pathStats_NumMax,
			sizeof(Rhombus),  sizeof(Path),  sizeof(PathStats),  tlngP->mallocsPersistentSumSimple
		);  // fprintf()

		(*numCharsThisFileP) += fprintf(fp, "\n\n");
		(*numLinesThisFileP) += 2;

		if( tlngP->numPathStats > 0  &&  exportQ(pathStats, exportFormat, tlngP, *numLinesThisFileP) )
		{
			pathStat_export(fp, exportFormat, tlngP, (PathStats *)NULL, indentDepth, false, numLinesThisFileP, numCharsThisFileP);  // NULL pointer to Rhombus means print just header, no data.
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			for(pathStatId = 0  ;  pathStatId < tlngP->numPathStats  ;  pathStatId++ )
			{
				pathStat_export(
					fp,
					exportFormat,
					tlngP,
					&(tlngP->pathStat[pathStatId]),
					indentDepth,
					(pathStatId < tlngP->numPathStats - 1),
					numLinesThisFileP, numCharsThisFileP
				);  // pathStat_export()
				(*numCharsThisFileP) += fprintf(fp, "\n");
				(*numLinesThisFileP) ++;
			}  // pathStatId
		}  // if ... exportQ(pathStats, ...)

		if( tlngP->numPathsClosed + tlngP->numPathsOpen > 0  &&  exportQ(paths, exportFormat, tlngP, *numLinesThisFileP) )
		{
			path_export(fp, exportFormat, tlngP, (Path *)NULL, false, numLinesThisFileP, numCharsThisFileP);  // NULL pointer to Path means print just header, no data.
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
			{
				path_export(fp,
					exportFormat, tlngP, &(tlngP->path[pathId]),
					(pathId < tlngP->numPathsClosed + tlngP->numPathsOpen - 1),
					numLinesThisFileP, numCharsThisFileP
				);  // pathStat_export()
				(*numCharsThisFileP) += fprintf(fp, "\n");
				(*numLinesThisFileP) ++;
			}  // pathId
		}  // if ... exportQ(Paths, ...)

		if( (tlngP->numThins > 0 || tlngP->numFats > 0)  &&  exportQ(rhombi, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			rhombus_export(fp, exportFormat, tlngP, (Rhombus *)NULL, false, numCharsThisFileP);  // NULL pointer to Rhombus means print just header, no data.
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			for(rhId=0;  rhId < tlngP->numFats + tlngP->numThins;  rhId++)
			{
				rhombus_export(fp, exportFormat, tlngP, &(tlngP->rhombi[rhId]), (rhId < tlngP->numFats + tlngP->numThins - 1), numCharsThisFileP);
				(*numCharsThisFileP) += fprintf(fp, "\n");
				(*numLinesThisFileP) ++;
			}  // rhId
		}  // if ... exportQ(Rhombi, ...)


		if( (tlngP->numThins > 0 || tlngP->numFats > 0)  &&  exportQ(boundingPath, exportFormat, tlngP, *numLinesThisFileP) )
		{
			(*numCharsThisFileP) += fprintf(fp, "\n");
			(*numLinesThisFileP) ++;
			tiling_export_PaintBoundary(
				fp,
				TSV,
				tlngP,
				0,
				numLinesThisFileP,
				numCharsThisFileP
			);  // tiling_export_PaintBoundary()
		}  // boundingPath

		(*numCharsThisFileP) += fprintf(fp, "\n\n\n");
		(*numLinesThisFileP) += 3;

		// One more than longest row, for ease of navigation within Excel.
		int i;
		for( i = 0  ;  i < 38  ;  i++ )
			(*numCharsThisFileP) += fprintf(fp,
				"%s# End tilingId=%02" PRIi8 " #",
				i>0?"\t":"",   tlngP->tilingId
			);  // fprintf()

		(*numCharsThisFileP) += fprintf(fp, "\n");
		(*numLinesThisFileP) ++;

		break;  // from TSV  (inside tiling_export)

	}  // switch(exportFormat)


	fflush(fp);
}  // tiling_export

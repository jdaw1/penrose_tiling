// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// exportPath.c, in PenroseC

#include "penrose.h"

// If exportFormat==TSV && NULL==rhP, then output header row not data.
void path_export(
	FILE              * const fp,
	ExportFormat        const exportFormat,
	Tiling const      * const tlngP,
	Path const        * const pathP,
	bool                const notLast,
	unsigned long int * const numLinesThisFileP,
	unsigned long long int * const numCharsThisFileP
)
{
	extern char scratchString[];

	switch(exportFormat)
	{
	case PS_rhomb:
	case PS_arcs:
	case SVG_rhomb:
	case SVG_arcs:
		break;  // Not applicable here.


	case JSON:
		if( NULL == pathP )
			break ;  // from PS  (inside path_export, NULL == pathP)
		(*numCharsThisFileP) += fprintf(fp,
			"{ \"PathId\":%li,  \"Closed\":%s,  \"Length\":%li",
			pathP->pathId,  pathP->pathClosed?"true":"false",  pathP->pathLength
		);  // fprintf()
		if( pathP->pathClosed  &&  5 == pathP->pathLength )
			(*numCharsThisFileP) += fprintf(fp, ",  \"Pointy\":%s", pathP->pointy?"true":"false");
		(*numCharsThisFileP) += fprintf(fp,
			",  \"Rank\":%" PRIi8,
			pathRank(pathP->pathClosed,  pathP->pathLength,  pathP->pointy)
		);
		(*numCharsThisFileP) += fprintf(fp,  ",  \"PathStatId\":%hi",  pathP->pathStatId);
		if( pathP->pathClosed)
			(*numCharsThisFileP) += fprintf(fp,  ",  \"ArcLoopGood\":%s",  pathP->arcLoopGood?"true":"false");
		
		snprintf(scratchString, scratchStringLength,
			",  \"MinX\":%.9lf,  \"MaxX\":%.9lf,  \"MinY\":%.9lf,  \"MaxY\":%.9lf",
			tlngP->rhombi[ pathP->xMin_rhId ].xMin / tlngP->edgeLength,
			tlngP->rhombi[ pathP->xMax_rhId ].xMax / tlngP->edgeLength,
			tlngP->rhombi[ pathP->yMin_rhId ].yMin / tlngP->edgeLength,
			tlngP->rhombi[ pathP->yMax_rhId ].yMax / tlngP->edgeLength
		);  // snprintf()
		stringClean(scratchString);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);

		(*numCharsThisFileP) += fprintf(fp,  ",  \"RhId_PathStart\":%li", pathP->rhId_PathCentreClosest);

		if( pathP->pathClosed)
		{
			(*numCharsThisFileP) += fprintf(fp, ",  \"RhId_PathCentreFurthest\":%li", pathP->rhId_PathCentreFurthest);
			if( pathP->insideThis_NumThins > 0 )  // condition should be equivalent to  pathClosed && pathLength >= 15, or to pathP->rhId_ThinWithin_First <= pathP->rhId_ThinWithin_Last, or Rank >= 3
				(*numCharsThisFileP) += fprintf(fp,
					",  \"RhId_ThinWithin_First\":%li,  \"RhId_ThinWithin_Last\":%li",
					pathP->rhId_ThinWithin_First, pathP->rhId_ThinWithin_Last
				);  // fprintf()

			if( pathP->pathId_ShortestOuter >= 0 )
				(*numCharsThisFileP) += fprintf(fp,  ",  \"PathId_ShortestOuter\":%li",  pathP->pathId_ShortestOuter);

			snprintf(scratchString, scratchStringLength,
				",  \"Orient\":%.9lf,  \"CentreX\":%.9lf,  \"CentreY\":%.9lf,  \"RadiusMin\":%.9lf,  \"RadiusMax\":%.9lf",
				pathP->orientationDegrees,
				pathP->centre.x  / tlngP->edgeLength,
				pathP->centre.y  / tlngP->edgeLength,
				pathP->radiusMin / tlngP->edgeLength,
				pathP->radiusMax / tlngP->edgeLength
			);  // snprintf()
			stringClean(scratchString);
			(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);

			(*numCharsThisFileP) += fprintf(fp,
				",  \"InsideThis_NumFats\":%li,  \"InsideThis_NumThins\":%li,  \"InsideDeep_NumFats\":%li,  \"InsideDeep_NumThins\":%li",
				pathP->insideThis_NumFats, pathP->insideThis_NumThins, pathP->insideDeep_NumFats, pathP->insideDeep_NumThins
			);  // fprintf()
		}  // Closed
		else
		{
			// Open
			(*numCharsThisFileP) += fprintf(fp, ",  \"RhId_OpenPathEnd\":%li", pathP->rhId_openPathEnd);
		}  // Open
			
		(*numCharsThisFileP) += fprintf(fp, "}%s",  notLast?",":"");

		break;  // from JSON  (inside path_export)


	case TSV:
		if( NULL == pathP )
		{
			// No data, just headers. Header code here to be near to the data-outputting code.
			// These strings are intended to be unique range names for creation and use within Excel (Formula > Defined Names > Create from Selection).
			(*numCharsThisFileP) += fprintf(fp, "\n"
				"Pth_%02" PRIi8 ".TilingId"  "\tPth_%02" PRIi8 ".PathId"  "\tPth_%02" PRIi8 ".Closed"  "\tPth_%02" PRIi8 ".Length"  "\tPth_%02" PRIi8 ".Pointy"  "\tPth_%02" PRIi8 ".Rank"
				"\tPth_%02" PRIi8 ".PathStatId"  "\tPth_%02" PRIi8 ".ArcLoopGood"
				"\tPth_%02" PRIi8 ".MinX"  "\tPth_%02" PRIi8 ".MaxX"  "\tPth_%02" PRIi8 ".MinY"  "\tPth_%02" PRIi8 ".MaxY"
				"\tPth_%02" PRIi8 ".RhId_PathStart"  "\tPth_%02" PRIi8 ".RhId_OpenPathEnd"  "\tPth_%02" PRIi8 ".RhId_PathCentreFurthest"  // Beyond here only if closed
				"\tPth_%02" PRIi8 ".RhId_ThinWithin_First"   "\tPth_%02" PRIi8 ".RhId_ThinWithin_Last"  "\tPth_%02" PRIi8 ".PathId_ShortestOuter"
				"\tPth_%02" PRIi8 ".Orient"  "\tPth_%02" PRIi8 ".CentreX"  "\tPth_%02" PRIi8 ".CentreY"  "\tPth_%02" PRIi8 ".RadiusMin"  "\tPth_%02" PRIi8 ".RadiusMax"
				"\tPth_%02" PRIi8 ".InsideThis_NumFats"  "\tPth_%02" PRIi8 ".InsideThis_NumThins"  "\tPth_%02" PRIi8 ".InsideDeep_NumFats"  "\tPth_%02" PRIi8 ".InsideDeep_NumThins",
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, // TilingId ... Rank
				tlngP->tilingId, tlngP->tilingId,                                                                     // PathStatId, ArcLoopGood
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,                                   // MinX ... MaxY
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,                                                    // RhPathStart ... RhPathCentreFurthest
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,                                                    // RhThinWithin_First ... PathId_ShortestOuter
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId,                  // Orient ... RadiusMax
				tlngP->tilingId, tlngP->tilingId, tlngP->tilingId, tlngP->tilingId                                    // InsideThis_NumFats ... InsideDeep_NumThins
			);  // fprintf()
			(*numLinesThisFileP) ++;
			break ;  // from TSV  (inside path_export, NULL == pathP)
		}  // if( NULL == pathP )

		(*numCharsThisFileP) += fprintf(fp,
			"%" PRIi8  "\t%li"  "\t%s"  "\t%li"  // tilingId, pathId, pathClosed, pathLength
			"\t%s"  // pointy
			"\t%" PRIi8  // pathRank()
			"\t%hi"  "\t%s",  // pathStatId, arcLoopGood
			tlngP->tilingId,  pathP->pathId,  pathP->pathClosed?"TRUE":"FALSE",  pathP->pathLength,
			( (5 == pathP->pathLength  &&  pathP->pathClosed) ? (pathP->pointy?"TRUE":"FALSE") : "#N/A" ),  // #N/A as Excel awkward about CountIfs() blanks.
			pathRank(pathP->pathClosed,  pathP->pathLength,  pathP->pointy),
			pathP->pathStatId, pathP->arcLoopGood?"TRUE":"FALSE"
		);  // fprintf()

		snprintf(scratchString, scratchStringLength,
			"\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf",
			tlngP->rhombi[ pathP->xMin_rhId ].xMin / tlngP->edgeLength,
			tlngP->rhombi[ pathP->xMax_rhId ].xMax / tlngP->edgeLength,
			tlngP->rhombi[ pathP->yMin_rhId ].yMin / tlngP->edgeLength,
			tlngP->rhombi[ pathP->yMax_rhId ].yMax / tlngP->edgeLength
		);  // snprintf()
		stringClean(scratchString);
		(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);

		(*numCharsThisFileP) += fprintf(fp, "\t%li", pathP->rhId_PathCentreClosest);

		if( pathP->pathClosed )
		{
			(*numCharsThisFileP) += fprintf(fp, "\t#N/A"  "\t%li", pathP->rhId_PathCentreFurthest);  // #N/A is rhId_openPathEnd

			if( pathP->insideDeep_NumThins > 0 )  // condition should be equivalent to pathP->rhId_ThinWithin_First <= pathP->rhId_ThinWithin_Last, or to pathP->pathLength >= 15
				(*numCharsThisFileP) += fprintf(fp,  "\t%li\t%li",  pathP->rhId_ThinWithin_First,  pathP->rhId_ThinWithin_Last);
			else
				(*numCharsThisFileP) += fprintf(fp,  "\t#N/A\t#N/A");

			if( pathP->pathId_ShortestOuter >= 0 )
				(*numCharsThisFileP) += fprintf(fp, "\t%li", pathP->pathId_ShortestOuter) ;
			else
				(*numCharsThisFileP) += fprintf(fp, "\t#N/A") ;

			snprintf(scratchString, scratchStringLength,
				"\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf"  "\t%.9lf",
				pathP->orientationDegrees,
				pathP->centre.x  / tlngP->edgeLength,
				pathP->centre.y  / tlngP->edgeLength,
				pathP->radiusMin / tlngP->edgeLength,
				pathP->radiusMax / tlngP->edgeLength
			);  // snprintf()
			stringClean(scratchString);
			(*numCharsThisFileP) += fprintf(fp, "%s", scratchString);

			(*numCharsThisFileP) += fprintf(fp,
				"\t%li\t%li\t%li\t%li",
				pathP->insideThis_NumFats,
				pathP->insideThis_NumThins,
				pathP->insideDeep_NumFats,
				pathP->insideDeep_NumThins
			);  // fprintf()
		}  // Closed
		else  // Open
		{
			(*numCharsThisFileP) += fprintf(fp,
				"\t%li"
				"\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A\t#N/A",
				pathP->rhId_openPathEnd
			);  // fprintf()
		}  // Open

		break;  // from TSV  (inside path_export, pathP has data)

	}  // switch(exportFormat)
}  // path_export

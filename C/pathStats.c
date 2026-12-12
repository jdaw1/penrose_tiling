// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// pathStats.c, in PenroseC

#include "penrose.h"

void pathStats_populate(Tiling * const tlngP)
{
	PathId          pathId;
	PathStatId      pathStatId;
	PathStats * pathStatP;
	bool            pathTypeFound;
	Path          * pathP;

	tlngP->pathStats_NumMax = (PathStatId)(1
		+ min_2(ceil(log2(1 + tlngP->numPathsClosed) * 8),  tlngP->numPathsClosed)  // 0 --> 0, 27 --> 27, 28 --> 27, 29 --> 28, 30 --> 28, 31 --> 28, 32 --> 28, 46 --> 31, 66 --> 34,
		+ min_2(ceil(log2(1 + tlngP->numPathsOpen  ) * 8),  tlngP->numPathsOpen  )  // 94 --> 37, 133 --> 40, 189 --> 42, 268 --> 45, 380 --> 48, 538 --> 51, 761 --> 54, 1077 --> 56
	);

	{  // scope mallocThis
		size_t const mallocThis = (size_t)tlngP->pathStats_NumMax  *  (size_t)sizeof(PathStats);
		tlngP->pathStat = malloc(mallocThis);
		if(NULL == tlngP->pathStat)
		{
			fprintf(stderr,
				"pathStats_populate(): !!! NULL == tlngP->pathStat !!!, with tilingId=%" PRIi8 ", pathStats_NumMax = %hi, mallocThis = %zu ~= %0.3lf GiB \n",
				tlngP->tilingId,  tlngP->pathStats_NumMax,  mallocThis,  (double)mallocThis / 1024.0 / 1024.0 / 1024.0
			);
			fflush(stderr);
			exit( EXIT_FAILURE );
		}  // NULL == tlngP->pathStat
		tlngP->mallocsPersistentSumSimple += mallocThis;
	}  // scope mallocThis

	tlngP->numPathStats = 0;

	for( pathStatId = 0  ;  pathStatId < tlngP->pathStats_NumMax  ;  pathStatId++ )
	{
		pathStatP = &(tlngP->pathStat[ pathStatId ]);
		pathStatP->pathStatId = pathStatId;
		pathStatP->pathClosed = false;
		pathStatP->pathLength = -1;
		pathStatP->pointy = false;
		pathStatP->pathRank = -2;  // -1 is open, -2 undefined.
		pathStatP->numPaths = 0;
		pathStatP->pathId_First = -1;  // ==> invalid.
		pathStatP->pathId_Last  = -1;  // ==> invalid.
		pathStatP->insideThis_MaxNumFats = -1;
		pathStatP->insideDeep_MaxNumFats = -1;
		pathStatP->insideThis_MaxNumThins = -1;
		pathStatP->insideDeep_MaxNumThins = -1;
		pathStatP->insideThis_MaxNumFats_Num = -1;
		pathStatP->insideDeep_MaxNumFats_Num = -1;
		pathStatP->insideThis_MaxNumThins_Num = -1;
		pathStatP->insideDeep_MaxNumThins_Num = -1;
		pathStatP->radiusMin = DBL_MAX;
		pathStatP->radiusMax = -1;
		pathStatP->widthMax  = -1;
		pathStatP->heightMax = -1;
	}  // for( pathStatId ... )
	
	if( tlngP->path == NULL  ||  tlngP->numPathsClosed + tlngP->numPathsOpen == 0 )
		return;

	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId ++ )
	{
		pathP = &(tlngP->path[pathId]);
		pathTypeFound = false;
		for( pathStatId = 0  ;  pathStatId < tlngP->numPathStats  ;  pathStatId++ )
			if( pathP->pathClosed == tlngP->pathStat[pathStatId].pathClosed
			&&  pathP->pathLength == tlngP->pathStat[pathStatId].pathLength
			&&  ( pathP->pathLength != 5  ||  !(pathP->pathClosed)  ||  pathP->pointy == tlngP->pathStat[pathStatId].pointy )  )
				{pathTypeFound = true;   break;}  // Matching
		
		if( pathTypeFound )
		{
			double temp;
			
			pathStatP = &(tlngP->pathStat[ pathStatId ]);
			pathP->pathStatId = pathStatId;
			(pathStatP->numPaths) ++ ;
			
			if(pathStatP->insideThis_MaxNumFats  < pathP->insideThis_NumFats )
				{pathStatP->insideThis_MaxNumFats  = pathP->insideThis_NumFats ;  pathStatP->insideThis_MaxNumFats_Num  = 1;}
			else if( pathStatP->insideThis_MaxNumFats  == pathP->insideThis_NumFats  )
				(pathStatP->insideThis_MaxNumFats_Num) ++;

			if( pathStatP->insideDeep_MaxNumFats  < pathP->insideDeep_NumFats  )
				{pathStatP->insideDeep_MaxNumFats  = pathP->insideDeep_NumFats ;  pathStatP->insideDeep_MaxNumFats_Num  = 1;}
			else if( pathStatP->insideDeep_MaxNumFats  == pathP->insideDeep_NumFats  )
				(pathStatP->insideDeep_MaxNumFats_Num) ++;

			if( pathStatP->insideThis_MaxNumThins < pathP->insideThis_NumThins )
				{pathStatP->insideThis_MaxNumThins = pathP->insideThis_NumThins;  pathStatP->insideThis_MaxNumThins_Num = 1;}
			else if( pathStatP->insideThis_MaxNumThins == pathP->insideThis_NumThins )
				(pathStatP->insideThis_MaxNumThins_Num) ++;

			if( pathStatP->insideDeep_MaxNumThins < pathP->insideDeep_NumThins )
				{pathStatP->insideDeep_MaxNumThins = pathP->insideDeep_NumThins;  pathStatP->insideDeep_MaxNumThins_Num = 1;}
			else if( pathStatP->insideDeep_MaxNumThins == pathP->insideDeep_NumThins )
				(pathStatP->insideDeep_MaxNumThins_Num) ++;
			
			if(pathStatP->radiusMin > pathP->radiusMin) pathStatP->radiusMin = pathP->radiusMin;
			if(pathStatP->radiusMax < pathP->radiusMax) pathStatP->radiusMax = pathP->radiusMax;
			
			temp = tlngP->rhombi[ pathP->xMax_rhId ].xMax - tlngP->rhombi[ pathP->xMin_rhId ].xMin;  if(pathStatP->widthMax  < temp)  pathStatP->widthMax  = temp;
			temp = tlngP->rhombi[ pathP->yMax_rhId ].yMax - tlngP->rhombi[ pathP->yMin_rhId ].yMin;  if(pathStatP->heightMax < temp)  pathStatP->heightMax = temp;
			
			if( pathStatP->pathId_First < 0 )
				pathStatP->pathId_First = pathId;
			else
				if( pathStatP->pathId_First > pathId )
					pathStatP->pathId_First = pathId;

			if( pathStatP->pathId_Last < 0 )
				pathStatP->pathId_Last = pathId;
			else
				if( pathStatP->pathId_Last < pathId )
					pathStatP->pathId_Last = pathId;
		}  // pathTypeFound
		else
		{
			// New PathStat
			pathStatId = tlngP->numPathStats;
			if( pathStatId >= tlngP->pathStats_NumMax )
			{
				fprintf(stderr, "pathStats_populate(): !!! pathStatId >= pathStats_NumMax=%hi; tilingId=%" PRIi8 "\n", tlngP->pathStats_NumMax, tlngP->tilingId);
				fflush(stderr);
				exit(EXIT_FAILURE);
			}  // pathStatId >= tlngP->pathStats_NumMax
			
			pathStatP = &(tlngP->pathStat[pathStatId]);
			
			pathP->pathStatId = pathStatId;
			pathStatP->pathStatId = pathStatId;
			pathStatP->pathClosed = pathP->pathClosed;
			pathStatP->pathLength = pathP->pathLength;
			pathStatP->pointy = (pathP->pathLength == 5  &&  pathP->pathClosed)  ?  pathP->pointy  :  false ;
			pathStatP->pathRank = pathRank(pathStatP->pathClosed,  pathStatP->pathLength,  pathStatP->pointy) ;
			pathStatP->numPaths = 1 ;
			pathStatP->pathId_First = pathId ;
			pathStatP->pathId_Last  = pathId ;
			pathStatP->insideThis_MaxNumFats  = pathP->insideThis_NumFats ;
			pathStatP->insideDeep_MaxNumFats  = pathP->insideDeep_NumFats ;
			pathStatP->insideThis_MaxNumThins = pathP->insideThis_NumThins;
			pathStatP->insideDeep_MaxNumThins = pathP->insideDeep_NumThins;
			pathStatP->insideThis_MaxNumFats_Num   = 1;
			pathStatP->insideDeep_MaxNumFats_Num   = 1;
			pathStatP->insideThis_MaxNumThins_Num  = 1;
			pathStatP->insideDeep_MaxNumThins_Num  = 1;
			pathStatP->radiusMin = pathP->radiusMin;
			pathStatP->radiusMax = pathP->radiusMax;
			pathStatP->widthMax  = tlngP->rhombi[ pathP->xMax_rhId ].xMax  -  tlngP->rhombi[ pathP->xMin_rhId ].xMin;
			pathStatP->heightMax = tlngP->rhombi[ pathP->yMax_rhId ].yMax  -  tlngP->rhombi[ pathP->yMin_rhId ].yMin;
			
			(tlngP->numPathStats) ++ ;
		}  // pathTypeFound
	}  // for( pathId ... )
	
	pathStats_sort(tlngP);
	
}  // pathStats_populate()

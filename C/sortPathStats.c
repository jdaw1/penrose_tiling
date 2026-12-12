// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// sortPathStats.c, in PenroseC

#include "penrose.h"


int PathStatsGt(
	PathStats const * const psP0,
	PathStats const * const psP1
)
{
	if(psP0->pathClosed != psP1->pathClosed )
		return( psP0->pathClosed ? -1 : +1 ) ;

	if(psP0->pathLength < psP1->pathLength )
		return +1 ;
	if(psP0->pathLength > psP1->pathLength )
		return -1 ;

	if(5 == psP0->pathLength  &&  psP0->pathClosed)
	{
		if( psP0->pointy  &&  !psP1->pointy )
			return -1 ;
		if( psP1->pointy  &&  !psP0->pointy )
			return +1 ;
	}

	return 0;
}  // PathStatsGt()



void pathStats_sort(Tiling * const tlngP)
{
	PathStatId pathStatId, *pathStatIdsNew;
	PathId     pathId;

	qsort( tlngP->pathStat,  tlngP->numPathStats,  sizeof (tlngP->pathStat[0]),  (int(*)(const void * const,const void * const)) &PathStatsGt );

	{  // scope mallocThis
		size_t const mallocThis = (size_t)tlngP->numPathStats * (size_t)sizeof(pathStatId);
		pathStatIdsNew  = malloc( mallocThis );
		if( NULL == pathStatIdsNew )
		{
			fprintf(stderr,
				"pathStats_sort(): !!! NULL == pathStatIdsNew !!!, with tilingId=%" PRIi8
				", numPathStats = %hi, sizeof(PathStatId) = %zu, mallocThis = %zu ~= %0.3lf MiB \n",
				tlngP->tilingId,  tlngP->numPathStats,  sizeof(PathStatId),  mallocThis,  (double)mallocThis / 1024.0 / 1024.0
			);
			fflush(stderr);
			exit(EXIT_FAILURE);
		}  // if( NULL == pathStatIdsNew )
	}  // scope mallocThis

	for( pathStatId = 0  ;  pathStatId < tlngP->numPathStats  ;  pathStatId++ )
	{
		pathStatIdsNew[ tlngP->pathStat[pathStatId].pathStatId ] = pathStatId;
		tlngP->pathStat[pathStatId].pathStatId = pathStatId;
	}

	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
		tlngP->path[pathId].pathStatId = pathStatIdsNew[ tlngP->path[pathId].pathStatId ];

	free(pathStatIdsNew);
	pathStatIdsNew = NULL;
}  // pathStats_sort()

// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// sortPaths.c, in PenroseC

#include "penrose.h"

int pathGt_ByClosedEtc(
	Path const * const pathP0,
	Path const * const pathP1
)
{
	if( pathP0->pathClosed != pathP1->pathClosed )  return (pathP0->pathClosed ? -1 : +1);  // Closed paths earlier
	if( pathP0->pathLength >  pathP1->pathLength )  return -1 ;  // Longer paths earlier
	if( pathP0->pathLength <  pathP1->pathLength )  return +1 ;  // Shorter paths later
	if( pathP0->pathClosed  &&  5 == pathP0->pathLength  &&  pathP0->pointy != pathP1->pointy )
		return (pathP0->pointy ? -1 : +1);
	if( pathP0->centre.y   <  pathP1->centre.y   )  return -1 ;  // Lower path Ys earlier.
	if( pathP0->centre.y   >  pathP1->centre.y   )  return +1 ;  // Higher path Ys later
	if( pathP0->centre.x   <  pathP1->centre.x   )  return -1 ;  // Left paths earlier
	if( pathP0->centre.x   >  pathP1->centre.x   )  return +1 ;  // Right paths later
	return 0;  // pathP0 == pathP1
}  // pathGt_ByClosedEtc()


void paths_sort(Tiling * const tlngP,  int orderedFn(const Path * const, const Path * const) )
{
	PathId     pathId, *pathIdsNew;
	PathStatId pathStatId;
	RhombId    rhId_This;

	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
		tlngP->path[pathId].pathId = pathId;

	qsort( tlngP->path,  tlngP->numPathsClosed + tlngP->numPathsOpen,  sizeof (tlngP->path[0]),  (int(*)(const void * const,const void * const)) orderedFn );

	{  // scope mallocThis
		size_t const mallocThis = ((size_t)tlngP->numPathsClosed + (size_t)tlngP->numPathsOpen)  *  (size_t)sizeof(PathId);
		pathIdsNew  = malloc( mallocThis );
		if( NULL == pathIdsNew )
		{
			fprintf(stderr,
				"paths_sort(): !!! NULL == pathIdsNew !!!, with tilingId=%" PRIi8
				", numPathsClosed = %li, numPathsOpen = %li, mallocThis = %zu ~= %0.3lf GiB \n",
				tlngP->tilingId,  tlngP->numPathsClosed,  tlngP->numPathsOpen,  mallocThis,  (double)mallocThis / 1024.0 / 1024.0 / 1024.0
			);
			fflush(stderr);
			exit(EXIT_FAILURE);
		}  // if( NULL == pathIdsNew )
	}  // scope mallocThis

	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
		pathIdsNew[ tlngP->path[pathId].pathId ] = pathId;

	for( rhId_This = 0  ;  rhId_This < tlngP->numFats + tlngP->numThins  ;  rhId_This++ )
	{
		if( tlngP->rhombi[rhId_This].isFat )
			tlngP->rhombi[rhId_This].pathId = pathIdsNew[ tlngP->rhombi[rhId_This].pathId ] ;
		else
		{
			if( tlngP->rhombi[rhId_This].pathId_ShortestOuter >= 0 )
				tlngP->rhombi[rhId_This].pathId_ShortestOuter = pathIdsNew[ tlngP->rhombi[rhId_This].pathId_ShortestOuter ];
		}  // Thin
	}  // for( rhId_This ... )

	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
	{
		if( tlngP->path[pathId].pathId_ShortestOuter >= 0 )  tlngP->path[pathId].pathId_ShortestOuter = pathIdsNew[ tlngP->path[pathId].pathId_ShortestOuter ] ;
		if( tlngP->path[pathId].pathId_LongestInner  >= 0 )  tlngP->path[pathId].pathId_LongestInner  = pathIdsNew[ tlngP->path[pathId].pathId_LongestInner  ] ;
		tlngP->path[pathId].pathId = pathId;
	}  // for( pathId ... )

	for( pathStatId = 0  ;  pathStatId < tlngP->numPathStats  ;  pathStatId ++ )
	{
		tlngP->pathStat[pathStatId].pathId_First = pathIdsNew[ tlngP->pathStat[pathStatId].pathId_First ] ;
		tlngP->pathStat[pathStatId].pathId_Last  = pathIdsNew[ tlngP->pathStat[pathStatId].pathId_Last  ] ;
	}  // for( pathStatId ... )

	free(pathIdsNew);
	pathIdsNew = NULL;
}  // paths_sort()

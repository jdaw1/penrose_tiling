// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// sortRhombi.c, in PenroseC

#include "penrose.h"

int rhombiGt_ByPath(
	Rhombus const * const rhP0,
	Rhombus const * const rhP1
)
{
	if( rhP0->isFat != rhP1->isFat )
		return ( rhP0->isFat ? -1 : +1 );  // Fats first.

	if( rhP0->isFat )
	{
		if( rhP0->pathId      > rhP1->pathId      )  return +1;  //  Earlier path ==> earlier rhombus
		if( rhP0->pathId      < rhP1->pathId      )  return -1;  //  Later path ==> later rhombus
		if( rhP0->withinPathNum > rhP1->withinPathNum ) return +1;  // If in same path, earlier in path ==> earlier in array
		if( rhP0->withinPathNum < rhP1->withinPathNum ) return -1;  // If in same path, later in path ==> later in array
		return 0;  // rhP0 == rhP1
	}
	else
	{
		if( rhP0->centre.y < rhP1->centre.y )  return +1 ;  // Higher thin rhombus Ys earlier
		if( rhP0->centre.y > rhP1->centre.y )  return -1 ;  // Lower thin rhombus Ys later
		if( rhP0->centre.x > rhP1->centre.x )  return +1 ;  // Left thin rhombus earlier
		if( rhP0->centre.x < rhP1->centre.x )  return -1 ;  // Right thin rhombus later
		return 0;  // rhP0 == rhP1
	}  // isFat
}  // rhombiGt_ByPath()


void rhombi_sort(
	Tiling * const tlngP,
	RhombId const numAlreadySorted,  // Was used when was using already-sortedness of first numAlreadySorted of Rhombii.
	int orderedFn(const Rhombus * const, const Rhombus * const),
	bool const alsoRenumber
)
{
	RhombId        rhId;
	PathId         pathId;
	RhombId        *rhombIdsNew;
	int8_t         nghbrNum;
	Rhombus        *rhP;
	Path           *pathP;
	RhombId const  numRhombi = tlngP->numFats + tlngP->numThins;

	for( rhId = 0  ;  rhId < numRhombi  ;  rhId++ )
		tlngP->rhombi[rhId].rhId = rhId;

/*
	// mergesort_two_inplace() saved approximately no time, but added complexity. Removed.

	if( numRhombi > numAlreadySorted + 1)
		qsort(
			tlngP->rhombi + numAlreadySorted,
			numRhombi - numAlreadySorted,
			sizeof(Rhombus),
			( int(*)(const void * const,const void * const) ) orderedFn
		);  // qsort()
	if( numAlreadySorted > 0 )
		mergesort_two_inplace(
			tlngP->rhombi,
			numRhombi,
			numAlreadySorted,
			sizeof(Rhombus),
			( int(* const)(const void * const,const void * const) ) orderedFn
		);  // mergesort_two_inplace()
*/

	qsort(
		tlngP->rhombi,
		numRhombi  +  0 * numAlreadySorted,  // To suppress compiler warning about unused parameter.
		sizeof(Rhombus),
		( int(*)(const void * const,const void * const) ) orderedFn
	);  // qsort()

	if( alsoRenumber )
	{
		{  // scope mallocThis
			size_t const mallocThis = (size_t)numRhombi  *  (size_t)sizeof(RhombId);
			rhombIdsNew  = malloc( mallocThis );
			if( NULL == rhombIdsNew )
			{
				fprintf(stderr,
					"rhombi_sort(): !!! NULL == rhombIdsNew !!!, with tilingId=%" PRIi8
					", numRhombi = %li, sizeof(RhombId) = %zu, mallocThis = %zu ~= %0.3lf GiB \n",
					tlngP->tilingId,  numRhombi,  sizeof(RhombId),  mallocThis,  (double)mallocThis / 1024.0 / 1024.0 / 1024.0
				);
				fflush(stderr);
				exit(EXIT_FAILURE);
			}  // if( NULL == rhombIdsNew )
		}  // scope mallocThis

		for( rhId = 0  ;  rhId < numRhombi  ;  rhId++ )
			rhombIdsNew[rhId] = -1;
		for( rhId = 0  ;  rhId < numRhombi  ;  rhId++ )
			if( tlngP->rhombi[rhId].rhId >= 0 )
				rhombIdsNew[ tlngP->rhombi[rhId].rhId ] = rhId;

		for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId++ )
		{
			pathP = &(tlngP->path[pathId]);
			pathP->rhId_ThinWithin_First = numRhombi - 1;
			pathP->rhId_ThinWithin_Last  = 0;

			if( pathP->xMin_rhId >= 0)  {pathP->xMin_rhId  =  rhombIdsNew[ pathP->xMin_rhId ];}
			if( pathP->xMax_rhId >= 0)  {pathP->xMax_rhId  =  rhombIdsNew[ pathP->xMax_rhId ];}
			if( pathP->yMin_rhId >= 0)  {pathP->yMin_rhId  =  rhombIdsNew[ pathP->yMin_rhId ];}
			if( pathP->yMax_rhId >= 0)  {pathP->yMax_rhId  =  rhombIdsNew[ pathP->yMax_rhId ];}

			if(pathP->rhId_PathCentreClosest  >= 0) pathP->rhId_PathCentreClosest  = rhombIdsNew[pathP->rhId_PathCentreClosest ];
			if(pathP->rhId_PathCentreFurthest >= 0) pathP->rhId_PathCentreFurthest = rhombIdsNew[pathP->rhId_PathCentreFurthest];
			if(pathP->rhId_openPathEnd        >= 0) pathP->rhId_openPathEnd        = rhombIdsNew[pathP->rhId_openPathEnd       ];
		}  // for( pathId ... )

		for( rhId = 0  ;  rhId < numRhombi  ;  rhId++ )
		{
			rhP = &(tlngP->rhombi[rhId]);
			rhP->rhId = rhId ;
			for( nghbrNum = 0  ;  nghbrNum < rhP->numNeighbours  ;  nghbrNum++ )
				rhP->neighbours[nghbrNum].rhId = rhombIdsNew[ rhP->neighbours[nghbrNum].rhId ] ;
			if( (! rhP->isFat)  &&  rhP->pathId_ShortestOuter >= 0 )
			{
				pathP = &(tlngP->path[ rhP->pathId_ShortestOuter ]);
				if( pathP->rhId_ThinWithin_First > rhId )  {pathP->rhId_ThinWithin_First = rhId;}
				if( pathP->rhId_ThinWithin_Last  < rhId )  {pathP->rhId_ThinWithin_Last  = rhId;}
			}  // Thin ...
		}  // for( rhId ... )

		free(rhombIdsNew);
		rhombIdsNew = NULL;
	}  // alsoRenumber
	else
	{
		// alsoRenumber == false
		for( rhId = 0  ;  rhId < numRhombi  ;  rhId++ )
			tlngP->rhombi[rhId].rhId = rhId;
	}

}  // rhombi_sort()

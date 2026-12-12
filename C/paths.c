// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// paths.c, in PenroseC

#include "penrose.h"

// Negative return means non-existent. Re direction: true ==> next; false ==> prev.
RhombId nextInPath_RhId(const Rhombus * const rhombi,  const Rhombus * const rhThisP, long int const pathLength,  bool const direction)
{
	int8_t  nghbrNum;
	RhombId rhId_Next;
	const Rhombus * rhNextP;

	if( ! rhThisP->isFat )
		return(-1);

	for( nghbrNum = 0  ;  nghbrNum < rhThisP->numNeighbours  ;  nghbrNum++ )
	{
		rhId_Next = rhThisP->neighbours[nghbrNum].rhId;
		rhNextP = &(rhombi[rhId_Next]);
		if( ! rhNextP->isFat )
			continue;

		if( direction )
		{
			if( rhNextP->withinPathNum == (rhThisP->withinPathNum              + 1) % pathLength )
				return(rhId_Next);
		}
		else
		{
			if( rhNextP->withinPathNum == (rhThisP->withinPathNum + pathLength - 1) % pathLength )
				return(rhId_Next);
		}
	}  // for( nghbrNum ...)

	return(-1);
}  // nextInPath_RhId()



// For Closed path, start rhombus effectively arbitrary. For neatness should choose consistently. Allow for machine-precision wobbbles.
// Start at one of the five or ten rhombi closest to centre. Of those, prefer in first quadrant. Of those, prefer greatest y.
// Negative means don't want; positive is new wanted distance.
// This caused feedback to Apple: https://feedbackassistant.apple.com/feedback/15322282
inline static double rhWithinPathMoreSpecial(
	bool            const wantClosest,
	const Path    * const pathP,
	const Rhombus * const rhNewP,
	const Rhombus * const rhOldP,
	const double distance2old,
	const double distance2Epsilon,
	const double distanceEpsilon
)
{
	const double dist2New= pow(rhNewP->centre.x - pathP->centre.x,  2)  +  pow(rhNewP->centre.y - pathP->centre.y,  2);
/*
	// Interacts badly with insideness code. So not used. ¬Not sure why not deleted -- perhaps cowardice.
	const double dist2NewN = pow(rhNewP->north.x - pathP->centre.x,  2)  +  pow(rhNewP->north.y - pathP->centre.y,  2);
	const double dist2NewS = pow(rhNewP->south.x - pathP->centre.x,  2)  +  pow(rhNewP->south.y - pathP->centre.y,  2);
	const double dist2NewE = pow(rhNewP->east.x  - pathP->centre.x,  2)  +  pow(rhNewP->east.y  - pathP->centre.y,  2);
	const double dist2NewW = pow(rhNewP->west.x  - pathP->centre.x,  2)  +  pow(rhNewP->west.y  - pathP->centre.y,  2);
	const double dist2New  =  wantClosest ?
		min_4(dist2NewN, dist2NewS, dist2NewE, dist2NewW) :
		max_4(dist2NewN, dist2NewS, dist2NewE, dist2NewW) ;
 */

	if(rhNewP == rhOldP)
		return dist2New;  // This special used to generate distance with initial setting.

	if(wantClosest)
	{
		if( dist2New >= distance2old + distance2Epsilon )  return -1;        // Definitely further away
		if( dist2New <  distance2old - distance2Epsilon )  return dist2New;  // Definitely closer. Failing this, distance a tie to within machine precision.
	}
	else
	{
		if( dist2New <= distance2old - distance2Epsilon )  return -1;        // Definitely closer
		if( dist2New >  distance2old + distance2Epsilon )  return dist2New;  // Definitely further. Failing this, distance a tie to within machine precision.
	}
	if( rhNewP->centre.x < pathP->centre.x - distanceEpsilon  ||  rhNewP->centre.y < pathP->centre.y - distanceEpsilon )  return -1;        // New not 1st quadrant
	if( rhOldP->centre.x < pathP->centre.x - distanceEpsilon  ||  rhOldP->centre.y < pathP->centre.y - distanceEpsilon )  return dist2New;  // New is 1st quadrant, old not
	return( rhNewP->centre.y > rhOldP->centre.y ? dist2New : -1 );  // Both 1st quadrant, choose more northerly
}  // rhWithinPathMoreSpecial()



// int8_t has a maximum value of 127.
// ClosedTypeNum == 127  ==> path length of 2.8 * 10^38, containing almost 9.48 * 10^52 tiles.
// Mass of universe ~= 2 * 10^53 kg, and gathering ~= 0.01% of this (concrete, edge 150mm, 5mm thick, YMMV) could not be done quickly.
// ==> 127 is sufficient.
int8_t pathRank(const bool pathClosed, const long int pathLength, const bool pointy)
{
	if( pathClosed )
	{
		if( 5 == pathLength )
			return(  pointy  ?  (int8_t)2  :  (int8_t)1  );
		else
		{
			// Excel: = Let(pthLngth,...,   Log(pthLngth * 3/5  +  2 - Mod(pthLngth,4)) / Log(2) )
			return (int8_t)round(log2( pathLength*3/5  +  2  -  (pathLength % 4) ));
		}
	}  // Closed
	else
		return -1;  // Open
}  // pathRank()



void paths_populate(Tiling * const tlngP)
{
	register RhombId  rhId_This;
	RhombId           rhId_PathStart, rhId_Prev, rhId_Next, rhId_PathStart_Better;
	PathId            pathRhombNumClosest, rhPathNum;
	Rhombus           *rhThisP;
	Path              *pathThisP;
	int8_t            nghbrNum;
	bool              noNewNeighbours, isClockwise, orientationFound;
	double            thisPathSumX, thisPathSumY, dist2Temp, dist2Closest, dist2Furthest;
	double const      distance2Epsilon = pow(tlngP->edgeLength / 16, 2);  // Machine-precision allowance for Pythagorean square of distance
	double const      distanceEpsilon = tlngP->edgeLength / 256;          // Can be in 1st quadrant with x or y slightly negative, by machine precision

	tlngP->numPathsClosed = 0;
	tlngP->numPathsOpen = 0;

	if( tlngP->numFats <= 0 )
	{
		// tlngP->numFats == 0, so no data to hold.
		tlngP->path_NumMax = 0;
		tlngP->path = NULL ;
		printf("paths_populate: tilingId=%" PRIi8 ", no fats so no paths.\n", tlngP->tilingId);
		return ;
	}

	// Simple numerical tests suggest that the following is a reasonable over-estimate.
	// But if the rectangle being populated very very long, and about one tile wide, then paths ~= fats, so this would be too small.
	// But in such an awkward case, paths would not be useful, so incompleteness wouldn't matter.
	tlngP->path_NumMax = (long int)( 64 + (double)(tlngP->numFats) / 8.0 );  // Slightly too many: denominator should be nearer 9.47.
	if( tlngP->path_NumMax > tlngP->numFats )
		tlngP->path_NumMax = tlngP->numFats ;

	{  // scope mallocThis
		size_t const mallocThis = (size_t)tlngP->path_NumMax  *  (size_t)sizeof(Path);
		tlngP->path = malloc(mallocThis);
		if( NULL == tlngP->path )
		{
			fprintf(stderr,
				"paths_populate(): !!! NULL == tlngP->path !!!, with tilingId=%" PRIi8 ", path_NumMax = %li, mallocThis = %zu ~= %0.3lf GiB \n",
				tlngP->tilingId,  tlngP->path_NumMax,  mallocThis,  (double)mallocThis / 1024.0 / 1024.0 / 1024.0
			);
			fflush(stderr);
			exit(EXIT_FAILURE);
		}  // if( NULL == tlngP->path )
		tlngP->mallocsPersistentSumSimple += mallocThis;
	}  // scope mallocThis

	for( rhId_PathStart = 0;  rhId_PathStart < tlngP->numFats + tlngP->numThins ; rhId_PathStart++ )
		tlngP->rhombi[rhId_PathStart].pathId = -1 ;

	for( rhId_PathStart = 0;  rhId_PathStart < tlngP->numFats + tlngP->numThins ; rhId_PathStart++ )
	{
		if( (! tlngP->rhombi[rhId_PathStart].isFat)
		||  tlngP->rhombi[rhId_PathStart].pathId >= 0 )  // rhId_PathStart already has path assigned
			continue;

		if( tlngP->numPathsClosed + tlngP->numPathsOpen >= tlngP->path_NumMax )
		{
			fprintf(stderr, "!!! Error in paths_populate(): path_NumMax = %li is too small.\n", tlngP->path_NumMax);
			fflush(stderr);
			exit(EXIT_FAILURE);
		}

		pathThisP = &(tlngP->path[ tlngP->numPathsClosed + tlngP->numPathsOpen ]);
		pathThisP->pathId = tlngP->numPathsClosed + tlngP->numPathsOpen;
		pathThisP->pathId_ShortestOuter = -1;
		pathThisP->pathId_LongestInner  = -1;
		pathThisP->insideThis_NumFats  = 0 ;  // Sum of lengths of paths immediately enclosed.
		pathThisP->insideDeep_NumFats  = 0 ;  // Sum of lengths of paths enclosed at any depth.
		pathThisP->insideThis_NumThins = 0 ;  // Num thins in this path, but not in a sub-path.
		pathThisP->insideDeep_NumThins = 0 ;  // Num thins in this path, at any depth.
		pathThisP->orientationDegrees  = -DBL_MAX ;  // Valid by section 5.2.4.2.2 of the ISO C standard
		pathThisP->rhId_ThinWithin_First = tlngP->numFats + tlngP->numThins - 1;
		pathThisP->rhId_ThinWithin_Last  = 0;
		pathThisP->rhId_openPathEnd      = -1;

		// Path either open or closed. Let's follow path until re-reach start, or reach dead end, revealing whether closed and if not, a sensible beginning place.

		tlngP->rhombi[rhId_PathStart].pathId = pathThisP->pathId;

		rhId_Prev = -1;
		rhId_This = rhId_PathStart;
		rhId_Next = rhId_PathStart;
		while(true)
		{
			rhThisP  =  &(tlngP->rhombi[ rhId_This ]) ;

			noNewNeighbours = true ;
			for( nghbrNum = 0  ;  nghbrNum < rhThisP->numNeighbours  ;  nghbrNum++ )
			{
				rhId_Next = rhThisP->neighbours[nghbrNum].rhId ;
				if( rhId_Next >= 0  &&  rhId_Next != rhId_Prev  &&  tlngP->rhombi[rhId_Next].isFat )
				{
					if(rhId_Next == rhId_PathStart)
						{pathThisP->pathClosed = true;  rhId_PathStart_Better = rhId_PathStart;  goto know_rhIdPathStart_pathClosed;}  // goto used as a multi-loop break.
					else
						{noNewNeighbours = false;  break;}
				}
			}  // for nghbrNum
			if( noNewNeighbours )
				{pathThisP->pathClosed = false;  rhId_PathStart_Better = rhId_This;  goto know_rhIdPathStart_pathClosed;}  // goto used for consistency with previous.

			rhId_Prev = rhId_This ;
			rhId_This = rhId_Next ;
		}  // while(true)

know_rhIdPathStart_pathClosed:

		pathThisP->rhId_PathCentreClosest = rhId_PathStart_Better;  // For open paths ...PathCentreClosest is start Rh.

		// Starting at rhPathBegin, re-follow path, counting length, and populating rhombus field withinPathNum.
		pathThisP->pathLength = 1;

		rhId_Prev = -1;
		rhId_This = rhId_PathStart_Better;
		rhThisP = &(tlngP->rhombi[ rhId_This ]) ;
		thisPathSumX = 0;
		thisPathSumY = 0;
		pathThisP->xMin_rhId  =  rhId_PathStart_Better;
		pathThisP->xMax_rhId  =  rhId_PathStart_Better;
		pathThisP->yMin_rhId  =  rhId_PathStart_Better;
		pathThisP->yMax_rhId  =  rhId_PathStart_Better;
		while(true)
		{
			rhThisP = &(tlngP->rhombi[ rhId_This ]) ;
			rhThisP->pathId = pathThisP->pathId ;
			rhThisP->withinPathNum = pathThisP->pathLength - 1;  // Because this done here, can't in this loop use nextInPath_RhId()

			thisPathSumX += rhThisP->centre.x ;
			thisPathSumY += rhThisP->centre.y ;
			if(tlngP->rhombi[ pathThisP->xMin_rhId ].xMin > rhThisP->xMin)  pathThisP->xMin_rhId = rhId_This;
			if(tlngP->rhombi[ pathThisP->xMax_rhId ].xMax < rhThisP->xMax)  pathThisP->xMax_rhId = rhId_This;
			if(tlngP->rhombi[ pathThisP->yMin_rhId ].yMin > rhThisP->yMin)  pathThisP->yMin_rhId = rhId_This;
			if(tlngP->rhombi[ pathThisP->yMax_rhId ].yMax < rhThisP->yMax)  pathThisP->yMax_rhId = rhId_This;

			noNewNeighbours = true ;
			for( nghbrNum = 0  ;  nghbrNum < rhThisP->numNeighbours  ;  nghbrNum++ )
			{
				rhId_Next = rhThisP->neighbours[nghbrNum].rhId ;
				if( rhThisP->neighbours[nghbrNum].isFat  &&  rhId_Next != rhId_Prev )
				{
					if(rhId_Next == rhId_PathStart_Better)
						goto know_pathLength;  // goto used as a multi-loop break.
					else
					{
						noNewNeighbours = false;
						(pathThisP->pathLength) ++;
						break;
					}
				}  // Fat, etc
			}  // for nghbrNum
			
			if( noNewNeighbours )
			{
				pathThisP->rhId_openPathEnd  =  (pathThisP->pathClosed ? -1 : rhId_This);
				goto know_pathLength;  // goto used for consistency with previous.
			}  // noNewNeighbours

			rhId_Prev = rhId_This ;
			rhId_This = rhId_Next ;
		}  // while(true)

know_pathLength:

		pathThisP->centre.x = thisPathSumX / pathThisP->pathLength ;
		pathThisP->centre.y = thisPathSumY / pathThisP->pathLength ;

		pathThisP->pointy = (
			5 == pathThisP->pathLength  &&
			pathThisP->pathClosed  &&
			points_same_2(
				tlngP->edgeLength,
				tlngP->rhombi[rhId_PathStart_Better].north,
				pathThisP->centre
			)  // points_same_2()
		);  // pointy

		pathThisP->pathRank = pathRank(
			pathThisP->pathClosed,
			pathThisP->pathLength,
			pathThisP->pointy
		);  // pathRank()

		pathThisP->arcLoopGood  =  (pathThisP->pathRank >= 2);  // So closed and not 5-round. might later be replaced with false.

		if( pathThisP->pathClosed )
		{
			// Starting at rhId_PathStart_Better, re-follow path, and calculating which closest to centre
			rhId_This = rhId_PathStart_Better;
			pathRhombNumClosest = tlngP->rhombi[ rhId_This ].withinPathNum;
			pathThisP->rhId_PathCentreClosest  = rhId_This;
			pathThisP->rhId_PathCentreFurthest = rhId_This;
			dist2Closest = dist2Furthest = rhWithinPathMoreSpecial(
				true,  // Want closest centre
				pathThisP,
				&(tlngP->rhombi[ rhId_This ]),
				&(tlngP->rhombi[ rhId_This ]),
				0,  // Irrelevant
				distance2Epsilon, distanceEpsilon  // Irrelevant
			);  // rhWithinPathMoreSpecial()

			while(true)
			{
				rhThisP  =  &(tlngP->rhombi[ rhId_This ]) ;
				rhId_Next = nextInPath_RhId(tlngP->rhombi, rhThisP, pathThisP->pathLength, true);

				// All non-5r closed odds are good; evens good only if distant from tiling edge, where distant <==> double-land-locked.
				if( pathThisP->arcLoopGood  &&  pathThisP->pathRank % 2 == 0 )
				{
					if( rhThisP->numNeighbours == 4 )
					{
						for( nghbrNum = 0  ;  nghbrNum < 4  ;  nghbrNum++ )  // rhThisP->numNeighbours must be 4
							if( tlngP->rhombi[ rhThisP->neighbours[nghbrNum].rhId ].numNeighbours < 4 )
								{pathThisP->arcLoopGood = false;  break;}
					}  // rhThisP->numNeighbours == 4
					else
						pathThisP->arcLoopGood = false;
				}  // arcLoopGood, even type

				dist2Temp = rhWithinPathMoreSpecial(
					true,  // Want closest
					pathThisP,
					&(tlngP->rhombi[ rhId_This ]),
					&(tlngP->rhombi[ pathThisP->rhId_PathCentreClosest ]),
					dist2Closest,
					distance2Epsilon, distanceEpsilon
				);  // rhWithinPathMoreSpecial()
				if( dist2Temp >= 0 )
				{
					pathRhombNumClosest = rhThisP->withinPathNum ;
					pathThisP->rhId_PathCentreClosest = rhId_This ;
					dist2Closest = dist2Temp;
				}  // dist2Temp > 0

				dist2Temp = rhWithinPathMoreSpecial(
					false,  // Want furthest
					pathThisP,
					&(tlngP->rhombi[ rhId_This ]),
					&(tlngP->rhombi[ pathThisP->rhId_PathCentreFurthest ]),
					dist2Furthest,
					distance2Epsilon, distanceEpsilon
				);  // rhWithinPathMoreSpecial()
				if( dist2Temp >= 0 )
				{
					pathThisP->rhId_PathCentreFurthest = rhId_This ;
					dist2Furthest = dist2Temp;
				}  // dist2Temp > 0

				if( rhId_Next < 0 )
					break;  // Open path, impossible here
				if( tlngP->rhombi[rhId_Next].withinPathNum == 0 )
					break;  // Closed path, back to start

				rhId_This = rhId_Next ;
			}  // while(true)

			pathThisP->radiusMin  =  sqrt( dist2Closest  );
			pathThisP->radiusMax  =  sqrt( dist2Furthest );

			// Starting at rhPathBegin, reset pathRhombNum such that the closest to the centre is 0
			isClockwise = ( point_winding_number(
				pathThisP->centre.x + tlngP->edgeLength / 64,
				pathThisP->centre.y + tlngP->edgeLength / 64,
				pathThisP,
				tlngP
			) > 0 );

			// Known: centre, rhId_PathStart, isClockwise

			// Rotate such that pathRhombNumClosest has pathRhombNum of 0.
			// And, such that path goes clockwise, if necessary reflect.
			{  // scope mallocThis, pathListed
				size_t const mallocThis = (size_t)pathThisP->pathLength * (size_t)sizeof(RhombId);
				long int * const pathListed = malloc( mallocThis );
				if( NULL == pathListed )
				{
					fprintf(stderr,
						"paths_populate(): !!! NULL == pathListed !!!, with tilingId=%" PRIi8 ", pathLength = %li, mallocThis = %zu ~= %0.3lf MiB\n",
						tlngP->tilingId,  pathThisP->pathLength,  mallocThis,  (double)mallocThis / 1024.0 / 1024.0
					);
					fflush(stderr);
					exit(EXIT_FAILURE);
				}  // NULL == tlngDescendantP->rhombi

				pathListed[0] = pathThisP->rhId_PathCentreClosest;
				for( rhPathNum = 1  ;  rhPathNum < pathThisP->pathLength ;  rhPathNum++ )
					pathListed[rhPathNum] = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathListed[rhPathNum - 1], pathThisP->pathLength, true);

				for( rhPathNum = 0  ;  rhPathNum < pathThisP->pathLength ;  rhPathNum++ )
				{
					tlngP->rhombi[pathListed[rhPathNum]].withinPathNum = ( pathThisP->pathLength
						+ (tlngP->rhombi[pathListed[rhPathNum]].withinPathNum - pathRhombNumClosest) * (isClockwise ? +1 : -1)
					) % pathThisP->pathLength;
				}  // for( rhPathNum ... )
				free(pathListed);
			}  // scope mallocThis, pathListed

			rhId_This = pathThisP->rhId_PathCentreClosest;
			while(true)
			{
				rhThisP  =  &(tlngP->rhombi[ rhId_This ]) ;
				rhId_Next = nextInPath_RhId(tlngP->rhombi, rhThisP, pathThisP->pathLength, true);

				rhThisP->closerPathCentreN = (
					( pow(pathThisP->centre.x  -  rhThisP->north.x, 2)  +  pow(pathThisP->centre.y  -  rhThisP->north.y, 2) ) <
					( pow(pathThisP->centre.x  -  rhThisP->south.x, 2)  +  pow(pathThisP->centre.y  -  rhThisP->south.y, 2) )
				);  // closerPathCentreN
				rhThisP->closerPathCentreE = (
					( pow(pathThisP->centre.x  -  rhThisP->east.x , 2)  +  pow(pathThisP->centre.y  -  rhThisP->east.y , 2) ) <
					( pow(pathThisP->centre.x  -  rhThisP->west.x , 2)  +  pow(pathThisP->centre.y  -  rhThisP->west.y , 2) )
				);  // closerPathCentreE

				if( rhId_Next < 0 )
					break;  // Open path, impossible here
				if( tlngP->rhombi[rhId_Next].withinPathNum == 0 )
					break;  // Closed path, back to start

				rhId_This = rhId_Next ;
			}  // while(true)

			// set orientationDegrees
			do  // break'able construct
			{
				rhThisP = &(tlngP->rhombi[ pathThisP->rhId_PathCentreClosest ]);
				orientationFound = false;

				if( collinear(rhThisP->north,  rhThisP->south,  pathThisP->centre,  tlngP) )
				{
					pathThisP->orientationDegrees = atan2(
						rhThisP->north.y - rhThisP->south.y,
						rhThisP->north.x - rhThisP->south.x
					) * DegreesPerRadian ;
					orientationFound = true;
					break;
				}  // north-south

				if( collinear(rhThisP->north,  rhThisP->east,  pathThisP->centre,  tlngP) )
				{
					pathThisP->orientationDegrees = atan2(
						rhThisP->north.y - rhThisP->east.y,
						rhThisP->north.x - rhThisP->east.x
					) * DegreesPerRadian ;
					orientationFound = true;
					break;
				}  // north-east

				if( collinear(rhThisP->north,  rhThisP->west,  pathThisP->centre,  tlngP) )
				{
					pathThisP->orientationDegrees = atan2(
						rhThisP->north.y - rhThisP->west.y,
						rhThisP->north.x - rhThisP->west.x
					) * DegreesPerRadian ;
					orientationFound = true;
					break;
				}  // north-west

				if( collinear(rhThisP->south,  rhThisP->east,  pathThisP->centre,  tlngP) )
				{
					pathThisP->orientationDegrees = atan2(
						rhThisP->south.y - rhThisP->east.y,
						rhThisP->south.x - rhThisP->east.x
					) * DegreesPerRadian ;
					orientationFound = true;
					break;
				}  // south-east

				if( collinear(rhThisP->south,  rhThisP->west,  pathThisP->centre,  tlngP) )
				{
					pathThisP->orientationDegrees = atan2(
						rhThisP->south.y - rhThisP->west.y,
						rhThisP->south.x - rhThisP->west.x
					) * DegreesPerRadian ;
					orientationFound = true;
					break;
				}  // south-west

			} while(false);  // break'able construct

			if( orientationFound )
			{
				if( fabs(pathThisP->orientationDegrees - round(pathThisP->orientationDegrees)) < 1E-11 )
					pathThisP->orientationDegrees = round(pathThisP->orientationDegrees) ;
				while( pathThisP->orientationDegrees <   0 ) pathThisP->orientationDegrees += 72;
				while( pathThisP->orientationDegrees >= 72 ) pathThisP->orientationDegrees -= 72;
			}  // if( orientationFound )
			else
				fprintf(stderr,
					"\n\n!!! paths_populate: !orientationFound.  tilingId=%" PRIi8 ", %s, pathLength=%li%s. Continuing. !!!\n\n",
					tlngP->tilingId,
					pathThisP->pathClosed ? "closed" : "open",
					pathThisP->pathLength,
					(pathThisP->pathClosed && 5 == pathThisP->pathLength) ? (pathThisP->pointy ? ", pointy" : ", round") : ""
				);

			(tlngP->numPathsClosed) ++ ;
		}  // pathClosed
		else
		{
			// Not meaningful for open paths:
			pathThisP->rhId_PathCentreFurthest = -1;
			pathThisP->orientationDegrees = -999999;
			pathThisP->radiusMin = -999999;
			pathThisP->radiusMax = -999999;
			(tlngP->numPathsOpen) ++ ;
		}  // open

	}  // for( rhId_PathStart ... )

	paths_sort(tlngP, &pathGt_ByClosedEtc);

}  // paths_populate()

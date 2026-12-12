// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// suggestedZoom.c, in PenroseC

#include "penrose.h"

static PathStatId const numLargestSizesWithinZoom = 3;

void suggestedZoom_populate(Tiling * const tlngP)
{
	double temp, xMinSZ, xMaxSZ, yMinSZ, yMaxSZ;
	PathId   pathId;
	Path   * pathP;
	RhombId rhId_Next, rhId_Prev;
	
	xMinSZ  =  tlngP->rhombi[ tlngP->xMax_rhId ].xMax;  // Min infeasibly large;
	xMaxSZ  =  tlngP->rhombi[ tlngP->xMin_rhId ].xMin;  // Max infeasibly negative;
	yMinSZ  =  tlngP->rhombi[ tlngP->yMax_rhId ].yMax;  // so will be corrected by data.
	yMaxSZ  =  tlngP->rhombi[ tlngP->yMin_rhId ].yMin;
	
	for( pathId = 0  ;  pathId < tlngP->numPathsClosed + tlngP->numPathsOpen  ;  pathId ++ )
	{
		pathP = &(tlngP->path[pathId]);
		if( (! pathP->pathClosed)  ||  pathP->pathStatId >= numLargestSizesWithinZoom )
			break;

		// Don't take centre of extremal rhombus, as that incldues too much of neighbouring paths.
		// Instead take second extremal, being outer of two neighbours.

		rhId_Next = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->xMin_rhId, pathP->pathLength, true );
		rhId_Prev = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->xMin_rhId, pathP->pathLength, false);
		temp = min_2( tlngP->rhombi[rhId_Next].centre.x, tlngP->rhombi[rhId_Prev].centre.x );
		if(xMinSZ > temp) xMinSZ = temp;

		rhId_Next = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->xMax_rhId, pathP->pathLength, true );
		rhId_Prev = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->xMax_rhId, pathP->pathLength, false);
		temp = max_2( tlngP->rhombi[rhId_Next].centre.x, tlngP->rhombi[rhId_Prev].centre.x );
		if(xMaxSZ < temp) xMaxSZ = temp;

		rhId_Next = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->yMin_rhId, pathP->pathLength, true );
		rhId_Prev = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->yMin_rhId, pathP->pathLength, false);
		temp = min_2( tlngP->rhombi[rhId_Next].centre.y, tlngP->rhombi[rhId_Prev].centre.y );
		if(yMinSZ > temp) yMinSZ = temp;

		rhId_Next = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->yMax_rhId, pathP->pathLength, true );
		rhId_Prev = nextInPath_RhId(tlngP->rhombi, tlngP->rhombi + pathP->yMax_rhId, pathP->pathLength, false);
		temp = max_2( tlngP->rhombi[rhId_Next].centre.y, tlngP->rhombi[rhId_Prev].centre.y );
		if(yMaxSZ < temp) yMaxSZ = temp;
	}  // for( pathId ... )
	tlngP->xMinSuggestedZoom  =  xMinSZ / tlngP->edgeLength ;
	tlngP->xMaxSuggestedZoom  =  xMaxSZ / tlngP->edgeLength ;
	tlngP->yMinSuggestedZoom  =  yMinSZ / tlngP->edgeLength ;
	tlngP->yMaxSuggestedZoom  =  yMaxSZ / tlngP->edgeLength ;

	// If no closed paths, could be awkward edge case. Test directly for awkwardness, and cope.
	if( tlngP->xMaxSuggestedZoom - tlngP->xMinSuggestedZoom  <  GoldenRatioReciprocal  // 2 * Sin18 = 1 / GR ~= 0.618
	||  tlngP->yMaxSuggestedZoom - tlngP->yMinSuggestedZoom  <  GoldenRatioReciprocal )
	{
		tlngP->xMinSuggestedZoom  =  tlngP->rhombi[ tlngP->xMin_rhId ].xMin / tlngP->edgeLength - Sin18;  // Nudged away from rhombus centre
		tlngP->xMaxSuggestedZoom  =  tlngP->rhombi[ tlngP->xMax_rhId ].xMax / tlngP->edgeLength + Sin18;
		tlngP->yMinSuggestedZoom  =  tlngP->rhombi[ tlngP->yMin_rhId ].yMin / tlngP->edgeLength - Sin18;
		tlngP->yMaxSuggestedZoom  =  tlngP->rhombi[ tlngP->yMax_rhId ].yMax / tlngP->edgeLength + Sin18;
	}  // ...Min... >= ...Max...
}  // suggestedZoom_populate()

// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// main.c, in PenroseC

#include "penrose.h"

char scratchString[scratchStringLength] ;  // Mostly used for post-processing of doubles: removal of trailing 0s and trailing decimal points. Size harmlessly generous: 6k would have been sufficient, the boundary need being the preamble in tiling_export_PaintRhombiPS.

int main(void)
{
	/* Seed thin rhombus. No need to change. */
	int8_t numTilings;

	int fsf;
	Tiling *tlngs;
	FILE *fp;
	TilingId tilingId;
	time_t prog_start;
	struct tm *timeData;
	char timeString[timeString_lengthMax], fileName[fileName_lengthMax], fileExtension[fileExtension_lengthMax];
	PathStatId pathStatNum,  numPathStatsClosed;
	double totalTimeSeconds;
	size_t sumsummallocs = 0;

	int8_t const numTilings_Max_in_main = numTilings_Max();

	// Types RhombId and PathId must be signed, otherwise infinite loops. For robustness, these small unit tests, in separate scopes.
	{ RhombId UnitTest_0 = 0, UnitTest_Neg1; UnitTest_Neg1 = UnitTest_0 - 1;  if(UnitTest_Neg1 >= UnitTest_0) {fprintf(stderr, "\n\n!!!  RhombId must be signed !!!\n\n"); exit(EXIT_FAILURE);} }
	{ PathId  UnitTest_0 = 0, UnitTest_Neg1; UnitTest_Neg1 = UnitTest_0 - 1;  if(UnitTest_Neg1 >= UnitTest_0) {fprintf(stderr, "\n\n!!!  PathId must be signed !!!\n\n" ); exit(EXIT_FAILURE);} }

	printf(
		// https://stackoverflow.com/questions/15610053/correct-printf-format-specifier-for-size-t-zu-or-iu
		"main(): "
		"sizeof(XY)=%zu;  sizeof(Neighbour)=%zu;  sizeof(Rhombus)=%zu;  sizeof(Path)=%zu;  sizeof(PathStats)=%zu;  sizeof(Tiling)=%zu\n\n",
		sizeof(XY),      sizeof(Neighbour),      sizeof(Rhombus),      sizeof(Path),      sizeof(PathStats),      sizeof(Tiling)
	);  // printf()

	printf(
		"\n\a\a\a\n"  // Bell sound! Doesn't work running within Xcode; does in stand-alone application.
		"What is to be the recursion depth = numTilings?\n"
		"For testing choose in range 6 to 10.\n"
		"By memory constraint on a 16GiB machine, maximum is 16, run time being, on author's computer, about 2.5 hours. Obviously, YMMV.\n"
	);  fflush(stdout);
	do
	{
		printf("Compile-time constraint: must be >=1 && <=%" PRIi8 ".\n", (int8_t)numTilings_Max_in_main);  fflush(stdout);
		fsf = fscanf(stdin, "%" SCNi8, &numTilings);
		if( fsf == EOF  ||  fsf <= 0 )
			numTilings = -127;
	} while( numTilings < 1  ||  numTilings > numTilings_Max_in_main );

	printf("\nChosen at stdin: numTilings = %" PRIi8 ", hence tilingId = 0 to %" PRIi8 ".\n\n\n",  numTilings,  numTilings - 1);


	tlngs = malloc( (size_t)numTilings * (size_t)sizeof(Tiling) );
	if( NULL == tlngs )
	{
		fprintf(stderr, "main(): !!! NULL == tlngs !!!\n");
		fflush(stderr);
		exit(EXIT_FAILURE);
	}  // if( NULL == tlngs )

	time(&prog_start);
	timeData = localtime(&prog_start);
	file_names_timeString_set(timeString, timeData);

	clock_t const timeBeginConstruction = clock();

	for( tilingId = 0;  tilingId < numTilings;  tilingId++ )
	{
		tlngs[tilingId].populated                = false;
		tlngs[tilingId].tilingId                 = tilingId;
		tlngs[tilingId].numTilings               = numTilings;
		tlngs[tilingId].edgeLength               = 0;
		tlngs[tilingId].rhombi_NumMax            = 0;
		tlngs[tilingId].path_NumMax              = 0;
		tlngs[tilingId].pathStats_NumMax         = 0;
		tlngs[tilingId].numFats                  = 0;
		tlngs[tilingId].numThins                 = 0;
		tlngs[tilingId].numPathsClosed           = 0;
		tlngs[tilingId].numPathsOpen             = 0;
		tlngs[tilingId].numPathStats             = 0;
		tlngs[tilingId].xMin_rhId                = (RhombId) 0;
		tlngs[tilingId].xMax_rhId                = (RhombId) 0;
		tlngs[tilingId].yMin_rhId                = (RhombId) 0;
		tlngs[tilingId].yMax_rhId                = (RhombId) 0;
		tlngs[tilingId].rhombi                   = (Rhombus   *)NULL;
		tlngs[tilingId].path                     = (Path      *)NULL;
		tlngs[tilingId].pathStat                 = (PathStats *)NULL;
		tlngs[tilingId].filePath                 = filePath();
		tlngs[tilingId].timeData                 = timeData;
		tlngs[tilingId].timeString               = timeString;
	}  // for( tilingId ... )
 
	printf(
		"main(): filePath = \"%s\", timeString = \"%s\"; about to create tilings.\n",
		tlngs[0].filePath,  tlngs[0].timeString
	);  fflush(stdout);
	for( tilingId = 0;  tilingId < numTilings;  tilingId++ )
	{
		printf("main(): starting tilingId=%02" PRIi8, tilingId);
		if( tilingId == numTilings - 1 )
			printf(", the last.\n");
		else
			printf("; last will be %02" PRIi8 ", so (including this) %i to be done.\n", numTilings - 1, (int)(numTilings - tilingId) );
		fflush(stdout);

		if( tilingId == 0 )
		{
			tlngs[tilingId].seedType = initial_Tiling_Layout();
			tiling_initial( &(tlngs[tilingId]) );
		}
		else
			tiling_descendant( &(tlngs[tilingId]), &(tlngs[tilingId - 1]) );

		PathStatId pathStatId;
		long int longestPathClosed = 0, longestPathOpen = 0;
		for( pathStatId = 0  ;  pathStatId < tlngs[tilingId].numPathStats  ;  pathStatId++ )
			if( tlngs[tilingId].pathStat[pathStatId].pathClosed )
			{
				if(longestPathClosed < tlngs[tilingId].pathStat[pathStatId].pathLength)
					longestPathClosed = tlngs[tilingId].pathStat[pathStatId].pathLength;
			}  // Closed
			else
			{
				if(longestPathOpen < tlngs[tilingId].pathStat[pathStatId].pathLength)
					longestPathOpen = tlngs[tilingId].pathStat[pathStatId].pathLength;
			}  // Open

		printf("main(): about to tilings_export().\n");  fflush(stdout);

		unsigned long int numLinesThisFile;
		unsigned long long numCharsThisFile;
		bool anythingToExport;
		long int tilingIdTest;
		ExportFormat ef;
		int ef_num;

		// If ExportFormat acquires other possibilites, give attention to the next two lines, which define exportFormat[] and numExportFormats.
		const ExportFormat exportFormat[] = {TSV, JSON};
		const int numExportFormats = 2;

		for( ef_num = 0  ;  ef_num < numExportFormats  ; ef_num++ )
		{
			ef = exportFormat[ef_num];

			numLinesThisFile = 0;
			numCharsThisFile = 0;

			anythingToExport = false;
			for( tilingIdTest = 0  ;  tilingIdTest <= tilingId  ;  tilingIdTest++ )
				if( exportQ(anything, ef, &(tlngs[tilingIdTest]), numLinesThisFile ) )  // If any to be output in this ExportFormat
				{
					anythingToExport = true;
					break;
				}

			if( anythingToExport )
			{
				snprintf(fileName, fileName_lengthMax,
					"%sPenrose%s_Rhombi_%02" PRIi8 ".%s",
					tlngs[tilingId].filePath,  timeString,  tilingId,
					fileExtension_from_ExportFormat(fileExtension, fileExtension_lengthMax, ef)
				);  // snprintf()
				numLinesThisFile = 0;
				fp = file_open(fileName, "w", "main");
				tilings_export(
					fp,
					ef,
					&exportQ,
					tlngs,
					0,
					numTilings,
					&numLinesThisFile,
					&numCharsThisFile
				);  // tilings_export()
				fflush(fp); fclose(fp);
				printf(
					"main(): during tId=%02" PRIi8 ", exported %lli chars ~= %.3lf KiB ~= %.3lf MiB ~= %.3lf GiB, %li lines, so %.1lf c/l, to %s\n",
					   tilingId,  numCharsThisFile,  numCharsThisFile / 1024.0,  numCharsThisFile / 1024.0 / 1024.0,  numCharsThisFile / 1024.0 / 1024.0 / 1024.0,
					   numLinesThisFile,  numLinesThisFile > 0 ? (double)numCharsThisFile / (double)numLinesThisFile : 0,  fileName
				);  fflush(stdout);
			}  // If any to be output in this ExportFormat
		}  // for( ef_num ... )

		numPathStatsClosed = 0;
		for( pathStatNum = 0  ;  pathStatNum < tlngs[tilingId].numPathStats  ;  pathStatNum ++ )
			if( tlngs[tilingId].pathStat[pathStatNum].pathClosed )
				numPathStatsClosed ++;

		fprintf(stdout,  "main(): tId=%02" PRIi8 " constructed and exported:\n",  tilingId);

		fprintf(stdout,
			"main(): tId=%02" PRIi8 ", malloc()'s = %zu",
			tilingId,  tlngs[tilingId].mallocsPersistentSumSimple
		);  // fprintf()
		if( tlngs[tilingId].mallocsPersistentSumSimple > (size_t)256 )
			fprintf(stdout, " ~= %.1lfKiB", (double)tlngs[tilingId].mallocsPersistentSumSimple / 1024.0);
		if( tlngs[tilingId].mallocsPersistentSumSimple > (size_t)256 * (size_t)1024 )
			fprintf(stdout, " ~= %.1lfMiB", (double)tlngs[tilingId].mallocsPersistentSumSimple / 1024.0 / 1024.0);
		if( tlngs[tilingId].mallocsPersistentSumSimple > (size_t)256 * (size_t)1024 * (size_t)1024 )
			fprintf(stdout, " ~= %.1lfGiB", (double)tlngs[tilingId].mallocsPersistentSumSimple / 1024.0 / 1024.0 / 1024.0);
		fprintf(stdout, ", being this tiling's simple total, ignoring boundary and page alignments\n");
		fflush(stdout);

		sumsummallocs += tlngs[tilingId].mallocsPersistentSumSimple;
		fprintf(stdout,
			"main(): tId=%02" PRIi8 ", Sum Sum malloc()'s = %zu",
			tilingId,  sumsummallocs
		);  // fprintf()
		if( sumsummallocs > (size_t)256 )
			fprintf(stdout, " ~= %.1lfKiB", (double)sumsummallocs / 1024.0);
		if( sumsummallocs > 256.0 * 1024.0 )
			fprintf(stdout, " ~= %.1lfMiB", (double)sumsummallocs / 1024.0 / 1024.0);
		if( sumsummallocs > 256.0 * 1024.0 * 1024.0 )
			fprintf(stdout, " ~= %.1lfGiB", (double)sumsummallocs / 1024.0 / 1024.0 / 1024.0);
		if( sumsummallocs > 256.0 * 1024.0 * 1024.0 * 1024.0 )
			fprintf(stdout, " ~= %.1lfTiB", (double)sumsummallocs / 1024.0 / 1024.0 / 1024.0 / 1024.0);
		fprintf(stdout, ", ignoring boundary and page alignments\n");
		fflush(stdout);

		fprintf(stdout,
			"main(): tId=%02" PRIi8 ": #Fats=%li; #Thins=%li; F+T=%li",
			tilingId,  tlngs[tilingId].numFats,  tlngs[tilingId].numThins,  tlngs[tilingId].numFats + tlngs[tilingId].numThins
		);  // fprintf()
		if( tlngs[tilingId].numFats + tlngs[tilingId].numThins >= 250000 )
			fprintf(stdout, "~=%.1lfm", ((double)tlngs[tilingId].numFats + (double)tlngs[tilingId].numThins) / 1000000.0);
		if( tlngs[tilingId].numFats + tlngs[tilingId].numThins >= 250000000 )
			fprintf(stdout, "~=%.1lfb", ((double)tlngs[tilingId].numFats + (double)tlngs[tilingId].numThins) / 1000000000.0);
		fprintf(stdout,
			";  #PathsClosed=%li; #PathsOpen=%li; C+O=%li;"
			"  #PathStats=%hi;  #PathStats(C)=%hi;  #PathStats(O)=%hi;"
			"  LongestPathClosed=%li; LongestPathOpen=%li;  boundingPathNumVertices=%lli.\n",
			tlngs[tilingId].numPathsClosed,  tlngs[tilingId].numPathsOpen,  tlngs[tilingId].numPathsClosed + tlngs[tilingId].numPathsOpen,
			tlngs[tilingId].numPathStats,  numPathStatsClosed,  tlngs[tilingId].numPathStats - numPathStatsClosed,
			longestPathClosed,  longestPathOpen,
			tlngs[tilingId].boundingPathNumVertices
		);  // fprintf()

		fprintf(stdout,
			"main(): tId=%02" PRIi8 ": xMin = %0.6lf;  xMax = %0.6lf;  yMin = %0.6lf;  yMax = %0.6lf.\n", tilingId,
			tlngs[tilingId].rhombi[ tlngs[tilingId].xMin_rhId ].xMin / tlngs[tilingId].edgeLength,
			tlngs[tilingId].rhombi[ tlngs[tilingId].xMax_rhId ].xMax / tlngs[tilingId].edgeLength,
			tlngs[tilingId].rhombi[ tlngs[tilingId].yMin_rhId ].yMin / tlngs[tilingId].edgeLength,
			tlngs[tilingId].rhombi[ tlngs[tilingId].yMax_rhId ].yMax / tlngs[tilingId].edgeLength
		);  // fprintf()

		totalTimeSeconds = ((double)clock() - timeBeginConstruction) / CLOCKS_PER_SEC;
		fprintf(stdout,
			"main(): over all tilings with tilingId <= %02" PRIi8 ", total execution time = %.3lfs ~= %.3lf minutes ~= %.3lf hours ~= %.3lf days\n\n\n",
			tilingId,   totalTimeSeconds,   totalTimeSeconds / 60.0,   totalTimeSeconds / 60.0 / 60.0,   totalTimeSeconds / 60.0 / 60.0 / 24.0
		);  // fprintf()

		fflush(stdout);
	}  // for( tilingId ... )

	printf("main(): about to tiling_empty().\n");  fflush(stdout);
	for( tilingId = numTilings - 1;  tilingId >= 0;  tilingId-- )
		tiling_empty( &(tlngs[tilingId]) );
	free(tlngs);
	tlngs = NULL;

	printf(
		"main(): finished the %" PRIi8 " tilings, Id=0 to Id=%" PRIi8 "; output with timeString=\"%s\".\n",
		numTilings,  numTilings - 1,  timeString
	);  // printf()
	fflush(stdout);

	return EXIT_SUCCESS;
}  // main()

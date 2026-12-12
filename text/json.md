<a name="top"></a>
# Penrose Tilings: JSON output #

## Contents ##

<a name="doc-links"></a>
*Documentation links*:&nbsp; 
&#11047;&nbsp;[Introduction](introduction.md);&nbsp; 
&#11047;&nbsp;[Paths](paths.md);&nbsp; 
&#11047;&nbsp;[C&nbsp;code](c.md);&nbsp; 
&#11047;&nbsp;**JSON&nbsp;output**;&nbsp; 
&#11047;&nbsp;[TSV&nbsp;output&nbsp;and&nbsp;a&nbsp;spreadsheet](tsv.md);&nbsp; 
&#11047;&nbsp;[SVG&nbsp;output](svg.md);&nbsp; 
&#11047;&nbsp;[PostScript](postscript_distillable.md);&nbsp; 
&#11047;&nbsp;[Physical&nbsp;tiling](physical_tiling.md).

<a name="internal-links"></a>
*Internal links*: 
&#11048;&nbsp;[Top](#top);&nbsp; 
&#11048;&nbsp;[Doc&nbsp;links](#doc-links);&nbsp; 
&#11048;&nbsp;[Internal&nbsp;links](#internal-links);&nbsp; 
&#11048;&nbsp;[Example&nbsp;output](#example-output);&nbsp; 
&#11048;&nbsp;[JSON](#json)&nbsp; 
(&#11051;&nbsp;[Tilings](#tilings),&nbsp; 
&#11051;&nbsp;[Rhombi](#rhombi),&nbsp; 
&#11051;&nbsp;[Paths](#paths),&nbsp; 
&#11051;&nbsp;[PathStats](#pathstats),&nbsp; 
&#11051;&nbsp;[Boundary](#boundary));&nbsp; 
&#11048;&nbsp;[End](#end).

<a name="example-output"></a>
## Example output ##

[Penrose_09.json.zip](../data/Penrose_09.json.zip) is &asymp;&#8239;7.9&#8239;MiB; uncompressed &asymp;&#8239;80&#8239;MiB.

Subsequent recursions of JSON files are big, as listed in table in [C&nbsp;code](c.md). 
Hence transmitting subsequent JSONs would be less efficient than regenerating them. 
If you need more, compile and generate locally.


<a name="json"></a>
## JSON ##

The <kbd>.json</kbd> export format is the maximal output: all generated data that might possibly be useful are in the JSON. 
For post&#8209;processing including selection, the <kbd>.json</kbd> is the most complete and most machine&#8209;comprehensible export format. 
Hence it is the best format for being absorbed by another system.

* The <kbd>.json</kbd> is an array of tilings. 

* <a name="tilings"></a>Each tiling is a dictionary, containing 
    - strings `DataAsOf`, `Licence`, `URL`, and `Author`;
    - integers `TilingId`, `NumFats`, `NumThins`, `NumThins_0T4F` (the number of thins with zero thin neighbours and four fat neighbours), `NumThins_1T3F` (one thin, three fats), `NumPathsClosed`, `NumPathsOpen`, `NumPathStats`, `BoundingPathNumVertices`;
    - number `EdgeLength` always being `1`;
    - number `InternalToC_EdgeLength`, being the pre&#8209;export edgelength within the C;
    - string `SeedType` describing `tilingId` 0;
    - Boolean `AxisAligned`, being true if orientations are integer multiples of 18&deg;;
    - integers `MinX_RhId`, `MaxX_RhId`, `MinY_RhId`, `MaxY_RhId`, being the Ids of the extremal rhombi;
    - numbers `MinX`, `MaxX`, `MinY`, `MaxY` (which for some purposes could need to be adjusted by half of a line width);
    - number `RadiusMax` being the distance of the point furthest from (0,0);
    - number `RadiusShortOpen` being the largest radius that has paths that are either closed, or of length equal to the longest open path;
    - integers `InternalToC_sizeof_Rhombus`, `InternalToC_sizeof_Path`, `InternalToC_sizeof_PathStats`, `InternalToC_NumForWhichMallocd_Rhombi`, `InternalToC_NumForWhichMallocd_Paths`, `InternalToC_NumForWhichMallocd_PathStats`, and  `PersistentSumSimple_malloc`. The first three are C&rsquo;s `sizeof()` for `.rhombi`, `.path`, and `.pathStat`. The next three are how many of these are allocated. The last is a sum-product, being as an approximation to the C&rsquo;s memory usage, the plain sum of this tiling&rsquo;s `malloc()`. I.e., not cumulative sum, ignoring temporary memory assignments, and ignoring alignment and page boundary trickery;
    - numbers C execution times `SecondsToStartExportFromStartFirstTiling` and `SecondsToStartExportFromStartThisTiling`;
    - array `Rhombi` (described below);
    - array `Paths` (described below);
    - array `PathStats` (described below);
    - array `RhombiBoundingPath` (described below);
    - string `FileTimeString`, being the time string, if any, used by C in file names.


* <a name="rhombi"></a>Each element of the `Rhombi` array, each rhombus, is a dictionary. All rhombi dictionaries contain:
    - integer `RhId`, zero&#8209;based Id;
    - Boolean `IsFat`: `true`&nbsp;&Longleftrightarrow;&nbsp;angles of 72&deg;, 108&deg;, 72&deg;, 108&deg; and `false`&nbsp;&Longleftrightarrow;&nbsp;36&deg;, 144&deg;, 36&deg;, 144&deg;;
    - numbers `Xn`, `Yn`, `Xs`, `Ys`, `Xe`, `Ye`, `Xw`, `Yw`, being the *x* and *y* coordinates of the north, south, east and west vertices;
    - number `AngleDeg`, being the orientation of the rhombus.
    - array `Neighbours`, each item being a dictionary containing:
        * string `Edge`, being `"NE"` or `"SE"`or `"SW"` or `"NW"`,
        * integer `RhId` (the Id of the neighbour),
        * integer `NNN`, &ge;&#8239;0 and &le;&#8239;3, _neighbour&rsquo;s neighbour number_, being the item of the neighbour&rsquo;s `Neighbours` that points back to this rhombus.

* Fat rhombus&rsquo;s dictionaries also contain:
    - integer `PathId`, being the path of which this fat is a member;
    - integer `WithinPathNum`, &ge;&#8239;0 and &le;&#8239;path&nbsp;length&nbsp;&minus;&nbsp;1.

* If a Fat rhombus is part of a closed path, its dictionary also has:
    - string `EdgeClosestToPathCentre`, being `"NE"` or `"SE"`or `"SW"` or `"NW"`.

* Some thin rhombus&rsquo;s dictionaries also contain:
    - integer `PathId_ShortestOuter`, being the shortest, i.e. most immediate, path enclosed this thin. Absent if there is no enclosing path.

* Some rhombus&rsquo;s dictionaries also contain:
    - integer `FilledType`, being, for those rhombi inserted with `holesFill()`, the type of fill used.


* <a name="paths"></a>Each element of the `Paths` array, each path, is a dictionary. All path dictionaries contain:
    - integer `PathId`, zero&#8209;based Id;
    - Boolean `Closed`;
    - integer `Length`, if the path is `Closed` the `Length` being one of 5, 15, 25, 55, 105, 215, 425, 855, 1705, 3415, 6825, 13655, 27305, 54615, 109225, 218455, 436905, &hellip;,&nbsp; =&nbsp;(2<small><sup>*n*</sup></small>&nbsp;&minus;&nbsp;(&minus;1)<small><sup>*n*</sup></small>)&times;5&frasl;3;
    - integer `Rank`, for open paths being &minus;1, for closed paths being the _n_ in [the table on the Paths page](paths.md#paths_table). Reminder:
        > Within a closed path of rank *n*&nbsp;&ge;&nbsp;3, the largest enclosed path is of rank *n*&nbsp;&minus;&nbsp;2, of which there is only one. Inside the *n* are none of the *n*&nbsp;&minus;&nbsp;1; none of the *n*&nbsp;&minus;&nbsp;3; and, assuming *n*&nbsp;&ge;&nbsp;5, of the *n*&nbsp;&minus;&nbsp;4 there are six, being five directly inside and one inside the *n*&nbsp;&minus;&nbsp;2. 
    - Boolean `ArcLoopGood` &Longleftrightarrow; a complete arc loop can be made. This requires that the path is `Closed`, and either its `Rank` is odd, or all the path&rsquo;s fats and all their neighbours have four neighbours;
    - integer `PathStatId`, being the zero&#8209;based pointer into the array `PathStats` (described below).
    - numbers `MinX`, `MaxX`, `MinY`, `MaxY`;
    - integer `RhPathStart`, being the rhombus in this path for which `WithinPathNum` is `0`.

* Each element of `Paths` that is a `Closed` path also contains:
    - numbers `CentreX`, `CentreY` (using British spelling);
    - integer `RhId_PathCentreFurthest`, being one of the rhombi that is furthest from the centre (`RhPathStart` being one of those that is closest);
    - numbers `RadiusMin` and `RadiusMax`, both measured from path centre to the centre of each rhombus;
    - integer `InsideThis_NumFats` and `InsideThis_NumThins`, being the number of tiles immediately inside this path, so not including those inside a path inside this path, and not including the fats in the path itself;
    - integer `InsideDeep_NumFats` and `InsideDeep_NumThins`, being the number of tiles immediately inside this path at arbitrary depth, but not including the fats in the path itself;
    - number `Orient`, being an angle distinguishing the two possible orientations, &pm;&#8239;36&deg; apart, of a path of particular Rank.

* Each element of `Paths`, that is open&nbsp;&Longleftrightarrow;&nbsp;<code>!&nbsp;Closed</code>, also contains:
    - integer `RhId_OpenPathEnd`, being the fat rhombus at the other end of the open path from `RhPathStart`.

* Each element of `Paths`, that is a `Closed` path of `Length`&nbsp;&Equal;&nbsp;`5`, also contains:
    - Boolean `Pointy`, identifying which of the two types of closed 5&#8209;path this is.

* Each element of `Paths`, that is a `Closed` path of `Length`&nbsp;&ge;&nbsp;`15`, also contains:
    - integer `RhId_ThinWithin_First`, being the least of the `RhId` of those thins immediately inside the path;
    - integer `RhId_ThinWithin_Last`, being the largest of the `RhId` of those thins immediately inside the path.

* Some closed path&rsquo;s dictionaries also contain:
    - integer `PathId_ShortestOuter`, being the shortest, i.e. most immediate, path enclosing this path. Absent if there is no enclosing path.

* <a name="pathstats"></a>The array `PathStats` is intended to answer questions such as &ldquo;How many closed length&#8209;105 paths are there?&rdquo;. It has one item for each {`Length`, `Closed`, and where relevant `Pointy`}. Each element contains:
    - integer `PathStatId`;
    - Boolean `PathClosed`;
    - integer `PathLength`;
    - for `Closed` paths of `Length`&nbsp;&Equal;&nbsp;`5`, a Boolean `Pointy`;
    - integer `Rank`, being the _n_ in [the table on the Paths page](paths.md#paths_table).
    - integers `PathId_First` and `PathId_Last`;
    - for `Closed` paths, integers `MaxNumThisFats`, `MaxNumThisThins`, `MaxNumDeepFats`, `MaxNumDeepThins` (originally computed as insideness error&#8209;checking);
    - numbers `WidthMax`, `HeightMax`, the maxima being over all paths;
    - `RadiusMin`, `RadiusMax`, being the radius from the centre of each path to the centres of the closest and furthest rhombi;
    - array of integers `PathIds`, being pointers into the `Paths` array, and consistent with `NumPaths`, `PathId_First`, and `PathId_Last`.

* <a name="boundary"></a>The array `RhombiBoundingPath` contains points on the outermost path, likely to construct an opaque&#8209;white background. 
Each element contains:
    - integer `RhId`;
    - string `Corner`;
    - double `X`;
    - double `Y`.

<a name="end"></a>

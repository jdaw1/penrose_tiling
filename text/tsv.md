<a name="top"></a>
# Penrose Tilings: TSV output and a spreadsheet #

## Contents ##

<a name="doc-links"></a>
*Documentation links*:&nbsp; 
&#11047;&nbsp;[Introduction](introduction.md);&nbsp; 
&#11047;&nbsp;[Paths](paths.md);&nbsp; 
&#11047;&nbsp;[C&nbsp;code](c.md);&nbsp; 
&#11047;&nbsp;[JSON&nbsp;output](json.md);&nbsp; 
&#11047;&nbsp;**TSV&nbsp;output&nbsp;and&nbsp;a&nbsp;spreadsheet**;&nbsp; 
&#11047;&nbsp;[SVG&nbsp;output](svg.md);&nbsp; 
&#11047;&nbsp;[PostScript](postscript_distillable.md);&nbsp; 
&#11047;&nbsp;[Physical&nbsp;tiling](physical_tiling.md).

<a name="internal-links"></a>
*Internal links*: 
&#11048;&nbsp;[Top](#top);&nbsp; 
&#11048;&nbsp;[Doc&nbsp;links](#doc-links);&nbsp; 
&#11048;&nbsp;[Internal&nbsp;links](#internal-links);&nbsp; 
&#11048;&nbsp;[Files](#files);&nbsp; 
&#11048;&nbsp;[Range&nbsp;Names](#range-names);&nbsp; 
&#11048;&nbsp;[Table&nbsp;Names](#table-names);&nbsp; 
&#11048;&nbsp;[Tiling&nbsp;num](#tiling-number);&nbsp; 
&#11048;&nbsp;[Fields](#fields);&nbsp; 
&#11048;&nbsp;[Example Spreadsheet](#spreadsheet)&nbsp; 
(&#11051;&nbsp;[image](#excel-chart-image);&nbsp; 
&#11051;&nbsp;[series](#excel-chart-series));&nbsp; 
&#11048;&nbsp;[End](#end).


<a name="files"></a>
## Files ##

Files:&nbsp;&nbsp; 
[Penrose.xlsx](../data/Penrose.xlsx);&nbsp;&nbsp; 
[modChartSize.vba](../vba/modChartSize.vba),&nbsp;&nbsp; 
[modChartAxis.vba](../vba/modChartAxis.vba),&nbsp;&nbsp; 
[modRangeNames.vba](../vba/modRangeNames.vba);&nbsp;&nbsp; 
[Penrose_10.tsv.zip](../data/Penrose_10.tsv.zip).

<a name="tsv"></a>
## TSV ##

TSV, tab-separated values, is a very convenient format for text data for input into a spreadsheet. 
It is slightly more spreadsheet-idiomatic than comma-separated, as copy-pasting text TSV into a spreadsheet just works. 
And the structure of this TSV output is optimised for use in a spreadsheet.

Behold!

<div align="center">

![TSV opened in Mac Excel](../images/Penrose_tsv.png)

</div>

There are blocks of data, each block beginning with a row intended to become range names. 
To assist with range name management there is [VBA](https://github.com/jdaw1/penrose_tiling/tree/main/vba/), discussed below. 

But the overall structure of the data, and the meaning of its fields, resembles that in the [JSON&nbsp;output](json.md), to which readers are referred. 

<a name="range-names"></a>The intended range names all have the form *TableName*.*FieldName*.

<a name="table-names"></a>The table names begin:
* `T_`, being single values applicable to the whole tiling,
* `PthStat_` being arrays of PathStats,
* `Pth_`, being arrays of paths,
* `Rh_`, being arrays of rhombi,
* `Bndry_`, being the polygon bounding the whole tiling.

<a name="tiling-number"></a>There is then a two-digit tiling number. I.e., range names begin with&mdash;the table names are&mdash;strings of the form<br>&nbsp;&nbsp;&nbsp;&nbsp;`T_00.`, `PthStat_00.`, `Pth_00.`, `Rh_00.`, `Bndry_00.`,<br>&nbsp;&nbsp;&nbsp;&nbsp;`T_01.`, `PthStat_01.`, `Pth_01.`, `Rh_01.`, `Bndry_01.`,<br>&nbsp;&nbsp;&nbsp;&nbsp;`T_02.`, `PthStat_02.`, `Pth_02.`, `Rh_02.`, `Bndry_02.`, etc.

<a name="fields"></a>After the dot is a field name. 
Broadly, these match the names and meanings of those in the [JSON&nbsp;output](json.md), except that values absent in the JSON are here the Excel&#8209;idiomatic&nbsp;`#N/A`. 
These names and meanings are not repeated here.

Additionally, in the PathStats, the `InteriorsConsistent` is a vestigial check, likely not needed by the user. 
If insideness is computed consistently, then, for any length of closed path, the number of paths with the maximum number of fats within will equal the number of paths. 
So, for closed paths, `InteriorsConsistent` is true if all of {`NumPaths`, `MaxNumThisFats_Num`, `MaxNumThisThins_Num`, `MaxNumDeepFats_Num`, `MaxNumDeepThins_Num`} are equal.


<a name="spreadsheet"></a>
## Example Spreadsheet ##

There is an example spreadsheet containing intricate chart&#8209;plotting formulae. 
For most Excel&#8209;esque tasks likely to be attempted with this data, this spreadsheet is strongly recommended as a starting point. 

However, it is insecure to download from the internet macro-enabled documents, and hence many corporate firewalls, sensibly, block them. 
But this this spreadsheet needs a small amount of macro-support: 
* For standard range name handling (all of which should be built into Excel, tut tut): `RangeNames_DeleteRef()`, which is one of a set of my standard VBA routines so also included are my standard `RangeNames_DeleteBeginningWith()`, `RangeNames_DeleteContaining()`, and `RangeNames_DeDuplicate()`.
* To make range names given the particular structure of the <kbd>.tsv</kbd> output: `RangeNamesPenrose_Create()`.
* To set the scale of an Excel chart axis (partly because the built-in automatic scaling is just awful, tut tut): `Axis_Scale()`.
* To return the size of a chart&rsquo;s plot area, so that scaling can be chosen to make actually equal _x_ and _y_ distances seem optically equal.

So read or have your AI check all of [modChartSize.vba](../vba/modChartSize.vba), [modChartAxis.vba](../vba/modChartAxis.vba), and [modRangeNames.vba](../vba/modRangeNames.vba), then add them as modules in the example spreadsheet.


In the spreadsheet are instructions for replacing the TSV, which for simplicity of version control are not repeated here.

<a name="excel-chart-image"></a>
There follows a PNG of a chart made by the spreadsheet.

<div align="center">

![TSV opened in Mac Excel](../images/Penrose_excel_chart.png)

</div>

Of course, the user can play and alter and delete, and copy parts with variations. 
That is the purpose of a spreadsheet. 

<a name="excel-chart-series"></a>
The chart has ten series. 

1. The boundary of the whole tiling, which is outside the shown region.

2. The shading of the thins, as lines no markers. (In Excel shading in an abomination; this shading is therefore an abomination; the spill formula by which the plottable series are made therefore must be an abomination, and indeed is an abomination. Microsoft:&nbsp;[tut&nbsp;tut](https://feedbackportal.microsoft.com/feedback/idea/2cc833e2-d1fe-ef11-a4dd-7c1e52ead3c1).)

3. Edges of all the rhombi, as lines no markers.

4. The round centres of the closed non-pointy 5-paths, shown as markers no lines.

5. There is an identified path, chosen in range name `Chart.PathId_Important`, in the pictured example having PathId &Equal; `13`. This series is the centres of the thins that are touching that path but outside it, shown as markers no lines.

6. Centres of the thins that are immediately inside the path (so not inside a path inside the path), shown as markers no lines.

7. Paths immediately inside the chosen path.

8. The chosen path itself.

9. Tiny dot markers in the north corner of all rhombi.

10. Path labels, showing length (except for 5s) and Id, as no markers no lines only labels.

<a name="end"></a>

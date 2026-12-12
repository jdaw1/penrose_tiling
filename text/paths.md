<a name="top"></a>
# Penrose Tilings: Paths #

## Contents ##

<a name="doc-links"></a>
*Documentation links*:&nbsp; 
&#11047;&nbsp;[Introduction](introduction.md);&nbsp; 
&#11047;&nbsp;**Paths**;&nbsp; 
&#11047;&nbsp;[C&nbsp;code](c.md);&nbsp; 
&#11047;&nbsp;[JSON&nbsp;output](json.md);&nbsp; 
&#11047;&nbsp;[TSV&nbsp;output&nbsp;and&nbsp;a&nbsp;spreadsheet](tsv.md);&nbsp; 
&#11047;&nbsp;[SVG&nbsp;output](svg.md);&nbsp; 
&#11047;&nbsp;[PostScript](postscript_distillable.md);&nbsp; 
&#11047;&nbsp;[Physical&nbsp;tiling](physical_tiling.md).

<a name="internal-links"></a>
*Internal links*: 
&#11048;&nbsp;[Top](#top);&nbsp; 
&#11048;&nbsp;[Doc&nbsp;links](#doc-links);&nbsp; 
&#11048;&nbsp;[Internal&nbsp;links](#internal-links);&nbsp; 
&#11048;&nbsp;[Paths](#paths);&nbsp; 
&#11048;&nbsp;[Closed&nbsp;paths](#closed-paths);&nbsp; 
&#11048;&nbsp;[Specific&nbsp;closed&nbsp;paths](#specific-closed-paths);&nbsp; 
&#11048;&nbsp;[Dimensionality](#dimensionality);&nbsp; 
&#11048;&nbsp;[Counts&nbsp;of&nbsp;closed&nbsp;paths](#counts);&nbsp; 
&#11048;&nbsp;[Average&nbsp;lengths](#average-lengths);&nbsp; 
&#10008;&nbsp;[Bug,&nbsp;Chromium&nbsp;|&nbsp;Git&nbsp;markdown](#rendering-bug);&nbsp; 
&#11048;&nbsp;[End](#end).

<a name="paths"></a>
## Paths ##

My hope is that somewhere somebody makes a big Penrose tiling, in which paths are coloured by length. 
Paths are interesting to me, more interesting than tiles. 
This page describes observed properties of paths. 

Much of this observed data, in the table and elsewhere on this page, seems not to have been said elsewhere. 
But much of what is said is here is observation, rather than proof. 
Please, with proof or disproof or claim of prior art, raise an issue with appropriate content or links. 
Appropriate acknowledgement, if necessary with corrections, would happen.

Each fat tiles has two fat neighbours. 
Hence fat tiles form paths.

Tiles are orientated. 
That is, for each fat tile, one of its acute 72&deg; corners is &lsquo;north&rsquo;, with east-south-west clockwise from north. 
For the thins, one of the obtuse 144&deg; corners is &lsquo;north&rsquo;. 
This need not matter when laying tiles, but matters for the computation. 
In the following diagram tiles&rsquo; north corners have been marked with small circles, and paths have been coloured by length.

<div align="center">

![tilingId=09, extract, in colour, with norths marked](../images/Penrose_Rh_09_clipped_norths.svg)

</div>

(Note: these north&#8209;corner circles were added to the SVG by a small alteration, done by hand, taking only a few minutes, each marked with the comment &ldquo;<code>\<\!\-\- north-corner circle \-\-\></code>&rdquo;. 
Do search for and play with the three lines containing that &mdash; for thin tiles, fats in closed paths, and fats in open paths. 
The output really is user&#8209;changeable.)


<a name="closed-paths"></a>
## Closed paths ##

Paths that don&rsquo;t reach the edge are closed, and there are such paths only of particular lengths:&nbsp;&nbsp; 5,&nbsp;&nbsp; 5 (two types of 5&#8209;path),&nbsp;&nbsp; 15,&nbsp;&nbsp; 25,&nbsp;&nbsp; 55,&nbsp;&nbsp; 105,&nbsp;&nbsp; 215,&nbsp;&nbsp; 425,&nbsp;&nbsp; 855,&nbsp;&nbsp; 1,705,&nbsp;&nbsp; 3,415,&nbsp;&nbsp; 6,825,&nbsp;&nbsp; 13,655,&nbsp;&nbsp; 27,305,&nbsp;&nbsp; 54,615,&nbsp;&nbsp; 109,225,&nbsp;&nbsp; 218,455,&nbsp;&nbsp; 436,905,&nbsp;&nbsp; 873,815,&nbsp;&nbsp; 1,747,625,&nbsp;&nbsp;&nbsp;&hellip;,&nbsp;&nbsp; [<i>n</i>&#8239;&minus;&#8239;2]&#8239;&times;&#8239;2&nbsp;+&nbsp;[<i>n</i>&#8239;&minus;&#8239;1]&nbsp; =&nbsp;&nbsp;(2<small><sup><i>n</i></sup></small>&nbsp;&minus;&nbsp;(&minus;1)<small><sup><i>n</i></sup></small>)&#8239;&times;&#8239;5&frasl;3. 
All closed paths have rotational symmetry of order&nbsp;5, and have lines of reflection symmetry every 36&deg;.

Within a closed path of rank <i>n</i>&nbsp;&ge;&nbsp;3, the largest enclosed path is of rank <i>n</i>&nbsp;&minus;&nbsp;2, of which there is only one.
Inside the <i>n</i> are none of the <i>n</i>&nbsp;&minus;&nbsp;1; none of the <i>n</i>&nbsp;&minus;&nbsp;3; and, assuming <i>n</i>&nbsp;&ge;&nbsp;5, of the <i>n</i>&nbsp;&minus;&nbsp;4 there are six, being five directly inside and one inside the <i>n</i>&nbsp;&minus;&nbsp;2.

<a name="specific-closed-paths"></a>
## Specific closed paths ##

The next table contains much about such closed paths. 
In it:
* &phi; =&nbsp;the [golden ratio](https://en.wikipedia.org/wiki/Golden_ratio) =&nbsp;&frac12;(&radic;5&nbsp;+&nbsp;1) &asymp;&nbsp;1.618;
* &phi;<small><sup>2</sup></small>&nbsp; =&nbsp;&nbsp;&frac12;(&radic;5&nbsp;+&nbsp;3)&nbsp; =&nbsp;&nbsp;&phi;&nbsp;+&nbsp;1 &asymp;&nbsp;2.618;
* &phi;<small><sup>&minus;1</sup></small>&nbsp; =&nbsp;&nbsp;&frac12;(&radic;5&nbsp;&minus;&nbsp;1)&nbsp; =&nbsp;&nbsp;&phi;&nbsp;&minus;&nbsp;1 &asymp;&nbsp;0.618;
* &phi;<small><sup>&minus;2</sup></small>&nbsp; =&nbsp;&nbsp;&frac12;(3&nbsp;&minus;&nbsp;&radic;5)&nbsp; =&nbsp;&nbsp;2&nbsp;&minus;&nbsp;&phi; &asymp;&nbsp;0.381966.

<a name="paths_table"></a>

| <i>n</i>&nbsp;=<br>Path<br>Rank |   Length | Num<br>Interior<br>Fats | Num<br>Interior<br>Thins | Outward<br>direction | Radius<br>Min<br>&divide;Edge | Radius<br>Max<br>&divide;Edge |
|----:|---------:|-----------:|----------:|------:|--------:|--------:|
|   1 |  Round&#8209;5 |    0 |         0 | North |    0.81 |    0.81 |
|   2 | Pointy&#8209;5 |    0 |         0 | South |    0.81 |    0.81 |
|   3 |       15 |          5 |         5 | North |    2.02 |    2.43 |
|   4 |       25 |          5 |        10 | South |    1.81 |    3.31 |
|   5 |       55 |         45 |        40 | North |    3.61 |    6.66 |
|   6 |      105 |         80 |        85 | South |    4.43 |   10.14 |
|   7 |      215 |        350 |       270 | North |    7.83 |   17.75 |
|   8 |      425 |        760 |       620 | South |   11.28 |   28.07 |
|   9 |      855 |      2,565 |     1,805 | North |   18.91 |   46.79 |
|  10 |    1,705 |      6,085 |     4,370 | South |   29.23 |   75.05 |
|  11 |    3,415 |     18,245 |    12,160 | North |   47.94 |  122.80 |
|  12 |    6,825 |     45,240 |    30,405 | South |   76.20 |  198.04 |
|  13 |   13,655 |    127,710 |    82,470 | North |  123.96 |  321.81 |
|  14 |   27,305 |    324,240 |   210,180 | South |  199.20 |  520.04 |
|  15 |   54,615 |    885,965 |   561,725 | North |  322.96 |  842.81 |
|  16 |  109,225 |  2,279,045 | 1,447,690 | South |  521.19 | 1363.04 |
|  17 |  218,455 |  6,115,005 | 3,835,960 | North |  843.96 | 2206.81 |
|  18 |  436,905 | 15,847,520 | 9,950,965 | South | 1364.19 | 3570.04 |=  2 * I17   +   4 * I16   -   7 * I15   +   2 * I14
| Recursion | [<i>n</i>&minus;1]<br>+2&nbsp;&times;&nbsp;[<i>n</i>&minus;2]<br>&nbsp;<br>&nbsp;<br>&nbsp;<br>&nbsp; | 2&nbsp;&times;&nbsp;[<i>n</i>&minus;1]<br>+6&nbsp;&times;&nbsp;[<i>n</i>&minus;2]<br>&minus;9&nbsp;&times;&nbsp;[<i>n</i>&minus;3]<br>&minus;8&nbsp;&times;&nbsp;[<i>n</i>&minus;4]<br>+4&nbsp;&times;&nbsp;[<i>n</i>&minus;5]<br>+&nbsp;5 | 2&nbsp;&times;&nbsp;[<i>n</i>&minus;1]<br>+4&nbsp;&times;&nbsp;[<i>n</i>&minus;2]<br>&minus;7&nbsp;&times;&nbsp;[<i>n</i>&minus;3]<br>+2&nbsp;&times;&nbsp;[<i>n</i>&minus;4]<br>&nbsp;<br>&nbsp; | +180&deg; | Even&DoubleLongRightArrow;<br>3&nbsp;&times;&nbsp;[<i>n</i>&minus;2]<br>&minus;&nbsp;[<i>n</i>&minus;4]<br>&minus;&frac14;(3&#8239;&minus;&#8239;&radic;5)<br><br>Odd&DoubleLongRightArrow;<br>Non-linear | Odd&DoubleLongRightArrow;<br>3&nbsp;&times;&nbsp;[<i>n</i>&minus;2]<br>&minus;&nbsp;[<i>n</i>&minus;4]<br>+&frac14;(3&#8239;&minus;&#8239;&radic;5)<br><br>Even&DoubleLongRightArrow;<br>Non-linear |
| Formula | (2<small><sup><i>n</i></sup></small>&nbsp;&minus;&nbsp;(&minus;1)<small><sup><i>n</i></sup></small>)<br>&times;&nbsp;5&frasl;3 | &phi;<small><sup>2<i>n</i></sup></small>&#8239;(7&radic;5&#8239;&minus;&#8239;5)/22<br>&minus;&nbsp;&phi;<small><sup>&minus;2<i>n</i></sup></small>&#8239;(7&radic;5&#8239;+&#8239;5)/22<br>&minus;&nbsp;(&minus;2)<small><sup><i>n</i></sup></small>&nbsp;&times;&nbsp;25&frasl;66<br>+&nbsp;5&frasl;6<br>&minus;&nbsp;2<small><sup><i>n</i></sup></small>&nbsp;&times;&nbsp;5&frasl;6<br>+&nbsp;(&minus;1)<small><sup><i>n</i></sup></small>&nbsp;&times;&nbsp;5&frasl;6 | &phi;<small><sup>2<i>n</i></sup></small>&nbsp;(10&#8239;&minus;&#8239;3&radic;5)/11<br>+&nbsp;&phi;<small><sup>&minus;2<i>n</i></sup></small>&#8239;(10&#8239;+&#8239;3&radic;5)/11<br>&minus;&nbsp;(&minus;2)<small><sup><i>n</i></sup></small>&nbsp;&times;&nbsp;5&frasl;33<br>&minus;&nbsp;5&frasl;3<br>&nbsp;<br>&nbsp; | Odd&DoubleLongRightArrow;N<br>Even&DoubleLongRightArrow;S | Even&DoubleLongRightArrow;<br>&phi;<small><sup><i>n</i>&minus;3</sup></small><br>+&#8239;&frac12;&#8239;&phi;<small><sup>&minus;2</sup></small><br><br>Odd, <i>n</i>&#8239;&ge;&#8239;3&DoubleLongRightArrow;<br>&frac12;&#8239;&phi;<small><sup>&minus;3</sup></small>&#8239;&radic;(<br>&frac12;(83&#8239;+&#8239;37&radic;5)<br>+&#8239;(17&#8239;+&#8239;7&radic;5)&#8239;&phi;<small><sup><i>n</i></sup></small><br>+&#8239;4&#8239;&phi;<small><sup>2<i>n</i></sup></small>&nbsp;&nbsp;) | Odd&DoubleLongRightArrow;<br>&phi;<small><sup><i>n</i>&minus;1</sup></small><br>&minus;&#8239;&frac14;(3&#8239;&minus;&#8239;&radic;5)<br><br>Even&DoubleLongRightArrow;<br>&frac12;&radic;(<br>&frac12;&#8239;(7&#8239;+&#8239;&radic;5)<br>&minus;&#8239;&phi;<small><sup><i>n</i></sup></small>(7&#8239;&minus;&#8239;&radic;5)<br>+&#8239;4&#8239;&phi;<small><sup>2<i>n</i>&minus;2</sup></small>&nbsp;&nbsp;) |
| Limit&nbsp;&#8784; | 2<small><sup><i>n</i></sup></small>&nbsp;&times;&nbsp;5&frasl;3<br>&doteq;&#8239;3.97&times;<br>&#8239;(&radic;*thin*)<small><sup>ln(2)/ln(&phi;)</sup></small><br>&asymp;&nbsp;2.81&#8239;&times;<br>(&radic;*fat*)<small><sup>ln(2)/ln(&phi;)</sup></small> | *fat*&nbsp;=<br>&phi;<small><sup>2<i>n</i></sup></small>&#8239;(7&radic;5&#8239;&minus;&#8239;5)/22<br>&asymp;&nbsp;0.484&nbsp;&phi;<small><sup>2<i>n</i></sup></small> | *thin*&nbsp;=&nbsp;&phi;<small><sup>&minus;1</sup></small>&#8239;*fat*&nbsp;=<br>&phi;<small><sup>2<i>n</i></sup></small>&#8239;(10&#8239;&minus;&#8239;3&radic;5)/11<br>&asymp;&nbsp;0.299&nbsp;&phi;<small><sup>2<i>n</i></sup></small>  | &NotExists; | &phi;<small><sup><i>n</i>&minus;3</sup></small> | &phi;<small><sup><i>n</i>&minus;1</sup></small> |

The min|max radii are from the centre of the path to the centre of the closest|furthest tile. 
From these the closest|furthest vertices of even|odd paths are &mp;&#8239;Cos[36&deg;]&nbsp;=&nbsp;&mp;&#8239;&frac12;&#8239;&phi;. 
For odd|even paths, by Pythagorus, the radius to the extremal vertex is, from the max|min of the path of rank <i>n</i>&mp;2:&nbsp; 
&radic;(&nbsp;Cos[18&deg;]&sup2;&nbsp;+&nbsp;(<i>r</i><small><sub><i>n</i>&mp;2</sub></small>&nbsp;&pm;&nbsp;Cos[36&deg;]&nbsp;&mp;&nbsp;Sin[18&deg;])&sup2;&nbsp;)&nbsp; 
=&nbsp;&nbsp;&radic;(&nbsp;&frac58;&#8239;+&#8239;&frac18;&radic;5&#8239;+&#8239;(<i>r</i><small><sub><i>n</i>&mp;2</sub></small>&#8239;&pm;&#8239;&frac12;)&sup2;&nbsp;), which will not much simplify.


<a name="dimensionality"></a>
## Dimensionality ##

<img align="right" width="256" height="256" src="../images/dimension_ln7or8_ln4.svg">

Observe that the length of a long path varies as the square root of its area (which is a linear measure) to the power of [ln(2)](https://en.wikipedia.org/wiki/Natural_logarithm_of_2)&#8239;/&#8239;[ln](https://en.wikipedia.org/wiki/Natural_logarithm)([&phi;](https://en.wikipedia.org/wiki/Golden_ratio))&nbsp;&asymp;&nbsp;1.44042. 
Given that, the [box&#8209;counting dimension](https://en.wikipedia.org/wiki/Minkowski%E2%80%93Bouligand_dimension) of long paths tends to ln(2)&#8239;/&#8239;ln(&phi;)&nbsp;&asymp;&nbsp;1.44. 
(Technicality: trivially, ln(2)&#8239;/&#8239;ln(&phi;)&nbsp;&NotElement;&nbsp;[&Qopf;](https://en.wikipedia.org/wiki/Rational_number), and hence by the [Gelfond&#8209;Schneider theorem](https://en.wikipedia.org/wiki/Gelfond%E2%80%93Schneider_theorem#mwNQ) is [transcendental](https://en.wikipedia.org/wiki/Transcendental_number).) 

As a comparison, on the right is an image which switches between two variations of a [Sierpi&nacute;ski gasket](https://en.wikipedia.org/wiki/Sierpi%C5%84ski_triangle), the sparser of dimension ln(7)&#8239;/&#8239;ln(4) &asymp;&nbsp;1.4037 &asymp;&nbsp;Penrose path <b>&minus;&nbsp;0.0367</b>, 
and the fuller of dimension ln(8)&#8239;/&#8239;ln(4) =&nbsp;1.5 &asymp;&nbsp;Penrose path <b>+&nbsp;0.0596</b>. 
So a long fat&#8209;tile path has limiting dimension between these two. 
Better Sierpi&nacute;ski approximations include [ln(20)&#8239;/&#8239;ln(8)](../images/dimension_ln20_ln8.svg), ln(2507)&#8239;/&#8239;ln(229), and ln(22356)&#8239;/&#8239;ln(1046).


<a name="counts"></a>
## Counts of closed paths ##

In the generated tilings (listed on [C&nbsp;code](c.md) page), `tilingId`&#8239;&ge;&#8239;4, the observed data is consistent with there being:  
* 1 closed path of the greatest rank;
* None of rank one lower;
* 6 of rank = greatest&nbsp;&minus;&nbsp;2;
* 10 of rank = greatest&nbsp;&minus;&nbsp;3;
* 36 of rank = greatest&nbsp;&minus;&nbsp;4;
* Beyond which the count seems to be 1&nbsp;+&nbsp;[_n_+5]
&minus;&nbsp;[_n_+4]
&minus;&nbsp;5&#8239;&times;&#8239;[_n_+3]
+&nbsp;[_n_+2]
+&nbsp;3&#8239;&times;&#8239;[_n_+1].

If correct, for paths of rank =&nbsp;greatest&nbsp;&minus;&nbsp;_k_&nbsp;&ge;&nbsp;1, the number of instances is&nbsp; 
&frac12;&nbsp;&nbsp;+&nbsp;&nbsp;5&frasl;2&#8239;(&minus;1)<small><sup>_k_</sup></small>&nbsp; 
&minus;&nbsp;&nbsp;&frac12;&radic;5&#8239;(&phi;<small><sup>*k*&minus;1</sup></small>&nbsp;&minus;&nbsp;(&minus;&phi;)<small><sup>1&minus;_k_</sup></small>)&nbsp; 
+&nbsp;&nbsp;&frac12;(&phi;<small><sup>2*k*+1</sup></small>&nbsp;&minus;&nbsp;&nbsp;&phi;<small><sup>&minus;2*k*&minus;1</sup></small>), and
path counts are&nbsp;&nbsp; 1,&nbsp;&nbsp; 0,&nbsp;&nbsp; 6,&nbsp;&nbsp; 10,&nbsp;&nbsp; 36,&nbsp;&nbsp; 90,&nbsp;&nbsp; 251,&nbsp;&nbsp; 660,&nbsp;&nbsp; 1,756,&nbsp;&nbsp; 4,620,&nbsp;&nbsp; 12,156,&nbsp;&nbsp; 31,900,&nbsp;&nbsp; 83,661,&nbsp;&nbsp; 219,240,&nbsp;&nbsp; 574,346,&nbsp;&nbsp; 1,504,230,&nbsp;&nbsp; 3,939,076,&nbsp;&nbsp; 10,314,150,&nbsp;&nbsp; 27,005,271,&nbsp;&nbsp; 70,704,700,&nbsp;&nbsp;&nbsp;&hellip; 
(terminating at _k_&nbsp;=&nbsp;greatest&nbsp;&minus;&nbsp;1&nbsp; 
&Longleftrightarrow;&nbsp;&nbsp;rank&nbsp;=&nbsp;1&nbsp; 
&Longleftrightarrow;&nbsp;&nbsp;round&#8209;5).

A proof or disproof would be welcomed.

Working in the reverse direction, starting at the count of the round&#8209;5s which are &asymp;&#8239;62% of all paths, the number of closed paths of each greater rank, until the longest few, is thus close to [geometrically distributed](http://en.wikipedia.org/wiki/Geometric_distribution) with decay &phi;<small><sup>&minus;2</sup></small>&nbsp;&asymp;&nbsp;0.38.


<a name="average-lengths"></a>
## Average lengths ##

If true, then the average of the lengths of paths tends to 5&nbsp;+&nbsp;2&radic;5 &asymp;&nbsp;9.472.

If it is not very false, that is, if the decay is slower than 0.25, then for a random fat tile, the average of the length of the path containing it is unbounded. 
E.g., for the last computed recursion, `tilingId`&#8239;=&#8239;17, there are 155,817,025 fat tiles in closed paths, and for a randomly chosen one of these, the expected length of its path &asymp;&nbsp;2375.2. 
(Quickie check: longest path is 436,905 fats, is 0.28% of the fats, so that one path alone contributes to the expectation 436905&nbsp;&times;&nbsp;0.0028&nbsp;&asymp;&nbsp;1225, slighty more than half of it.)
As comparison, for `tilingId`&#8239;=&#8239;14, expected length &asymp;&nbsp;677.7.

---

---

<a name="rendering-bug"></a>
## Bug, Chromium or Git markdown ##

Bug, [Chromium](https://issues.chromium.org/issues/576944523) or [Git markdown](https://github.com/orgs/community/discussions/206814): <code>&amp;frasl;</code> works outside tables, not inside. 
Observe that fractions work outside tables (5&frasl;3, 25&frasl;66, 5&frasl;6, 5&frasl;33), but not inside:

<div align="center">

|     Code      |   Result    |
|:-------------:|:-----------:|
|  `5&frasl;3`  |  5&frasl;3  |
| `25&frasl;66` | 25&frasl;66 |
|  `5&frasl;6`  |  5&frasl;6  |
|  `5&frasl;33` |  5&frasl;33 |

</div>

Hopefully, one day this comment will be removed.

<a name="end"></a>

<a name="top"></a>
# Penrose Tilings: Introduction #

## Contents ##

<a name="doc-links"></a>
*Documentation links*:&nbsp; 
&#11047;&nbsp;**Introduction**;&nbsp; 
&#11047;&nbsp;[Paths](paths.md);&nbsp; 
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
&#11048;&nbsp;[Introduction](#introduction);&nbsp; 
(&#11051;&nbsp;[greys](#image-grey),&nbsp; 
&#11051;&nbsp;[colour](#image-colour))&nbsp; 
&#11048;&nbsp;[The&nbsp;hope](#hope);&nbsp; 
&#11048;&nbsp;[This&nbsp;software](#software);&nbsp; 
&#11048;&nbsp;[Shape and colour](#shape-colour);&nbsp; 
&#11048;&nbsp;[Doc&nbsp;links&nbsp;again](#doc-links-again);&nbsp; 
&#11048;&nbsp;[End](#end).

<a name="introduction"></a>
## Introduction ##

A Penrose tiling is a beautiful thing, of which [the&nbsp;author](https://jdawiseman.com/author.html) is very fond. 
It is an aperiodic tiling, made from two rhombi with tight corners of 72&deg; and 36&deg;. 
Behold!

<a name="image-grey"></a>
<div align="center">

![tilingId=09, extract, in black-and-white and grey](../images/Penrose_Rh_09_clipped_bw.svg)

</div>

Observe the &lsquo;fat&rsquo; white rhombi, with corners of 72&deg; and 108&deg;; 
observe the &lsquo;thin&rsquo; grey rhombi, with corners of 36&deg; and 144&deg;. 

This works really well on the scale of a kitchen ([e.g.](../images/20230923_kitchen_tiles.png)). 
But there is a property that might be unwanted on the scale of hectares. 
That is, local texture is quite uniform.

For big tilings there are &frac12;(1&nbsp;+&nbsp;&radic;5) &asymp;&nbsp;1.618 times as many fats as thins, each of which has an area bigger by the same ratio, 
so the fats become (5&nbsp;+&nbsp;&radic;5)/10 &asymp;&nbsp;72.36% of the area, 
and the thins are (5&nbsp;&minus;&nbsp;&radic;5)/10 &asymp; 27.639% of the area. 
In a technical mathematical sense this is true in the limit, but is approximately true even for small areas. 
I.e., the local texture is quite uniform.

But wait! 
Each fat tile has two fat neighbours. 
So fat tiles form paths. 
Paths that don&rsquo;t reach the edge are closed, and there are such paths only of particular lengths: 
5, 5 (two types of 5-path), 15, 25, 55, 105, 215, 425, 855, 1705, 3415, 6825, &hellip;, [<i>n</i>&#8239;&minus;&#8239;2]&#8239;&times;&#8239;2&nbsp;+&nbsp;[<i>n</i>&#8239;&minus;&#8239;1].

Let&rsquo;s colour paths by length.

<a name="image-colour"></a>
<div align="center">

![tilingId=09, extract, in colour](../images/Penrose_Rh_09_clipped_colour.svg)

</div>

The &lsquo;round&rsquo; paths of length 5 are white, also marked with a small interior circle. 
The &lsquo;pointy&rsquo; paths of length 5 are pale green (&lsquo;round&rsquo; versus &lsquo;pointy&rsquo; named by the arrangement of the touching thins).
Paths of length 15 are dark green; 
25s are dark blue; 
55s are bright blue; 
105s are pink; 
the 215 is brown/maroon; 
the tiny part of the 425 is dull green; 
855 absent from this diagram; 
the fragments of the 1705 are orange;
and the dull darkish red is a long open path.

And the optical uniformity has disappeared: at all scales there is structure, interesting and playful and curious structure.

Long paths are, in technical a sense that is precisely definable, 
[ln(2)](https://en.wikipedia.org/wiki/Natural_logarithm_of_2)&#8239;/&#8239;[ln](https://en.wikipedia.org/wiki/Natural_logarithm)([&phi;](https://en.wikipedia.org/wiki/Golden_ratio))&nbsp;&asymp;&nbsp;1.44042 [dimensional](https://en.wikipedia.org/wiki/Hausdorff_dimension). 
This number is, in effect, a measure of their wiggliness. 
It is an aesthetically pleasing dimension: definitely bigger than boring 1; definitely smaller than conventional 2; puzzlingly between.


<a name="hope"></a>
## The hope ##

The hope is to persuade the mayor of a suitable city to make a giant Penrose tiling, with coloured paths, covering at least a&nbsp;hectare &asymp;&nbsp;2&frac12;&nbsp;acres. 

If the tiles&rsquo; edge length were 50cm, this project would require most of 50k tiles. 
Hence this would not be a trivial project.

But such a thing would be fabulous to behold. 
Tourists, not all of them mathematicians, would come from near and far to see, to walk around and over, and to sit nearby having &mdash; like Sir Roger himself &mdash; [soup and wine](https://www.theguardian.com/science/2020/oct/11/roger-penrose-black-holes-big-bangs-and-a-universe-that-recycles-itself).

The relevant digital work for that is done by the software in this repo.


<a name="software"></a>
## This software ##

Much of the work is done in [C](https://en.wikipedia.org/wiki/C_(programming_language)). 
The C:
* Starts with a trivial tiling; 
* Recursively generates larger tilings, by
    * replacing each fat with by five smaller tiles, and each thin tile by four smaller tiles,
    * removing duplicates,
    * filling holes, and neatening edges where it is known what a tile must be;
* Identifies tiles&rsquo; neighbours;
* Finds the paths, and various statistics of them;
* Identifies, for both closed paths and for thin rhombi, the smallest enclosing path and related information;
* Exports much data in multiple formats:
    * [JSON](https://en.wikipedia.org/wiki/JSON), for subsequent machine manipulation,
    * [TSV](https://en.wikipedia.org/wiki/Tab-separated_values) for Excel,
    * [SVG](https://en.wikipedia.org/wiki/SVG) of rhombi, for display in a browser and in this documentation, 
    * SVG of arcs within the rhombi, for display in a browser, 
    * [PostScript](https://en.wikipedia.org/wiki/PostScript), painting rhombi, for conversion to [PDF](https://en.wikipedia.org/wiki/PDF),
    * PostScript, painting arcs, for conversion to PDF,
    * PostScript as data, for use by a PostScript program.
* The TSV is for importation into a spreadsheet. There is an example spreadsheet, with VBA for chart control and for creation of range names; the plottable series being dynamic arrays.
* Two of the three PostScript formats are themselves a mix of code and data, these two being user-changeable.
* The SVG and the PostScript output are sufficiently reader&#8209;friendly to be user&#8209;changeable.

Hence there is much code, and much useful output.

Indeed, for small tilings, a room rather than hectares, the output in this repo will suffice: merely see [guidelines](postscript_distillable.md#kitchen) about changing [a PostScript file](../postscript_pdf/Kitchen_Rh_09.ps). 
I.e., for non&#8209;huge tilings, the C isn&rsquo;t needed.

<a name="shape-colour"></a>
## Shape and colour ##

The [author](https://jdawiseman.com/author.html) has a very strong sense of shape, especially of geometrical shape. 
Indeed, this might be why I am so fond of the Penrose tiling.

But my sense of colour is much much weaker. 
Indeed, I generally see colour as an discrete arbitrary label, rather than as a continuous synaesthetic joy.

Hence end users are strongly encouraged to reach into the output to change colours. 
The two [distillable PostScript outputs](postscript_distillable.md), and the [two types of SVG](svg.md), are deliberately friendly to those making changes. 
E.g., in the PostScript search for 
&ldquo;[<code>setrgbcolor</code>](https://www.adobe.com/jp/print/postscript/pdfs/PLRM.pdf#page=695)&rdquo; and 
&ldquo;[<code>setgray</code>](https://www.adobe.com/jp/print/postscript/pdfs/PLRM.pdf#page=685)&rdquo;, and change, perhaps even to a 
&ldquo;[<code>setcmykcolor</code>](https://www.adobe.com/jp/print/postscript/pdfs/PLRM.pdf#page=676)&rdquo;. 
E.g., in the SVG, search for &ldquo;[<code>fill&equals;</code>](https://developer.mozilla.org/en-US/docs/Web/SVG/Reference/Attribute/fill)&rdquo;, and play.


<a name="doc-links-again"></a>
## Links ##

See other pages in this documentation:&nbsp; 
&#11047;&nbsp;[Paths](paths.md);&nbsp; 
&#11047;&nbsp;[C&nbsp;code](c.md);&nbsp; 
&#11047;&nbsp;[JSON&nbsp;output](json.md);&nbsp; 
&#11047;&nbsp;[TSV&nbsp;output&nbsp;and&nbsp;a&nbsp;spreadsheet](tsv.md);&nbsp; 
&#11047;&nbsp;[SVG&nbsp;output](svg.md);&nbsp; 
&#11047;&nbsp;[PostScript&nbsp;output&nbsp;(distillable)](postscript_distillable.md);&nbsp; 
&#11047;&nbsp;[PostScript&nbsp;output&nbsp;(data)](postscript_data.md)&nbsp; 
&#11047;&nbsp;[Physical&nbsp;tiling](physical_tiling.md).

<a name="end"></a>

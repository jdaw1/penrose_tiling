// By and copyright Julian D. A. Wiseman of www.jdawiseman.com, December 2026
// Released under GNU General Public License, Version 3, https://www.gnu.org/licenses/gpl-3.0.txt
// stringClean.c, in PenroseC

#include "penrose.h"

/*
	This stringClean() is to shorten textual representations of floating-point values within longer strings.
	E.g., by removing from "1.0000" the trailing zeroes and then the trailing dot.
	Do not pass to it strings containing the likes of version numbers ("v1.23.34"), which it would mangle.
*/

void stringClean(char *str)
{
	long int posnDot, posnNumberEnd, posnNonZeroesEnd, offset, to, from, i;

	for( posnDot = 0  ;  str[posnDot] != 0  ;  posnDot++ )
		if( '.' == str[posnDot] )
		{
			for( posnNumberEnd = 1 + posnDot  ;  '0' <= str[posnNumberEnd]  &&  str[posnNumberEnd] <= '9'  ;  posnNumberEnd++ )
				;
			for( posnNonZeroesEnd = posnNumberEnd - 1  ;  '0' == str[posnNonZeroesEnd] || '.' == str[posnNonZeroesEnd]  ;  posnNonZeroesEnd-- )
			{
				if( posnNonZeroesEnd < 0 )
				{
					posnNonZeroesEnd = 0;
					str[posnNonZeroesEnd] = '0';
					break;
				}
				if( '.' == str[posnNonZeroesEnd] )
				{
					if( str[posnNumberEnd - 1] < '0'  ||  str[posnNumberEnd - 1] > '9' )
						str[posnNonZeroesEnd] = '0';
					else
						posnNonZeroesEnd = posnNonZeroesEnd - 1 ;
					break ;
				}  // '.'
			}  // for( posnNonZeroesEnd ... )
			offset = posnNumberEnd - posnNonZeroesEnd - 1 ;
			if( offset > 0 )
			{
				for( to = posnNonZeroesEnd + 1  ;  ;  to++ )
				{
					from = to + offset ;
					/*
						0123456789        = char position
						3.145000          = string
						posnNumberEnd     = 8
						posnNonZeroesEnd  = 4
						offset            = 8 - 4 - 1 = 3
						first to          = 5
						first from        = 5 + 3 = 8
					*/
					str[to] = str[from] ;
					if( 0 == str[from] )
						break ;
				}  // to
			}  // offset > 0
			posnDot = posnNonZeroesEnd + 1 ;
		}  // '.'

	// Remove "-0"
	offset = 1 ;
	for( i = 0  ;  ;  i++ )
	{
		if( i >= 2  &&  '-' == str[i-2]  &&  '0' == str[i-1]  &&  (str[i] < '0'  ||  str[i] > '9')  &&  '.' != str[i] )
		{
			for( to = i - 2  ;  ;  to++ )
			{
				from = to + offset ;
				str[to] = str[from] ;
				if( 0 == str[from] )
					break ;
			}  // for( to ... )
		}  // if( i ... )
		if( 0 == str[i] )
			break ;
	}  //  for( i ... )
}  // stringClean

/*
 *  utility.c
 *  twoyukawa
 *
 *  Created by Marcus Hennig on 5/13/10.
 *  Copyright 2010 __MyCompanyName__. All rights reserved.
 *
 */

#include "include/2Y_utility.h"
double chop( double x )
{
	if ( fabs(x) < 1E-6 )
		return 0;
	else 
		return x;
}

/* 2026-12-23: J_n(x) = int_0^1 r^n sin(xr)/(xr) dr for n = 2, 3, 5, the hard-sphere part of the MSA c(q) of the
   one- and two-Yukawa structure factors. The closed forms lose all digits for small x (J5 by 7e-15/x^6); below
   x = 0.5 the series sum_k (-1)^k x^2k/((2k+1)! (n+2k+1)) is summed (13 terms: < 1e-16 relative). */
void TY_sinc_moments( double x, double *j2, double *j3, double *j5 )
{
	double s, c, x2, term, s2, s3, s5;
	int k;
	if ( fabs( x ) < 0.5 )
	{
		x2 = x * x;
		term = 1;
		s2 = s3 = s5 = 0;
		for ( k = 0; k < 13; k++ )
		{
			s2 += term / ( 2 * k + 3 );
			s3 += term / ( 2 * k + 4 );
			s5 += term / ( 2 * k + 6 );
			term *= -x2 / ( ( 2 * k + 2 ) * ( 2 * k + 3 ) );
		}
		*j2 = s2; *j3 = s3; *j5 = s5;
		return;
	}
	s = sin( x );
	c = cos( x );
	*j2 = ( s - x * c ) / pow( x, 3 );
	*j3 = ( 2 * x * s - ( x * x - 2 ) * c - 2 ) / pow( x, 4 );
	*j5 = ( ( x * x - 6 ) * 4 * x * s - ( pow( x, 4 ) - 12 * x * x + 24 ) * c + 24 ) / pow( x, 6 );
}
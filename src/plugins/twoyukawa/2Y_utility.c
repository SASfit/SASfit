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

/* 2026-12-23: Percus-Yevick hard-sphere S(x), x = q sigma, with the J_n of the MSA S(q): the reference for the
   truncation noise of the g(r) criterion that selects the physical root in Y_SolveEquations and TY_SolveEquations */
double TY_SqHardSpherePY( double x, double phi )
{
	double alpha = pow( 1 + 2 * phi, 2 ) / pow( 1 - phi, 4 );
	double beta = -6 * phi * pow( 1 + phi / 2, 2 ) / pow( 1 - phi, 4 );
	double j2, j3, j5;
	TY_sinc_moments( x, &j2, &j3, &j5 );
	return 1 / ( 1 + 24 * phi * ( alpha * j2 + beta * j3 + alpha * phi / 2 * j5 ) );
}

/* 2026-12-23: index of the physical root among n candidates with the g(r) criteria crit[] (|g| summed over the core,
   zero for the exact g(r)) and the sizes size[] (|d| or |d1| + |d2|). The smallest criterion is taken, except that
   among the candidates whose criterion is below TY_TIE times that of the hard-sphere S(q) (the noise of the
   transform, about the same for all candidates near the hard-sphere solution) the one with the smallest size is
   taken: the branch that ends in the hard-sphere solution (d = 0) for K -> 0. For small K the smallest criterion
   alone picked a spurious root with a large d about as often as not (e.g. phi = 0.3, lambda = 0.1, K = 1e-4:
   S(q) 4.5e-3 off the numerical OZ/MSA solution instead of < 1e-6). */
int TY_SelectRoot( int n, const double *crit, double noise, const double *size )
{
	int j, best = 0, tied = -1;
	for ( j = 1; j < n; j++ )
		if ( crit[j] < crit[best] ) best = j;
	for ( j = 0; j < n; j++ )
		if ( crit[j] <= TY_TIE * noise && ( tied < 0 || size[j] < size[tied] ) ) tied = j;
	return ( tied < 0 ) ? best : tied;
}
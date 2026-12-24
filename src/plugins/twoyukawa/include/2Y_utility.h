/*
 *  utility.h
 *  twoyukawa
 *
 *  Created by Marcus Hennig on 5/13/10.
 *  Copyright 2010 __MyCompanyName__. All rights reserved.
 *
 */
#include <math.h>

double chop( double x );
void TY_sinc_moments( double x, double *j2, double *j3, double *j5 );

/* 2026-12-23: root selection of the one- and two-Yukawa solvers (see 2Y_utility.c) */
#define TY_TIE 1.5
double TY_SqHardSpherePY( double x, double phi );
int TY_SelectRoot( int n, const double *crit, double noise, const double *size );
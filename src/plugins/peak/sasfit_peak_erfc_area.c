/*
 * src/sasfit_peaks/sasfit_peak_ErfcPeakArea.c
 *
 * Copyright (c) 2008-2009, Paul Scherrer Institute (PSI)
 *
 * This file is part of SASfit.
 *
 * SASfit is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * SASfit is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with SASfit.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

#define AREA   param->p[0]
#define CENTER param->p[1]
#define DUMMY1  paran->p[2]
#define WIDTH  param->p[3]
#define DUMMY2  paran->p[4]
#define BACKGR param->p[5]

static scalar int_erfc_x2_kern(scalar x, sasfit_param *param) 
{	
	scalar z;

	z = (x- CENTER)/WIDTH;
	return gsl_sf_erfc(z*z);
}

scalar sasfit_peak_erfc_area(scalar x, sasfit_param * param)
{
	scalar z, a0, int_erfc_z2;

	SASFIT_ASSERT_PTR( param );

	SASFIT_CHECK_COND1((WIDTH == 0), param, "width(%lg) == 0",WIDTH);
	
	int_erfc_z2 = 2.0*sasfit_integrate(CENTER, GSL_POSINF, int_erfc_x2_kern, param);

	z = (x-CENTER)/WIDTH;
	
	a0 = AREA/int_erfc_z2;

	return BACKGR+a0*gsl_sf_erfc(z*z);
}

scalar sasfit_peak_erfc_area_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_peak_erfc_area_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


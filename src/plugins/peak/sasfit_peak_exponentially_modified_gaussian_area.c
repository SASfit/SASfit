/*
 * src/sasfit_peaks/sasfit_peak_ExponentiallyModifiedGaussianArea.c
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
#include <gsl/gsl_sf_erf.h>
#include <sasfit_error_ff.h>

#define AREA   param->p[0]
#define CENTER param->p[1]
#define DUMMY param->p[1]
#define WIDTH  fabs(param->p[3])
#define DISTORTION  param->p[4]
#define BACKGR param->p[5]


/* 2026-11-27: exp(w^2/(2 tau^2) + (c-x)/tau) * (erf(z) + sign(tau)), z = (x-c)/(sqrt2 w) - w/(sqrt2 tau), evaluated as
   +-exp(arg + log erfc(-+z)): the form exp(...)*(erf(z)+-1) cancels on the flank away from the tail (errors up to 0.4%) */
static scalar emg_core(scalar x, scalar c, scalar w, scalar tau)
{
	scalar arg = gsl_pow_2(w/tau)/2. + (c-x)/tau;
	scalar z = (x-c)/(M_SQRT2*w) - w/(M_SQRT2*tau);
	if (tau > 0) return exp(arg + gsl_sf_log_erfc(-z));
	return -exp(arg + gsl_sf_log_erfc(z));
}

scalar sasfit_peak_exponentially_modified_gaussian_area(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR( param );

	SASFIT_CHECK_COND1((WIDTH <= 0), param, "width(%lg) <= 0 ",WIDTH);
	SASFIT_CHECK_COND1((DISTORTION == 0), param, "distortion(%lg) == 0 ",DISTORTION);

	return BACKGR+AREA/(2*DISTORTION) * emg_core(x, CENTER, WIDTH, DISTORTION);
}

scalar sasfit_peak_exponentially_modified_gaussian_area_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_peak_exponentially_modified_gaussian_area_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

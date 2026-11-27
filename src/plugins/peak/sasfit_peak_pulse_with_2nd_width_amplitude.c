/*
 * src/sasfit_peaks/sasfit_peak_PulsePeakwith2ndWidthTermAmplitude.c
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


scalar sasfit_peak_pulse_with_2nd_width_amplitude(scalar x, sasfit_param * param)
{
	scalar z1, z2,u;
	scalar bckgr, a0, ampl, center, width1, width2;

	SASFIT_ASSERT_PTR( param );

	sasfit_get_param(param, 4, &ampl, &center, &width1, &width2);
	bckgr = param->p[5]; // 2026-11-24: background is p[5] (was p[4] = dummy)

	SASFIT_CHECK_COND1((width1 <= 0), param, "width1(%lg) <= 0",width1);
	SASFIT_CHECK_COND1((width2 <= 0), param, "width2(%lg) <= 0",width2);

	z1 = (x-center)/width1;
	z2 = (x-center)/width2;

	if ((x-center)<0) return bckgr;

	u = width1/(width1+width2);
	a0 = ampl*pow(u,-width1/width2)/(1-u);
//		(width1+width2) /
//		(width2*exp(-(width1*(log(width1+width2)-log(width1)))/width2)) ;
//		/ (width2*pow(width1+width2,width1/width2)*pow(width1,-width1/width2));
	return bckgr+a0*exp(-z2)*(1-exp(-z1));
}

scalar sasfit_peak_pulse_with_2nd_width_amplitude_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_peak_pulse_with_2nd_width_amplitude_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}
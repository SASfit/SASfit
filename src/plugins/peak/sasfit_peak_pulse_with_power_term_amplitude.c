/*
 * src/sasfit_peaks/sasfit_peak_PulsePeakwithPowerTermAmplitude.c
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


scalar sasfit_peak_pulse_with_power_term_amplitude(scalar x, sasfit_param * param)
{
	scalar z;
	scalar bckgr, a0, ampl, center, width, shape;

	SASFIT_ASSERT_PTR( param );

	sasfit_get_param(param, 4, &ampl, &center, &width, &shape);
	bckgr = param->p[5]; // 2026-11-24: background is p[5] (was p[4] = dummy)

	SASFIT_CHECK_COND1((width <= 0), param, "width(%lg) <= 0",width);
	SASFIT_CHECK_COND1((shape <= 0), param, "shape(%lg) <= 0",shape);

	z = (x-center)/width;
	if (z<0) return bckgr;

	a0 = ampl/(pow(shape,shape)*pow(shape+1,-(shape+1)));
	return bckgr+a0*exp(-z)*pow(1-exp(-z),shape);
}

scalar sasfit_peak_pulse_with_power_term_amplitude_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_peak_pulse_with_power_term_amplitude_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}
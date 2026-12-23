/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// 2026-12-23: this function was an empty template returning 0 (with the parameter checks of another function). It is
// now the density of the matching _area_ function (A = 1, y0 = 0) scaled to the height A at its maximum, plus y0, as
// in the Python port (pysasfit.studio.ports.distributions).

scalar sasfit_ff_generalized_inverse_gaussian__ampl_(scalar x, sasfit_param * param)
{
	sasfit_param sub;
	scalar mode, peak, f;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	SASFIT_CHECK_COND1((param->p[1] == 0.0), param, "theta(%lg) == 0", param->p[1]);
	SASFIT_CHECK_COND1((param->p[2] == 0.0), param, "eta(%lg) == 0", param->p[2]);
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[0] = 1.0;		// A
	sub.p[5] = 0.0;	// y0
	// mode eta ((p-1) + sqrt((p-1)^2 + theta^2))/theta
	mode = fabs(param->p[2])*((param->p[3]-1.0) + gsl_hypot(param->p[3]-1.0, param->p[1]))/fabs(param->p[1]);
	peak = sasfit_ff_generalized_inverse_gaussian__area_(mode, &sub);
	f = sasfit_ff_generalized_inverse_gaussian__area_(x, &sub);
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	SASFIT_CHECK_COND1(!(peak > 0) || !gsl_finite(peak), param, "maximum of the density not finite (%lg)", peak);
	return param->p[0]*f/peak + param->p[5];
}

scalar sasfit_ff_generalized_inverse_gaussian__ampl__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_generalized_inverse_gaussian__ampl__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

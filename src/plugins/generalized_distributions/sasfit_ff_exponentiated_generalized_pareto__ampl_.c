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

scalar sasfit_ff_exponentiated_generalized_pareto__ampl_(scalar x, sasfit_param * param)
{
	sasfit_param sub;
	scalar mode, peak, f;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	SASFIT_CHECK_COND1((param->p[1] == 0.0), param, "sigma(%lg) == 0", param->p[1]);
	SASFIT_CHECK_COND1((param->p[2] < -1.0), param, "xi(%lg) < -1: the density is not bounded", param->p[2]);
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[0] = 1.0;		// A
	sub.p[5] = 0.0;	// y0
	// maximum at ln|sigma| (xi > -1); for xi = -1 at the upper end ln(-|sigma|/xi), where the density is finite
	mode = (param->p[2] > -1.0) ? log(fabs(param->p[1])) : log(-fabs(param->p[1])/param->p[2]);
	peak = sasfit_ff_exponentiated_generalized_pareto__area_(mode, &sub);
	f = sasfit_ff_exponentiated_generalized_pareto__area_(x, &sub);
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	SASFIT_CHECK_COND1(!(peak > 0) || !gsl_finite(peak), param, "maximum of the density not finite (%lg)", peak);
	return param->p[0]*f/peak + param->p[5];
}

scalar sasfit_ff_exponentiated_generalized_pareto__ampl__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_exponentiated_generalized_pareto__ampl__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

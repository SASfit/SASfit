/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include <string.h>
#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define R0	param->p[0]
#define XI	param->p[1]
#define D	param->p[2]
#define ALPHA	param->p[3]
#define Q		param->p[MAXPAR-1]

scalar sq_MassFractExp_mpow_x_a_core(scalar x, sasfit_param * param)
{
	scalar h;

	SASFIT_ASSERT_PTR(param);

	h = exp(-pow(x/XI,ALPHA));

	return D/pow(R0,D)*pow(x,D-1.)* h * gsl_sf_bessel_j0(Q*x);
	return D/pow(R0,D)*pow(x,D-3.)* h * x*x*sin(Q*x)/(Q*x);
}

// 2026-12-13: the integration variable q is kept in a local copy of the parameters (it was written into
// param->p[MAXPAR-1] of the caller, a race when threads share the parameter block); errors of the integration are
// passed on.
static scalar mass_fractal_exp_x_a(scalar q, sasfit_param * param)
{
	scalar res, C;
	sasfit_param sub;

	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	if (q*XI > 100.) {
		sub.p[MAXPAR-1] = 100./XI;
		res = sasfit_integrate(0.0, GSL_POSINF, sq_MassFractExp_mpow_x_a_core, &sub);
		C = res*pow(sub.p[MAXPAR-1]*XI,D);
		res = C*pow(q*XI,-D);
	} else {
		sub.p[MAXPAR-1] = q;
		res = sasfit_integrate(0.0, GSL_POSINF, sq_MassFractExp_mpow_x_a_core, &sub);
	}
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	return 1.0+res;
}

scalar sasfit_sq_MassFractExp_mpow_x_a(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param);
	return mass_fractal_exp_x_a(q, param);
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R0 <= 0.0), param, "r0(%lg) <= 0",R0);
	SASFIT_CHECK_COND1((XI <= 0.0), param, "xi(%lg) <= 0",XI);
	SASFIT_CHECK_COND1((D <= 1.0), param, "D(%lg) <= 1",D);
	SASFIT_CHECK_COND1((D > 3.0), param, "D(%lg) > 3",D);
	SASFIT_CHECK_COND1((ALPHA <= 0.0), param, "alpha(%lg) <= 0",ALPHA); // 2026-12-13: alpha = 0 diverges (was < 0)

	return mass_fractal_exp_x_a(q, param);
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


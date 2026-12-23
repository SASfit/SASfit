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
#define Q	param->p[MAXPAR-1]

scalar sq_MassFractOverlapSph_core(scalar x, sasfit_param * param)
{
    scalar h;

	SASFIT_ASSERT_PTR(param);

    h	= (1.+x/(4.*XI))*pow(1.-x/(2.*XI),2.);
    return D/pow(R0,D)*pow(x,D-1.)* h *gsl_sf_bessel_j0(Q*x);
    return D/pow(R0,D)*pow(x,D-3.)* h *x*x*sin(Q*x)/(Q*x);
}


static scalar mf_ov_f(scalar x, const scalar *c)
{
	return c[0]*(1.0+x/(4.0*c[1]))*gsl_pow_2(1.0-x/(2.0*c[1]));	// c = {D/r0^D, xi}
}

scalar sasfit_sq_mass_fractal__overapsph_cut_off_(scalar q, sasfit_param * param)
{
	scalar c[2];

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R0 <= 0.0), param, "r0(%lg) <= 0",R0);
	SASFIT_CHECK_COND1((XI <= 0.0), param, "xi(%lg) <= 0",XI);
	SASFIT_CHECK_COND1((D <= 1.0), param, "D(%lg) <= 1",D);
	SASFIT_CHECK_COND1((D > 3.0), param, "D(%lg) > 3",D);

	// 2026-12-13: q not written into the caller's parameters, errors passed on.
	// 2026-12-23: the integral by panels (sasfit_fractal_oscillatory) at all q; C extrapolated the power law
	// (q xi)^-D from q xi = 50 before.
	c[0] = D/pow(R0,D); c[1] = XI;
	return 1.0 + sasfit_fractal_oscillatory(q, mf_ov_f, c, 2.0*XI, D-1.0, GSL_POSINF, 0);
}

scalar sasfit_sq_mass_fractal__overapsph_cut_off__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_mass_fractal__overapsph_cut_off__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


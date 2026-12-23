/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define RG	param->p[0]
#define D	param->p[1]
#define I0	param->p[2]
#define	Q	param->p[MAXPAR-1]
#define	XI	param->p[MAXPAR-2]

scalar MassFractOverlappingSpheres_core(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param);

	return 4.0/3.0*M_PI * XI*XI*XI * (1.0+x/(4.0*XI)) * pow(1.0-x/(2.0*XI), 2.0) * pow(x, D-3.0) * x*x * sin(Q*x)/(Q*x);
}

static scalar agg_ov_f(scalar x, const scalar *c)
{
	// c = {xi}: volume of the intersection of two spheres of radius xi at distance x
	return 4.0/3.0*M_PI*c[0]*c[0]*c[0]*(1.0+x/(4.0*c[0]))*gsl_pow_2(1.0-x/(2.0*c[0]));
}

// 2026-12-23: the integral by panels (sasfit_fractal_oscillatory) at all q. C extrapolated the power law (q xi)^-D
// from q xi = 50 before and wrote q and xi into p[MAXPAR-1], p[MAXPAR-2] of the caller.
scalar sasfit_ff_aggregate__overlapsph_cut_off_(scalar q, sasfit_param * param)
{
	scalar res, norm, xi, c[1];
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RG < 0.0), param, "Rg(%lg) < 0",RG); // modify condition to your needs
	SASFIT_CHECK_COND1((D <= 0.0), param, "D(%lg) <= 0",D); // modify condition to your needs

	xi = sqrt((D+2)*(D+5)/(2*D*(D+1))*RG*RG);
	if (xi == 0) return I0;	// limit Rg -> 0
	c[0] = xi;
	res = sasfit_fractal_oscillatory(q, agg_ov_f, c, 2.0*xi, D-1.0, GSL_POSINF, 0);
	norm = pow(2.0, 2.0+D) * M_PI*pow(xi, 3.0+D)/(D*(3.0 + 4.0*D + D*D));
	return I0 * res/norm;
}

scalar sasfit_ff_aggregate__overlapsph_cut_off__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_aggregate__overlapsph_cut_off__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


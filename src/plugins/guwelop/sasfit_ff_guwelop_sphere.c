/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>


// define shortcuts for local parameters/variables


scalar guwelop_sphere(scalar x, sasfit_param *param) {
	scalar fsp,eta;
	eta = guwelop_eta(x, param)/N;	// 2026-12-23: 1 - F (was 1 - N F)
	fsp = N*eta*4*M_PI*x*x*gsl_sf_bessel_j0(Q*x);
	return fsp;
}

scalar sasfit_ff_guwelop_sphere(scalar q, sasfit_param * param) {

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((LAMBDA < 0.0), param, "lambda(%lg) < 0",LAMBDA); // modify condition to your needs
	SASFIT_CHECK_COND1((ALPHA < 0.0), param, "alpha(%lg) < 0",ALPHA); // modify condition to your needs
	SASFIT_CHECK_COND1((BETA < 0.0), param, "beta(%lg) < 0",BETA); // modify condition to your needs
	SASFIT_CHECK_COND1((GAMMA < 0.0), param, "gamma(%lg) < 0",GAMMA); // modify condition to your needs

	// insert your code here

	return gsl_pow_2(sasfit_ff_guwelop_sphere_f(q,param));
}

scalar sasfit_ff_guwelop_sphere_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// 2026-12-23: quantile panels (guwelop_fourier) instead of sasfit_integrate up to Q(1 - nriq); profile N (1 - F)
	// (was N (1 - N F) since 2026-11-24); p[1] and q are no longer written into the caller's parameters
	return guwelop_fourier(q, param, 3);
}

scalar sasfit_ff_guwelop_sphere_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0;
}


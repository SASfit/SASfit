/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define RC	param->p[0]

// implemented 2026-12-11 as plugin version of BiLayeredVesicle of libsasfit
// p = [R_c, t_h, t_t, eta_sol, eta_h, eta_t]: vesicle with core radius R_c (solvent), bilayer made of a head layer
// t_h, the inner (tail) part t_t and a second head layer t_h:
// F = K(R_c+2t_h+t_t, eta_h-eta_sol) + K(R_c+t_h+t_t, eta_t-eta_h) + K(R_c+t_h, eta_h-eta_t) + K(R_c, eta_sol-eta_h),
// K(R, eta) = 4/3 pi R^3 eta 3(sin(qR)-qR cos(qR))/(qR)^3, I = F^2

#define T_H	param->p[1]
#define T_T	param->p[2]
#define ETA_SOL	param->p[3]
#define ETA_H	param->p[4]
#define ETA_T	param->p[5]

static scalar blv_k(scalar q, scalar r, scalar eta)
{
	scalar x = q*r, phi;
	if (fabs(x) < 0.1) {
		scalar x2 = x*x;
		phi = (1. - (211.*x2)/2860. + (2647.*x2*x2)/2162160.) / (1. + (15.*x2)/572. + (17.*x2*x2)/61776.);
	} else {
		phi = 3.0*(sin(x)-x*cos(x))/(x*x*x);
	}
	return 4.0/3.0*M_PI*r*r*r*eta*phi;
}

scalar sasfit_ff_bilayered_vesicle(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RC < 0.0), param, "Rc(%lg) < 0",RC);
	SASFIT_CHECK_COND1((T_H < 0.0), param, "t_h(%lg) < 0",T_H);
	SASFIT_CHECK_COND1((T_T < 0.0), param, "t_t(%lg) < 0",T_T);

	return gsl_pow_2(sasfit_ff_bilayered_vesicle_f(q, param));
}

scalar sasfit_ff_bilayered_vesicle_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return blv_k(q, RC+2.0*T_H+T_T, ETA_H-ETA_SOL) + blv_k(q, RC+T_H+T_T, ETA_T-ETA_H)
	     + blv_k(q, RC+T_H, ETA_H-ETA_T) + blv_k(q, RC, ETA_SOL-ETA_H);
}

scalar sasfit_ff_bilayered_vesicle_v(scalar q, sasfit_param * param, int dist)
{
	scalar r;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	     if (dist == 0) r = q  + 2.0*T_H + T_T;
	else if (dist == 1) r = RC + 2.0*q   + T_T;
	else if (dist == 2) r = RC + 2.0*T_H + q;
	else                r = RC + 2.0*T_H + T_T;
	return 4.0/3.0*M_PI*r*r*r;
}

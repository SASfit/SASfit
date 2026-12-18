/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define RG_LL	param->p[0]
#define RG_PERP	param->p[1]
#define NU	param->p[2]
#define I0	param->p[3]
#define THETA_0	param->p[4]*M_PI/180.
#define PSIDEG	param->p[5]

scalar sasfit_ff_deformed_generalized_gaussian_chain(scalar q, sasfit_param * param)
{
	scalar Dpsi, psi, q_ll, q_perp, beta, u, a, b, term, sum;
	int k;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RG_LL < 0.0), param, "Rg_ll(%lg) < 0",RG_LL); // modify condition to your needs
	SASFIT_CHECK_COND1((RG_PERP < 0.0), param, "Rg_perp(%lg) < 0",RG_PERP); // modify condition to your needs
	SASFIT_CHECK_COND1((NU <= 0.0), param, "nu(%lg) <= 0",NU); // modify condition to your needs
	SASFIT_CHECK_COND1((I0 < 0.0), param, "I0(%lg) < 0",I0); // modify condition to your needs

	// insert your code here
    // psi is a local variable (before 2026-12-18 it was stored in p[MAXPAR-1] of the caller)
    psi = sasfit_param_override_get_psi(PSIDEG*M_PI/180.);
	Dpsi = psi-THETA_0;
	q_ll = q*cos(Dpsi);
	q_perp = q*sin(Dpsi);

	beta = (gsl_pow_2(RG_LL*q_ll)+ gsl_pow_2(RG_PERP*q_perp));

    u = (2.0*NU+1.0)*(2.0*NU+2.0)*beta/6.0;
	// u < 1: convergent series of the lower incomplete gamma functions, exact and without cancellation
	// P = (1/nu) sum_k (-u)^k/k! [1/(1/(2nu)+k) - 1/(1/nu+k)]  (replaces the Guinier approximation exp(-beta/3)
	// for sqrt(beta) < 0.1, which deviated by up to ~4e-6, and the cancellation of the formula below for small u)
	if (u < 1.0) {
		a = 0.5/NU;
		b = 1.0/NU;
		term = 1.0;
		sum = 0.0;
		for (k = 0; k < 60; k++) {
			sum += term*(1.0/(a+k) - 1.0/(b+k));
			term *= -u/(k+1);
			if (fabs(term) < 1e-17*fabs(sum)) break;
		}
		return I0*sum/NU;
	}
    return I0*
	       (pow(u,1/(2.*NU)) * gsl_sf_gamma(1.0/(2.*NU))
		                     - gsl_sf_gamma(1.0/NU)
		  - pow(u,1/(2.*NU)) * gsl_sf_gamma_inc(1.0/(2.*NU),u) +
                               gsl_sf_gamma_inc(1.0/NU,u)
			)/(NU*pow(u,1/NU));
}

scalar sasfit_ff_deformed_generalized_gaussian_chain_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_deformed_generalized_gaussian_chain_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define D	param->p[0]
#define SIGMA	param->p[1]
#define NN	param->p[2]
#define THETA_DEG param->p[3]
#define PHI_DEG param->p[4]
#define PSI_DEG param->p[5]
#define Q param->p[MAXPAR-1]

scalar sasfit_sq_paracrystal_1d_aligned(scalar q, sasfit_param * param)
{
	scalar a, b, B, B2,B4, Bn, tmp, ferf,SQN, SQN1, rw1, iw1, rw2, iw2, a2b, w, psi, cosgamma,gamma;
	int k,tn;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((D < 0.0), param, "D(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((NN < 1.0), param, "N(%lg) < 1",NN); // modify condition to your needs
	SASFIT_CHECK_COND1((SIGMA < 0.0), param, "sigma(%lg) < 0",SIGMA); // modify condition to your needs

	// insert your code here

	psi   = sasfit_param_override_get_psi(PSI_DEG * M_PI/180.);
	cosgamma = ( cos(psi)*cos(THETA_DEG*M_PI/180.)
                +sin(psi)*sin(THETA_DEG*M_PI/180.)*cos(PHI_DEG*M_PI/180.));
    // 2026-11-27: direct sum (sasfit_sq_paracrystal_orig_1d_aligned_f): the small-q series was used up to q cos(gamma) D N^(1/2) = 0.1
    // (errors O((q D N cos(gamma))^6)), gamma = acos(gamma) was uninitialised and S_(N+1) missed sum_(k<N) c_k
    param->p[MAXPAR-2] = cosgamma;
    Q = q;
    return sasfit_sq_paracrystal_orig_1d_aligned_f(q, param);
}

scalar sasfit_sq_paracrystal_1d_aligned_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_paracrystal_1d_aligned_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


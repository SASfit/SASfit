/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define R	param->p[0]
#define K1	param->p[1]
#define LAMBDA1	param->p[2]
#define K2	param->p[3]
#define LAMBDA2	param->p[4]
#define PHI	param->p[5]
#define MOLARITY	param->p[6]

// 2026-12-13: U(r)/kT = -K1 exp(-Z1 (x-1))/x - K2 exp(-Z2 (x-1))/x with x = r/(2R), the potential for which the
// MSA S(q) of sq_two_yukawa is solved (Liu, Chen & Chen 2005; Hennig's 2Y_TwoYukawa.c); the 1/x factor was missing.
// Parameters are no longer written back (Z1, Z2 went to param->p[MAXPAR-1/-2], clipped K1/K2 to p[1]/p[3]).
scalar sasfit_sq_two_yukawa_potential(scalar r, sasfit_param * param)
{
    scalar x, Z1, Z2, k1, k2;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((R <= 0.0), param, "R(%lg) <= 0",R);
	SASFIT_CHECK_COND1((LAMBDA1 <= 0.0), param, "lambda1(%lg) <= 0",LAMBDA1);
	SASFIT_CHECK_COND1((LAMBDA2 <= 0.0), param, "lambda2(%lg) <= 0",LAMBDA2);

	Z1 = 1./LAMBDA1;
	Z2 = 1./LAMBDA2;
	k1 = K1;
	k2 = K2;
    if (fabs(Z1) < 0.001) Z1 = 0.001;
	if (fabs(Z2) < 0.001) Z2 = 0.001;
	if (fabs(k1) < 1e-4) k1 = (k1 < 0) ? -1e-4 : 1e-4;	// 2026-12-23: 1e-4 as in sq_two_yukawa (was 1e-3)
	if (fabs(k2) < 1e-4) k2 = (k2 < 0) ? -1e-4 : 1e-4;
	x = fabs(r)/(2*R);
	if (x < 1) return 1e42;
	return (-k1*exp(-Z1*(x-1))-k2*exp(-Z2*(x-1)))/x;
}

scalar sasfit_sq_two_yukawa_potential_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_two_yukawa_potential_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


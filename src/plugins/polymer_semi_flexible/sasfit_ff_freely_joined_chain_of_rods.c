/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables
#define LB	param->p[0]
#define L	param->p[1]

#define I0	param->p[3]

scalar sasfit_ff_freely_joined_chain_of_rods(scalar q, sasfit_param * param)
{
	sasfit_param sub;
	scalar S;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((LB <= 0.0), param, "lb(%lg) < 0",LB); // modify condition to your needs
	SASFIT_CHECK_COND1((L <= 0.0), param, "L(%lg) < 0",L); // modify condition to your needs

	// insert your code here
	if (q==0) return I0;
	// 2026-12-13: evaluated on a local copy of the parameters: the thin_objects functions keep scratch values
	// (Q, N, CLB, ...) in p[MAXPAR-13..MAXPAR-1], which were written into the caller's parameters (not reentrant);
	// errors are passed on
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	S = sasfit_sq_freely_joined_chain_of_rods(q,&sub);
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	return I0*S/gsl_pow_2(L);
}

scalar sasfit_ff_freely_joined_chain_of_rods_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_freely_joined_chain_of_rods_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


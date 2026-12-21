/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables
scalar sasfit_ff_shearflow_lin_g1_phi(scalar phi, sasfit_param * param) {
    PHI=phi;
    calc_QFVG(param);
    return sasfit_ff_shearflow_lin_core(param);
}

scalar sasfit_ff_shearflow_lin_g1(scalar q, sasfit_param * param)
{
	scalar sum;
	sasfit_param sub, *caller_param;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((I0 < 0.0), param, "I0(%lg) < 0",I0); // modify condition to your needs
	SASFIT_CHECK_COND1((FP > 1.0), param, "|fp|(%lg) > 1",FP);

	// insert your code here
	// the scratch values (Q, PSI, ...) live in a local copy of the parameters (before 2026-12-19 they were written
	// into p[MAXPAR-k] of the caller: not reentrant)
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	caller_param = param;
	param = &sub;
	QMOD = q;
	VARPHI = sasfit_param_override_get_psi(VARPHI_DEG*M_PI/180.);
    THETA = 0;
    PSI = 0;
	if (DELTA_PHI_DEG == 0) return I0*sasfit_ff_shearflow_lin_g1_phi(PHI0_DEG*M_PI/180., param);  // was 0/0
	sum = sasfit_integrate((PHI0_DEG-DELTA_PHI_DEG/2.)*M_PI/180.,
                            (PHI0_DEG+DELTA_PHI_DEG/2.)*M_PI/180.,
                            &sasfit_ff_shearflow_lin_g1_phi,
                            param)/ (DELTA_PHI_DEG*M_PI/180.);
	if (sub.errStatus) {
		sasfit_param_set_err(caller_param, "%s", sub.errStr);
		return 0.0;
	}
	return I0*sum;
}

scalar sasfit_ff_shearflow_lin_g1_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_shearflow_lin_g1_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


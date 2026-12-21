/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables
scalar p_psi(scalar psi, sasfit_param *param) {
    scalar legendre_P2, legendre_P4;
//    legendre_P2 = gsl_sf_legendre_P2(cos(psi));
//    legendre_P4 = gsl_sf_legendre_Plm(0,4,cos(psi));
    legendre_P2 = 0.5*(3*gsl_pow_2(cos(psi))-1);
    legendre_P4 = (35*gsl_pow_4(cos(psi))-
                   30*gsl_pow_2(cos(psi))+3)/8.;
    return 1 + (2*2+1)*0.5 * P2 * legendre_P2
             + (2*4+1)*0.5 * P4 * legendre_P4;
}

scalar sasfit_ff_shearflow_lin_g2_psi(scalar psi, sasfit_param * param) {
    PSI=psi;
    calc_QFVG(param);
    return sasfit_ff_shearflow_lin_core(param)*p_psi(psi-PSI_0_DEG*M_PI/180.,param);
}

scalar sasfit_ff_shearflow_lin_g2(scalar q, sasfit_param * param)
{
	scalar sum, norm;
	sasfit_param sub, *caller_param;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((I0 < 0.0), param, "I0(%lg) < 0",I0); // modify condition to your needs
	SASFIT_CHECK_COND1((FP > 1.0), param, "|fp|(%lg) > 1",FP);
	// mean of the weight p_psi over psi in [0, pi] (the factors (2l+1)/2 normalise it for sin(psi) dpsi, but the
	// average is taken with dpsi/pi): <P2(cos psi)> = 1/4, <P4(cos psi)> = 9/64. Since 2026-12-19 the intensity is
	// divided by it, so that I(0) = I0 (before: I0 (1 + 5 P2/8 + 81 P4/128))
	norm = 1.0 + 5.0/8.0*P2 + 81.0/128.0*P4;
	SASFIT_CHECK_COND1((norm <= 0.0), param, "1 + 5 P2/8 + 81 P4/128 (%lg) <= 0",norm);

	// insert your code here
	// the scratch values (Q, PSI, ...) live in a local copy of the parameters (before 2026-12-19 they were written
	// into p[MAXPAR-k] of the caller: not reentrant)
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	caller_param = param;
	param = &sub;
	QMOD = q;
	VARPHI = sasfit_param_override_get_psi(VARPHI_DEG*M_PI/180.);
    PHI = 0;
    THETA = THETA0_DEG*M_PI/180.;
	sum = sasfit_integrate(0,M_PI,&sasfit_ff_shearflow_lin_g2_psi,param)/M_PI;
	if (sub.errStatus) {
		sasfit_param_set_err(caller_param, "%s", sub.errStr);
		return 0.0;
	}
	return I0*sum/norm;
}

scalar sasfit_ff_shearflow_lin_g2_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0;
}

scalar sasfit_ff_shearflow_lin_g2_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


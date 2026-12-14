/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
double Z_MV(double volf, void * pam){
    sasfit_param *param;
    param = (sasfit_param *) pam;
    scalar ETA2,ETA3;
    ETA2=gsl_pow_2(volf);
    ETA3=gsl_pow_3(volf);
    return     (1+1.0560*volf+1.6539*ETA2+0.3262*ETA3)
            / ((1+0.0560*volf+0.5979*ETA2+0.3076*ETA3)*gsl_pow_3(1-volf));
}
scalar sasfit_sq_hard_sphere__mv_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "R(%lg) < 0",R); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA < 0.0), param, "eta(%lg) < 0",ETA); // modify condition to your needs

	// 2026-12-13: reentrant (RFA coefficients on the stack, see hs_rfa_sq in sasfit_sq_hard_sphere_utils.c)
	return hs_rfa_sq(q, R, ETA, &Z_MV, param);
}

scalar sasfit_sq_hard_sphere__mv__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_hard_sphere__mv__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


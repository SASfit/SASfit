/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11: Boolean intersection model. The solid phase is the intersection of the sphere phases of
// two independent identical Boolean models of overlapping spheres (log-normal radii, median mu, width sigma), the
// pores (volume fraction phi_0) are the rest. Each Boolean model leaves the fraction phi_1 = 1 - sqrt(1-phi_0)
// uncovered; its sphere phase has the two-point probability S_c(r) = 1 - 2 phi_1 + phi_1^2 exp(K(r)),
// K(r) = -ln(phi_1) <V k(r/R)>/<V> (ThetaK), so that
//   gamma(r) = (S_c(r)^2 - (1-phi_0)^2)/(phi_0 (1-phi_0)),  I(q) = Scale int 4 pi r^2 j0(qr) gamma(r) dr
// (the union model with phi_1 = phi_0: gamma = (exp(K)-1)/(1/phi_0-1)).

static scalar gammaBooleanIntersection(scalar r, void *pam)
{
	sasfit_param * param;
	scalar fp1, sc, solid;
	param = (sasfit_param *) pam;
	fp1 = FP;		// p[1] of the sub-parameters holds phi_1
	solid = gsl_pow_2(1.0-fp1);	// = 1 - phi_0
	sc = 1.0 - 2.0*fp1 + fp1*fp1*exp(ThetaK(r,param));
	return 4*M_PI*r*r*gsl_sf_bessel_j0(Q*r)*(sc*sc - solid*solid)/((1.0-solid)*solid);
}

scalar sasfit_ff_boolean_intersection_model(scalar q, sasfit_param * param)
{
	scalar *aw, res, err;
	int lenaw = 4000;
	sasfit_param sub;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((SCALE < 0.0), param, "Scale(%lg) < 0",SCALE);
	SASFIT_CHECK_COND1((FP <= 0.0 || FP >= 1.0), param, "phi_0(%lg) not in (0,1)",FP);
	SASFIT_CHECK_COND1((MU <= 0.0), param, "mu(%lg) <= 0",MU);
	SASFIT_CHECK_COND1((SIGMA < 0.0), param, "sigma(%lg) < 0",SIGMA);

	sub = *param;
	sub.p[1] = 1.0 - sqrt(1.0-FP);	// phi_1
	sub.p[MAXPAR-1] = q;
	if (q == 0.0) return SCALE*sasfit_stoch_forward(&gammaBooleanIntersection, &sub);	// 2026-12-12: intdeo is NaN at q = 0
	aw = (scalar *)malloc((lenaw)*sizeof(scalar));
	sasfit_intdeoini(lenaw, GSL_DBL_MIN, sasfit_eps_get_nriq(), aw);
	sasfit_intdeo(&gammaBooleanIntersection, 0, q, aw, &res, &err, &sub);
	free(aw);
	return SCALE*res;
}

scalar sasfit_ff_boolean_intersection_model_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no amplitude
	return 0.0;
}

scalar sasfit_ff_boolean_intersection_model_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no particle volume
	return 0.0;
}

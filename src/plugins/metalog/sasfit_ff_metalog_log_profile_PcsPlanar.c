/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>

// define shortcuts for local parameters/variables

scalar metalog_log_profile_PcsPlanar(scalar y, sasfit_param *param) {
	scalar u,fsp,qmod,Qc, qc;
	qmod = Q;
	Qc = MLog(10 , y ,&param->p[4] , 10, BL, param);
	qc = mLog(10 , y ,&param->p[4] , 10, param);
	u=qmod*Qc;
	fsp = N*(1-y)*2/qc*cos(u); // 2026-11-28: dx = dy/m(y), m = qc is the density (was *qc)
	return fsp;
}
scalar sasfit_ff_metalog_log_profile_PcsPlanar(scalar q, sasfit_param * param)
{
    return gsl_pow_2(sasfit_ff_metalog_log_profile_PcsPlanar_f(q,param));
}

scalar sasfit_ff_metalog_log_profile_PcsPlanar_f(scalar q, sasfit_param * param)
{
    scalar yend;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	Q = q;
	param->p[1]=0; // lower bound is zero

	yend = sasfit_invert_func_v(BU,&sasfit_sd_metalog_log_clipped_v,DISTRIBUTION_QUANTILE,0,1,param);

	return sasfit_integrate(0,yend,&metalog_log_profile_PcsPlanar,param);
}

scalar sasfit_ff_metalog_log_profile_PcsPlanar_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


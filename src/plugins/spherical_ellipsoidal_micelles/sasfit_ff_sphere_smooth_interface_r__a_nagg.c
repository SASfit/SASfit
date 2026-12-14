/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11: sphere+R^-a_Nagg (sasfit_ff_sphere_r__a_nagg) with a smooth core-corona interface,
// core and corona amplitude times exp(-q^2 sigma^2/2)
// p = [N_agg, V_core, V_brush, eta_core, eta_brush, eta_solv, alpha, t, L/Rg, b/nu, xsolv_core, exvol, sigma]

#define NAGG	param->p[0]
#define V_CORE	param->p[1]
#define V_BRUSH	param->p[2]
#define ALPHA	param->p[6]
#define T	param->p[7]
#define L	param->p[8]
#define LB	param->p[9]
#define SIGMA	param->p[12]

scalar sasfit_ff_sphere_smooth_interface_r__a_nagg(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((NAGG < 0.0), param, "N_agg(%lg) < 0",NAGG);
	SASFIT_CHECK_COND1((V_CORE < 0.0), param, "V_core(%lg) < 0",V_CORE);
	SASFIT_CHECK_COND1((V_BRUSH < 0.0), param, "V_brush(%lg) < 0",V_BRUSH);
	SASFIT_CHECK_COND1((ALPHA < 0.0), param, "alpha(%lg) < 0",ALPHA);
	SASFIT_CHECK_COND1((T < 0.0), param, "t(%lg) < 0",T);
	SASFIT_CHECK_COND1((L <= 0.0), param, "L(%lg) <= 0",L);
	SASFIT_CHECK_COND1((LB < 0.0), param, "b(%lg) < 0",LB);
	SASFIT_CHECK_COND1((SIGMA < 0.0), param, "sigma(%lg) < 0",SIGMA);

	param->kernelSelector = SPHERE_RMA_NAGG_SMOOTH;
	return sasfit_ff_Sphere_R_ma_Profile(q,param);
}

scalar sasfit_ff_sphere_smooth_interface_r__a_nagg_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no single scattering amplitude (self term of the chains)
	return 0.0;
}

scalar sasfit_ff_sphere_smooth_interface_r__a_nagg_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	param->kernelSelector = SPHERE_RMA_NAGG;
	return sasfit_ff_Sphere_R_ma_Profile_v(q, param, dist);
}

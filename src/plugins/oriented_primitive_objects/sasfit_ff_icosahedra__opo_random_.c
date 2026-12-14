/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11: randomly oriented regular icosahedron (unit: vertices (0,+-1,+-phi) and cyclic permutations, edge 2), scaled as in sasfit_ff_icosahedra__opo_
// (average over the half sphere of directions of Q: the object is centrosymmetric)

static void icor_setup(opo_data *opod, sasfit_param * param)
{
	opod->a = A/2.0;
	opod->b = B*opod->a;
	opod->c = C*opod->a;
	opod->Rotation.convention = yaw_pitch_roll;
	opo_setEulerAngles(opod,0,0,0);
	opo_init(opod);
}

static opo_data icor_opod;

static scalar icor_kernel_f(scalar theta, scalar phi, sasfit_param * param)
{
	icor_opod.Q[0] = icor_opod.Qmod*cos(phi)*sin(theta);
	icor_opod.Q[1] = icor_opod.Qmod*sin(phi)*sin(theta);
	icor_opod.Q[2] = icor_opod.Qmod*cos(theta);
	opo_setQhat(&icor_opod);
	return (ETA_P-ETA_M)*icor_opod.detDinv*opo_FIco_unit(icor_opod.Qhat);
}

static scalar icor_kernel(scalar theta, scalar phi, sasfit_param * param)
{
	return gsl_pow_2(icor_kernel_f(theta, phi, param));
}

static int icor_init(scalar q, sasfit_param * param)
{
	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((A <= 0.0), param, "a(%lg) <= 0",A);
	SASFIT_CHECK_COND1((B <= 0.0), param, "mu(%lg) <= 0",B);
	SASFIT_CHECK_COND1((C <= 0.0), param, "nu(%lg) <= 0",C);
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(icor_opod.ea,EA_X,EA_Y,EA_Z),0.0),param,"vector [EA_X,EA_Y,EA_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(icor_opod.eb,EB_X,EB_Y,EB_Z),0.0),param,"vector [EB_X,EB_Y,EB_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(icor_opod.ec,EC_X,EC_Y,EC_Z),0.0),param,"vector [EC_X,EC_Y,EC_Z] must have a norm != 0");
	icor_setup(&icor_opod, param);
	SASFIT_CHECK_COND(SASFIT_EQUAL(icor_opod.detDinv,0.0),param,"vectors ea, eb, ec seem to be linear dependent");
	icor_opod.Qmod = q;
	sasfit_param_set_polar_theta(M_PI_2);
	sasfit_param_set_polar_phi(2.0*M_PI);
	return 0;
}

scalar sasfit_ff_icosahedra__opo_random_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (icor_init(q, param) || param->errStatus) return 0.0;
	return sasfit_orient_avg(&icor_kernel,param);
}

scalar sasfit_ff_icosahedra__opo_random__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (icor_init(q, param) || param->errStatus) return 0.0;
	return sasfit_orient_avg(&icor_kernel_f,param);
}

scalar sasfit_ff_icosahedra__opo_random__v(scalar x, sasfit_param * param, int dist)
{
	opo_data opod;
	scalar p[MAXPAR];
	int i;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	for (i = 0; i < MAXPAR; i++) p[i] = param->p[i];
	if (dist >= 0 && dist < MAXPAR) param->p[dist] = x;
	opo_set_e(opod.ea,EA_X,EA_Y,EA_Z);
	opo_set_e(opod.eb,EB_X,EB_Y,EB_Z);
	opo_set_e(opod.ec,EC_X,EC_Y,EC_Z);
	icor_setup(&opod, param);
	for (i = 0; i < MAXPAR; i++) param->p[i] = p[i];
	return fabs(opod.detDinv)*10.0*(3.0+sqrt(5.0))/3.0;
}

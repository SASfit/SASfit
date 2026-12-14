/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11: randomly oriented cube (unit: [-1,1]^3, edge 2), scaled as in sasfit_ff_hexahedra__opo_
// (average over the half sphere of directions of Q: the object is centrosymmetric)

static void hexr_setup(opo_data *opod, sasfit_param * param)
{
	opod->a = A/2.0;
	opod->b = B*opod->a;
	opod->c = C*opod->a;
	opod->Rotation.convention = yaw_pitch_roll;
	opo_setEulerAngles(opod,0,0,0);
	opo_init(opod);
}

static opo_data hexr_opod;

static scalar hexr_kernel_f(scalar theta, scalar phi, sasfit_param * param)
{
	hexr_opod.Q[0] = hexr_opod.Qmod*cos(phi)*sin(theta);
	hexr_opod.Q[1] = hexr_opod.Qmod*sin(phi)*sin(theta);
	hexr_opod.Q[2] = hexr_opod.Qmod*cos(theta);
	opo_setQhat(&hexr_opod);
	return (ETA_P-ETA_M)*hexr_opod.detDinv*opo_FHex_unit(hexr_opod.Qhat);
}

static scalar hexr_kernel(scalar theta, scalar phi, sasfit_param * param)
{
	return gsl_pow_2(hexr_kernel_f(theta, phi, param));
}

static int hexr_init(scalar q, sasfit_param * param)
{
	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((A <= 0.0), param, "a(%lg) <= 0",A);
	SASFIT_CHECK_COND1((B <= 0.0), param, "mu(%lg) <= 0",B);
	SASFIT_CHECK_COND1((C <= 0.0), param, "nu(%lg) <= 0",C);
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(hexr_opod.ea,EA_X,EA_Y,EA_Z),0.0),param,"vector [EA_X,EA_Y,EA_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(hexr_opod.eb,EB_X,EB_Y,EB_Z),0.0),param,"vector [EB_X,EB_Y,EB_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(hexr_opod.ec,EC_X,EC_Y,EC_Z),0.0),param,"vector [EC_X,EC_Y,EC_Z] must have a norm != 0");
	hexr_setup(&hexr_opod, param);
	SASFIT_CHECK_COND(SASFIT_EQUAL(hexr_opod.detDinv,0.0),param,"vectors ea, eb, ec seem to be linear dependent");
	hexr_opod.Qmod = q;
	sasfit_param_set_polar_theta(M_PI_2);
	sasfit_param_set_polar_phi(2.0*M_PI);
	return 0;
}

scalar sasfit_ff_hexahedra__opo_random_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (hexr_init(q, param) || param->errStatus) return 0.0;
	return sasfit_orient_avg(&hexr_kernel,param);
}

scalar sasfit_ff_hexahedra__opo_random__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (hexr_init(q, param) || param->errStatus) return 0.0;
	return sasfit_orient_avg(&hexr_kernel_f,param);
}

scalar sasfit_ff_hexahedra__opo_random__v(scalar x, sasfit_param * param, int dist)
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
	hexr_setup(&opod, param);
	for (i = 0; i < MAXPAR; i++) param->p[i] = p[i];
	return fabs(opod.detDinv)*8.0;
}

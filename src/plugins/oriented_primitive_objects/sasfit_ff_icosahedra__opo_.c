/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11: regular icosahedron (unit: vertices (0,+-1,+-phi) and cyclic permutations, edge 2), scaled by a/2 along e_a, mu a/2 along e_b, nu a/2 along e_c
// (a = edge length for mu = nu = 1 and orthonormal e_a, e_b, e_c), rotated by the Euler angles alpha, beta, gamma

static void ico_setup(opo_data *opod, sasfit_param * param, int oriented)
{
	opod->a = A/2.0;
	opod->b = B*opod->a;
	opod->c = C*opod->a;
	opod->Rotation.convention = yaw_pitch_roll;
	if (oriented) opo_setEulerAngles(opod,ALPHA,BETA,GAMMA);
	else          opo_setEulerAngles(opod,0,0,0);
	opo_init(opod);
}

scalar sasfit_ff_icosahedra__opo_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return gsl_pow_2(sasfit_ff_icosahedra__opo__f(q,param));
}

scalar sasfit_ff_icosahedra__opo__f(scalar q, sasfit_param * param)
{
	scalar psi;
	opo_data opod;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((A <= 0.0), param, "a(%lg) <= 0",A);
	SASFIT_CHECK_COND1((B <= 0.0), param, "mu(%lg) <= 0",B);
	SASFIT_CHECK_COND1((C <= 0.0), param, "nu(%lg) <= 0",C);
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(opod.ea,EA_X,EA_Y,EA_Z),0.0),param,"vector [EA_X,EA_Y,EA_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(opod.eb,EB_X,EB_Y,EB_Z),0.0),param,"vector [EB_X,EB_Y,EB_Z] must have a norm != 0");
	SASFIT_CHECK_COND(SASFIT_EQUAL(opo_set_e(opod.ec,EC_X,EC_Y,EC_Z),0.0),param,"vector [EC_X,EC_Y,EC_Z] must have a norm != 0");
	ico_setup(&opod, param, 1);
	SASFIT_CHECK_COND(SASFIT_EQUAL(opod.detDinv,0.0),param,"vectors ea, eb, ec seem to be linear dependent");
	opod.Qmod = q;
	psi = sasfit_param_override_get_psi(PSI_DEG*M_PI/180.);
	opod.Q[0] = q*cos(psi);
	opod.Q[1] = q*sin(psi);
	opod.Q[2] = 0;
	opo_setQhat(&opod);
	return (ETA_P-ETA_M)*opod.detDinv*opo_FIco_unit(opod.Qhat);
}

scalar sasfit_ff_icosahedra__opo__v(scalar x, sasfit_param * param, int dist)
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
	ico_setup(&opod, param, 1);
	for (i = 0; i < MAXPAR; i++) param->p[i] = p[i];
	return fabs(opod.detDinv)*10.0*(3.0+sqrt(5.0))/3.0;
}

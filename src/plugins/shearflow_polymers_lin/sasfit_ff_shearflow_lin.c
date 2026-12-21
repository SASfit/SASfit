/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables


void calc_QFVG(sasfit_param *param)
{
    int i;
    scalar M[3][3];
    scalar Q[3];
    scalar ef[3],ev[3],eg[3],c[3],s[3];
    s[0]=sin(PHI);  c[0]=cos(PHI);
    s[1]=sin(THETA);c[1]=cos(THETA);
    s[2]=sin(PSI);  c[2]=cos(PSI);
    M[0][0]= c[0]*c[1]*c[2]-s[0]*s[2];
    M[0][1]=-c[0]*c[1]*s[2]-s[0]*c[2];
    M[0][2]=                c[0]*s[1];
    M[1][0]= s[0]*c[1]*c[2]+c[0]*s[2];
    M[1][1]=-s[0]*c[1]*s[2]+c[0]*c[2];
    M[1][2]=                s[0]*s[1];
    M[2][0]=               -s[1]*c[2];
    M[2][1]=                s[1]*s[2];
    M[2][2]=                c[1];
    ef[0] = M[0][0];
    ef[1] = M[1][0];
    ef[2] = M[2][0];
    ev[0] = M[0][1];
    ev[1] = M[1][1];
    ev[2] = M[2][1];
    eg[0] = M[0][2];
    eg[1] = M[1][2];
    eg[2] = M[2][2];
    Q[0] = QMOD*cos(VARPHI);
    Q[1] = QMOD*sin(VARPHI);
    Q[2] = 0;
    QF=0;QV=0;QG=0;
    for (i=0;i<3;i++) {
        QF = QF + Q[i]*ef[i];
        QV = QV + Q[i]*ev[i];
        QG = QG + Q[i]*eg[i];
    }

}
// Two-stage form factor P = 2 int_0^1 (1-x) exp(-g(x)) dx, g = b x (x < f), g = b f + c (x-f) (x > f), in closed form
// with E1(z) = (1-exp(-z))/z and E2(z) = int_0^1 t exp(-z t) dt (series for small z). The former expression
// 2(e^(-bf)/c + (1-e^(-bf))(1/b-1/b^2) + ...) lost digits for small q (rel. error ~1e-5 at q Rg = 0.005), 0/0 at q = 0.
static scalar two_stage_E1(scalar z) {
    scalar sum = 0.0, term = 1.0;
    int k;
    if (fabs(z) >= 0.1) return -expm1(-z)/z;
    for (k = 0; k < 14; k++) {  // sum_k (-z)^k/(k+1)!
        if (k > 0) term *= -z/(k+1);
        sum += term;
    }
    return sum;
}
static scalar two_stage_E2(scalar z) {
    scalar sum = 0.0, term = 1.0;
    int k;
    if (fabs(z) >= 0.1) return (-expm1(-z) - z*exp(-z))/(z*z);
    for (k = 0; k < 14; k++) {  // sum_k (-z)^k/(k! (k+2))
        if (k > 0) term *= -z/k;
        sum += term/(k+2);
    }
    return sum;
}
static scalar two_stage(scalar b, scalar c, scalar f) {
    scalar L = 1.0-f;
    return 2.0*f*(two_stage_E1(b*f) - f*two_stage_E2(b*f))
         + 2.0*exp(-b*f)*L*L*(two_stage_E1(c*L) - two_stage_E2(c*L));
}

scalar sasfit_ff_shearflow_lin_core(sasfit_param *param)
{
    scalar b,c;
    b= gsl_pow_2(RG*ALPHA*QF)+gsl_pow_2(RG*BETA *QV)+gsl_pow_2(RG*GAMMA *QG);
    c= gsl_pow_2(RG*A    *QF)+gsl_pow_2(RG*B    *QV)+gsl_pow_2(RG*C     *QG);

    return two_stage(b,c,FP);

}

scalar sasfit_ff_shearflow_lin(scalar q, sasfit_param * param)
{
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
    PHI = PHI_DEG*M_PI/180.;
    THETA = THETA_DEG*M_PI/180.;
    PSI = PSI_DEG*M_PI/180.;
	calc_QFVG(param);
	return I0*sasfit_ff_shearflow_lin_core(param);
}

scalar sasfit_ff_shearflow_lin_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_shearflow_lin_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


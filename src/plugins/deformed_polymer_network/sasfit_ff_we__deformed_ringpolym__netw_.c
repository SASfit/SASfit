/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables
#define I0	param->p[0]
#define RG	param->p[1]
#define D0	param->p[2]
#define NU	param->p[3]
#define LAMBDA	param->p[4]
#define DUMMY	param->p[5]
#define PSI_DEG	param->p[6]
#define DELTA	(param->p[7]*M_PI/180.)
#define Q	param->p[MAXPAR-1]
#define PSI	param->p[MAXPAR-2]

// 2026-12-23: one term of ln K, -a tau1 (u - 1 + e^{-u}) - z2 tau2 (1 - e^{-s/tau2}) with u = s/tau1, written with expm1
// (the former -a s + a tau1 (1 - e^{-u}) cancelled for s << tau1); tau -> 0 limits: a s and 0 (as the Python port)
static scalar tube_term(scalar a, scalar tau1, scalar z2, scalar tau2, scalar s)
{
	scalar first, second;
	first = (tau1 > 0) ? tau1*(s/tau1 + expm1(-s/tau1)) : s;
	second = (tau2 > 0) ? -tau2*expm1(-s/tau2) : 0.0;
	return -a*first - z2*second;
}
scalar tube_model_WEring(scalar x, sasfit_param *param) {
	scalar Zmu[3], lambda_mu[3], xi[3], dmu[3], Prod,ij;
	int i;
	ij=x*(1-x);
	lambda_mu[0]=LAMBDA;
	lambda_mu[1]=1./sqrt(LAMBDA);
	lambda_mu[2]=lambda_mu[1];
	Zmu[0]=Q*cos(PSI-DELTA)*RG;
	Zmu[1]=Q*sin(PSI-DELTA)*RG;
	Zmu[2]=0;
	Prod=0;
	for (i=0;i<3;i++) {
		dmu[i]=D0*pow(lambda_mu[i],NU);
		xi[i]=gsl_pow_2(dmu[i]/RG)/(2.*sqrt(6.));
		Prod += tube_term(gsl_pow_2(Zmu[i]*lambda_mu[i]), xi[i], gsl_pow_2(Zmu[i]), xi[i], ij);
	}
	return 2*(1-x)*exp(Prod);
}
scalar sasfit_ff_we__deformed_ringpolym__netw_(scalar q, sasfit_param * param)
{
	sasfit_param sub;
	scalar res;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RG < 0.0), param, "Rg(%lg) < 0",RG); // modify condition to your needs
	SASFIT_CHECK_COND1((D0 < 0.0), param, "d0(%lg) < 0",D0); // modify condition to your needs
	SASFIT_CHECK_COND1((NU <= 0.0), param, "nu(%lg) <= 0",NU); // modify condition to your needs
	SASFIT_CHECK_COND1((LAMBDA < 0.0), param, "lambda(%lg) < 0",LAMBDA); // modify condition to your needs
	SASFIT_CHECK_COND1((DUMMY < 0.0), param, "dummy(%lg) < 0",DUMMY); // modify condition to your needs
	// psi and delta may have any value (only psi - delta matters); the former check of psi < 0 read the scratch
	// value PSI of the previous call before it was set below

	// insert your code here
	// the scratch values Q and PSI live in a local copy of the parameters (before 2026-12-18 they were
	// written into p[MAXPAR-2..MAXPAR-1] of the caller: not reentrant); errors of the integration are passed on
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[MAXPAR-1] = q;
	sub.p[MAXPAR-2] = sasfit_param_override_get_psi(PSI_DEG*M_PI/180.);
	res = sasfit_integrate(0.0,1.0,&tube_model_WEring,&sub);
	if (sub.errStatus) {
		sasfit_param_set_err(param, "%s", sub.errStr);
		return 0.0;
	}
	return I0*res;
}

scalar sasfit_ff_we__deformed_ringpolym__netw__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_we__deformed_ringpolym__netw__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


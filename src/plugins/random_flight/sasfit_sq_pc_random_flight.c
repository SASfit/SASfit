/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include <string.h>
#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define D	param->p[0]
#define N	param->p[1]
#define DELTA	param->p[2]
#define QD  param->p[MAXPAR-1]
#define QDelta  param->p[MAXPAR-2]
#define Q  param->p[MAXPAR-3]

scalar SQ_N_pc_random_flight(long NN, sasfit_param * param)
{
	scalar sincQD, DD2, DELTA2,NN2;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	if (fabs(QD) < 1e-3) {
		DD2 = D*D;
		DELTA2 = DELTA*DELTA;
		NN2 = NN*NN; // 2026-11-27: NN (was the parameter N)
		return NN - ((DD2 + 3*DELTA2)*(-1 + NN2)*Q*Q)/18. +
		  ((-1 + NN)*(1 + NN)*(-4*DD2*DD2 + 5*gsl_pow_2(DD2 + 3*DELTA2)*NN)*gsl_pow_4(Q))/2160.;
	}

	sincQD=gsl_sf_sinc(QD/M_PI);
	if (1.-sincQD*exp(-gsl_pow_2(QDelta)/2.) < 0.1) { // 2026-11-27: direct sum, a = sinc(qD) exp(-(q Delta)^2/2): the closed form cancels
		scalar s = 1.0, ak = 1.0, a = sincQD*exp(-gsl_pow_2(QDelta)/2.);
		long k;
		for (k=1; k<NN; k++) { ak *= a; s += 2.0*(NN-k)*ak/NN; }
		return s;
	}
	return (exp(gsl_pow_2(QDelta))*NN*gsl_pow_2(QD) +
     sin(QD)*(-(NN*sin(QD)) + 2*QD*
         (-exp(gsl_pow_2(QDelta)/2.) +
           gsl_pow_int(sincQD,NN)/
            exp((gsl_pow_2(QDelta)*(-1 + NN))/2.))))/
   (NN*gsl_pow_2(-(exp(gsl_pow_2(QDelta)/2.)*QD) + sin(QD)));

}

scalar sasfit_sq_pc_random_flight(scalar q, sasfit_param * param)
{
	scalar w;
	long NN;
	sasfit_param sub;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((D < 0.0), param, "D(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((DELTA <= 0.0), param, "DELTA(%lg) <= 0",DELTA); // modify condition to your needs
	SASFIT_CHECK_COND1((N < 1.0), param, "N(%lg) < 1",N); // modify condition to your needs

	// insert your code here
	// 2026-12-13: q, q D and q Delta in a local copy of the parameters (were written into param->p[MAXPAR-1..3] of
	// the caller)
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	sub.p[MAXPAR-3] = q;
	sub.p[MAXPAR-1] = q*D;
	sub.p[MAXPAR-2] = q*DELTA;
	NN = lround(floor(N));
	w = N-floor(N);

	return (1-w)*SQ_N_pc_random_flight(NN,&sub)+w*SQ_N_pc_random_flight(NN+1,&sub);
}

scalar sasfit_sq_pc_random_flight_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_pc_random_flight_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


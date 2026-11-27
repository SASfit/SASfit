/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define D	param->p[0]
#define SIGMA	fabs(param->p[1])
#define NN	param->p[2]
#define THETA_DEG param->p[3]
#define PHI_DEG param->p[4]
#define PSI_DEG param->p[5]
#define TN param->p[MAXPAR-3]
#define GAMMA param->p[MAXPAR-2]
#define Q param->p[MAXPAR-1]


#include <gsl/gsl_integration.h>
/* 2026-11-27: int_0^1 cos(a c) exp(-b c^2) dc, 16-point Gauss-Legendre on panels of at most pi/2 rad of a c */
static scalar pc1d_avg_cos_gauss(scalar a, scalar b)
{
	static gsl_integration_glfixed_table *tab = NULL;
	int i, j, np;
	scalar s = 0.0, lo, hi, xi, wi;
	if (tab == NULL) tab = gsl_integration_glfixed_table_alloc(16);
	np = (int)ceil(fabs(a)/M_PI_2) + 1;
	for (j = 0; j < np; j++) {
		lo = (scalar)j/np; hi = (scalar)(j+1)/np;
		for (i = 0; i < 16; i++) {
			gsl_integration_glfixed_point(lo, hi, i, &xi, &wi, tab);
			s += wi*cos(a*xi)*exp(-b*xi*xi);
		}
	}
	return s;
}

scalar sasfit_sq_paracrystal_1d_random_tinySigma(scalar theta, void *pam) {
    scalar A, AA, BB;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	if (D*Q*cos(theta)<1e-4) {
        return TN/720.*(720-60*(TN*TN-1)*gsl_pow_2(D*Q*cos(theta))+gsl_pow_4(D*Q*cos(theta))*(3-5*TN*TN+2*gsl_pow_4(TN)));
	}
	return (cos(D*TN*Q*cos(theta))-1) / (TN*(cos(D*Q*cos(theta))-1));
}

scalar sasfit_sq_paracrystal_1d_random_tinySigma_sasfit(scalar theta, sasfit_param *param)
{
    return sasfit_sq_paracrystal_1d_random_tinySigma(theta, param);
}

scalar sasfit_sq_paracrystal_1d_random(scalar q, sasfit_param * param)
{
	scalar a, b, tmp, ferf,SQ, SQN[2], w, rw1, iw1, rw2, iw2, a2b;
	int i,imax,k,tn;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((D < 0.0), param, "D(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((NN < 1.0), param, "N(%lg) < 1",NN); // modify condition to your needs
	SASFIT_CHECK_COND1((SIGMA == 0.0), param, "sigma(%lg) == 0",SIGMA); // modify condition to your needs

	// insert your code here

    w = NN - floor(NN);
    if (w==0) {
        imax = 0;
    } else {
        imax = 1;
    }
    TN = lround(NN);
    tn = TN;

    if (SIGMA <= 0) {
        Q = q;
        SQ = sasfit_integrate(0,M_PI_2,&sasfit_sq_paracrystal_1d_random_tinySigma_sasfit,param);
        TN++;
        return SQ*(1-w)+w*sasfit_integrate(0,M_PI_2,&sasfit_sq_paracrystal_1d_random_tinySigma_sasfit,param);
    }
    for (i=0;i<=imax;i++) {
        tn = lround(floor(NN))+i; // 2026-11-27: floor(N) and floor(N)+1 (was lround(N) for both)
        TN = tn;
        SQ = 1.0;
        tmp = gsl_pow_2(q*SIGMA)/2.;

        for (k=1; k < tn ;k++) {
            // 2026-11-27: int_0^1 cos(a c) exp(-b c^2) dc by Gauss-Legendre panels; the erfi expression overflowed
            // (exp(-a^2/4b) erfi(a/2 sqrt(b)) with a/2sqrt(b) >> 1, results up to 1e28 for sigma << D)
            ferf = (tn-k)*pc1d_avg_cos_gauss(k*D*q, k*gsl_pow_2(q*SIGMA)/2.);
            SQ = SQ+2.0/tn * ferf;
//		SQ = SQ+2.0/tn * (tn-k)*cos(k*D*tmp) * exp(-a*gsl_pow_2(tmp*SIGMA)/2.0);
        }
        SQN[i] = SQ;
    }
	return (1-w)*SQN[0]+w*SQN[1];
}

scalar sasfit_sq_paracrystal_1d_random_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_paracrystal_1d_random_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


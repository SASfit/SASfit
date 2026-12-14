/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>
#include <string.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define D	param->p[1]
#define DUMMY	param->p[2]
#define NU	param->p[3]
#define Q   param->p[MAXPAR-1]
#define SIGMA_SD    param->p[MAXPAR-2]
#define NMEAN    param->p[MAXPAR-3]
#define NSIGN    param->p[MAXPAR-4]



scalar perfect_ordered_core(scalar x, void * pam)
{
    sasfit_param * param;
	param = (sasfit_param *) pam;

    N = NSIGN*x;
    return 1./(SIGMA_SD*sqrt(2*M_PI))*exp(-gsl_pow_2((x-NMEAN)/SIGMA_SD)/2.)*(sasfit_sq_perfect_ordered(Q,param)-NU); // 2026-11-27: NU added once below
}


/* 2026-11-27: exact integral of G(x; |N|, sigma) S(x) over [|N|-2 sigma, |N|+12 sigma], S linear between the integers
   (sasfit_intdeo is a rule for Fourier integrals int f(x) sin(w x) dx: errors 1e-6 at small q, up to 70% at large q
   for this piecewise linear integrand)
   2026-12-13: divided by the weight of the truncated Gaussian (0.977), so that the N distribution is normalised;
   S(x) is evaluated with a local copy of the parameters (the caller's N and p[MAXPAR-4..MAXPAR-1] are left alone,
   reentrant), errors of S are passed on */
static scalar ml_sd_exact(scalar q, sasfit_param *param, scalar (*S)(scalar, sasfit_param *))
{
    sasfit_param sub;
    scalar mu = fabs(N), s, a, b, res = 0, wsum = 0, lo, hi, P, X, T, Sm, Sm1;
    long m, m0, m1;
    s = (mu >= 5) ? sqrt(mu) : 0.5*(mu-1);
    a = mu-2*s;
    b = mu+12*s;
    m0 = (long)floor(a);
    m1 = (long)ceil(b);
    sasfit_init_param(&sub);
    memcpy(sub.p, param->p, sizeof(sub.p));
    for (m = m0; m < m1; m++) {
        lo = GSL_MAX(m, a);
        hi = GSL_MIN(m+1, b);
        P = 0.5*(gsl_sf_erf((hi-mu)/(s*M_SQRT2)) - gsl_sf_erf((lo-mu)/(s*M_SQRT2)));
        X = mu*P - s*s*(exp(-gsl_pow_2((hi-mu)/s)/2.) - exp(-gsl_pow_2((lo-mu)/s)/2.))/(s*sqrt(2*M_PI));
        T = X - m*P;
        sub.p[0] = m;
        Sm = S(q, &sub) - NU;
        sub.p[0] = m+1;
        Sm1 = S(q, &sub) - NU;
        if (sub.errStatus) {
            sasfit_param_set_err(param, "%s", sub.errStr);
            return 0.0;
        }
        res += (P-T)*Sm + T*Sm1;
        wsum += P;
    }
    return res/wsum + NU;
}

scalar sasfit_sq_perfect_ordered_sd(scalar q, sasfit_param * param)
{
    scalar *aw, res,err,eps_nriq;
    int lenaw=4000;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
//	SASFIT_CHECK_COND1((N < 0.0), param, "N(%lg) < 0",N); // modify condition to your needs
	SASFIT_CHECK_COND1((D < 0.0), param, "d(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((DUMMY < 0.0), param, "dummy(%lg) < 0",DUMMY); // modify condition to your needs
	SASFIT_CHECK_COND1((NU < 0.0), param, "Nu(%lg) < 0",NU); // modify condition to your needs
	SASFIT_CHECK_COND1((fabs(N) <= 1.0), param, "|N|(%lg) <= 1",N); // 2026-11-27: sigma = 0.5 (|N|-1) must be > 0

	// insert your code here

	// 2026-12-13: no scratch values in p[MAXPAR-4..MAXPAR-1] any more (ml_sd_exact works on a copy)
	return ml_sd_exact(q, param, &sasfit_sq_perfect_ordered);
//    return sasfit_integrate(NMEAN-2*SIGMA_SD,NMEAN+2*SIGMA_SD,&perfect_ordered_core,param)+NU;
}

scalar sasfit_sq_perfect_ordered_sd_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_perfect_ordered_sd_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

;

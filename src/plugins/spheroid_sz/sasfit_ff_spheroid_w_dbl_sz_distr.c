/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define R_POLAR	param->p[0]
#define K_POLAR	param->p[1]
#define R_EQUATORIAL	param->p[2]
#define K_EQUATORIAL	param->p[3]
#define DELTA_ETA	param->p[4]


// implemented 2026-12-11 (the draft only returned 1): randomly oriented spheroids whose polar and equatorial semi
// axes have independent gamma (Schulz-Zimm) distributions with the modes R_polar, R_equatorial and the shapes
// k_polar, k_equatorial > 1 (theta = R/(k-1), mean k theta), as spheroid w. g-size distr. for each axis:
//   I(q) = Delta_eta^2 <int_0^1 [V Phi(q r(mu))]^2 dmu>,  V = 4/3 pi Re^2 Rp,  r(mu) = sqrt(Re^2 (1-mu^2) + Rp^2 mu^2),
// Phi(x) = 3 (sin x - x cos x)/x^3; the gamma averages run between the quantiles 1e-14 and 1 - 1e-14; all
// integrals by Gauss-Legendre (12 nodes) on panels of at most 2 rad phase.

#include <gsl/gsl_cdf.h>
#include <gsl/gsl_randist.h>
#include <gsl/gsl_integration.h>

#define SDS_PTAIL 1e-14
#define SDS_NGL 12

static scalar sds_phi(scalar x)
{
	scalar x2 = x*x;
	if (fabs(x) < 0.1)
		return (1. - (211.*x2)/2860. + (2647.*x2*x2)/2162160.) / (1. + (15.*x2)/572. + (17.*x2*x2)/61776.);
	return 3.0*(sin(x)-x*cos(x))/(x*x2);
}

// Gauss-Legendre nodes (SDS_NGL per panel) on [lo, hi] in npan panels; returns the number of nodes (malloc'ed)
static int sds_nodes(scalar lo, scalar hi, int npan, scalar **x, scalar **w)
{
	gsl_integration_glfixed_table *t = gsl_integration_glfixed_table_alloc(SDS_NGL);
	scalar h = (hi-lo)/npan;
	int i, k, n = npan*SDS_NGL;
	*x = (scalar *) malloc(n*sizeof(scalar)); *w = (scalar *) malloc(n*sizeof(scalar));
	for (k = 0; k < npan; k++)
		for (i = 0; i < SDS_NGL; i++)
			gsl_integration_glfixed_point(lo+k*h, lo+(k+1)*h, i, &(*x)[k*SDS_NGL+i], &(*w)[k*SDS_NGL+i], t);
	gsl_integration_glfixed_table_free(t);
	return n;
}

// gamma-pdf weighted nodes between the quantiles SDS_PTAIL and 1 - SDS_PTAIL, panels of <= 2 rad phase
static int sds_gamma_nodes(scalar k, scalar theta, scalar q, scalar **x, scalar **w)
{
	scalar lo = gsl_cdf_gamma_Pinv(SDS_PTAIL, k, theta), hi = gsl_cdf_gamma_Qinv(SDS_PTAIL, k, theta);
	int i, n = sds_nodes(lo, hi, GSL_MAX(8, (int) ceil(q*(hi-lo)/2.0)), x, w);
	for (i = 0; i < n; i++) (*w)[i] *= gsl_ran_gamma_pdf((*x)[i], k, theta);
	return n;
}

static scalar sds_average(scalar q, sasfit_param * param, int amplitude)
{
	scalar *re, *wre, *rp, *wrp, *mu, *wmu, sum = 0.0, s2, s3, f, r;
	int nre, nrp, nmu, i, j, k;
	nre = sds_gamma_nodes(K_EQUATORIAL, R_EQUATORIAL/(K_EQUATORIAL-1.0), q, &re, &wre);
	nrp = sds_gamma_nodes(K_POLAR, R_POLAR/(K_POLAR-1.0), q, &rp, &wrp);
	nmu = sds_nodes(0.0, 1.0, GSL_MAX(4, (int) ceil(q*GSL_MAX(re[nre-1], rp[nrp-1])/2.0)), &mu, &wmu);
	for (i = 0; i < nre; i++) {
		s2 = 0.0;
		for (j = 0; j < nrp; j++) {
			s3 = 0.0;
			for (k = 0; k < nmu; k++) {
				r = sqrt(re[i]*re[i]*(1.0-mu[k]*mu[k]) + rp[j]*rp[j]*mu[k]*mu[k]);
				f = 4.0/3.0*M_PI*re[i]*re[i]*rp[j]*sds_phi(q*r);
				s3 += wmu[k]*((amplitude) ? f : f*f);
			}
			s2 += wrp[j]*s3;
		}
		sum += wre[i]*s2;
	}
	free(re); free(wre); free(rp); free(wrp); free(mu); free(wmu);
	return sum;
}

#define SDS_CHECKS \
	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q); \
	SASFIT_CHECK_COND1((R_POLAR <= 0.0), param, "R_polar(%lg) <= 0",R_POLAR); \
	SASFIT_CHECK_COND1((K_POLAR <= 1.0), param, "k_polar(%lg) <= 1",K_POLAR); \
	SASFIT_CHECK_COND1((R_EQUATORIAL <= 0.0), param, "R_equatorial(%lg) <= 0",R_EQUATORIAL); \
	SASFIT_CHECK_COND1((K_EQUATORIAL <= 1.0), param, "k_equatorial(%lg) <= 1",K_EQUATORIAL)

scalar sasfit_ff_spheroid_w_dbl_sz_distr(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	SDS_CHECKS;
	return gsl_pow_2(DELTA_ETA)*sds_average(q, param, 0);
}

scalar sasfit_ff_spheroid_w_dbl_sz_distr_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	SDS_CHECKS;
	return DELTA_ETA*sds_average(q, param, 1);
}

scalar sasfit_ff_spheroid_w_dbl_sz_distr_v(scalar x, sasfit_param * param, int dist)
{
	scalar rp = R_POLAR, re = R_EQUATORIAL;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (dist == 0) rp = x;
	if (dist == 2) re = x;
	return 4./3.*M_PI*re*re*rp;	// at the modes
}

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define SIGMA	fabs(param->p[1])
#define MU	param->p[2]
#define TAU	fabs(param->p[3])

static scalar CDFnormal(scalar x, scalar mu, scalar sigma) {
    scalar z;
    z = (x-mu)/sigma;
	return 0.5*(1+gsl_sf_erf(z/sqrt(2.)));
}

static scalar fpdf1(scalar x, sasfit_param *param) {
    return SIGMA/TAU*sqrt(M_PI/2.0)*exp(0.5*gsl_pow_2(SIGMA/TAU)-(x-MU)/TAU)*gsl_sf_erfc(1./sqrt(2)*(SIGMA/TAU-(x-MU)/SIGMA));
}
static scalar fpdf2(scalar x, sasfit_param *param) {
    scalar z;
    z=(x-MU)/SIGMA;
    return exp(-0.5*z*z)*SIGMA/TAU*sqrt(M_PI/2.0)*erfcx(1./sqrt(2.)*(SIGMA/TAU-z));
}
static scalar fpdf3(scalar x, sasfit_param *param) {
    scalar z;
    z=(x-MU)/SIGMA;
    return exp(-0.5*z*z)/(1+z*TAU/SIGMA);
}

scalar sasfit_sd_exponentially_modified_gaussian(scalar x, sasfit_param * param)
{
    scalar z, fpdf;
    int choice;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((SIGMA == 0.0), param, "sigma(%lg) == 0",SIGMA); // modify condition to your needs

	// insert your code here
	// normalised on x >= 0 (division by 1 - F(0)): 0 for x < 0 (2026-12-19; before, the density continued to x < 0)
	if (x < 0) return 0.0;
	z=1/sqrt(2.)*(SIGMA/TAU-(x-MU)/SIGMA);
	if (z<0) {
        choice=1;
	} else if (z<=6.71e7) {
	    choice=2;
	} else {
	    choice=3;
	}
	switch (choice) {
	    case 1: fpdf = fpdf1(x,param);
                break;
	    case 2: fpdf = fpdf2(x,param);
                break;
	    default: fpdf = fpdf3(x,param) ;
	}
	return N*fpdf/(SIGMA*sqrt(M_PI/2.)*2.*(1-sasfit_sd_exponentially_modified_gaussian_f(0,param)));
}

scalar sasfit_sd_exponentially_modified_gaussian_f(scalar x, sasfit_param * param)
{
    scalar u,v;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	if (TAU == 0) {
        return CDFnormal(x,MU,SIGMA);
	} else {
	    u = (x-MU)/TAU;
	    v = SIGMA/TAU;
	    // F = Phi((x-mu)/sigma) - exp(-u+v^2/2) Phi((x-mu)/sigma - v); the exponent was garbled (2026-11-24)
	    return CDFnormal(u,0,v)-exp(-u+0.5*v*v+log(CDFnormal(u,v*v,v)));
	}
}


/* the distribution normalised on x >= 0 (as the intensity): p(x) = f(x)/(1 - F(0)), F_0(x) = (F(x) - F(0))/(1 - F(0)) */
typedef struct { sasfit_param par; double F0; } emg_ctx;
static double emg_pdf(double x, void *v)
{
	emg_ctx *c = (emg_ctx *) v;
	double r;
	if (x < 0) return 0.0;
	r = sasfit_sd_exponentially_modified_gaussian(x, &c->par);   /* N = 1 in c->par */
	return gsl_finite(r) ? r : 0.0;   /* inf*0 far in the tail */
}
static double emg_cdf(double x, void *v)
{
	emg_ctx *c = (emg_ctx *) v;
	double r;
	if (x <= 0) return 0.0;
	r = (sasfit_sd_exponentially_modified_gaussian_f(x, &c->par) - c->F0) / (1.0 - c->F0);
	return gsl_finite(r) ? r : 1.0;   /* nan far in the upper tail */
}

scalar sasfit_sd_exponentially_modified_gaussian_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h) of the distribution normalised on
     *   x >= 0 like the intensity: quantile, quantile density, N p(x), N F(x), mode, mean, variance, median,
     *   Bowley skewness, Moors kurtosis. Before 2026-12-12 this function returned 0.
     */
    emg_ctx c;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	c.par = *param;
	c.par.p[0] = 1.0;
	c.F0 = sasfit_sd_exponentially_modified_gaussian_f(0.0, &c.par);
	sasfit_sdst_dist_init(&d, &c);
	d.pdf = &emg_pdf;
	d.cdf = &emg_cdf;
	d.lo = 0.0;
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}


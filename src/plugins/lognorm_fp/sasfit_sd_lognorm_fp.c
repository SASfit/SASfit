/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define FP	param->p[0]
#define SIGMA	fabs(param->p[1])
#define P	param->p[2]
#define MU	param->p[3]
#define LENGTH2	fabs(param->p[4])
#define LENGTH3	fabs(param->p[5])
#define SHAPE	param->p[6]
#define N param->p[MAXPAR-1]

static scalar Xn(int n, sasfit_param *param) {
    return gsl_pow_int(MU,n)*exp(0.5*SIGMA*SIGMA*n*(2-2*P+n));
}

scalar sasfit_sd_lognorm_fp(scalar X, sasfit_param * param)
{
    scalar c, LNf;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((X < 0.0), param, "X(%lg) < 0",X);
	SASFIT_CHECK_COND1((SIGMA <= 0.0), param, "sigma(%lg) <= 0",SIGMA); // modify condition to your needs
	SASFIT_CHECK_COND1((P < 0.0), param, "p(%lg) < 0",P); // modify condition to your needs
	SASFIT_CHECK_COND1((MU <= 0.0), param, "mu(%lg) <= 0",MU); // modify condition to your needs
	SASFIT_CHECK_COND1((LENGTH2 < 0.0), param, "length2(%lg) < 0",LENGTH2); // modify condition to your needs
	SASFIT_CHECK_COND1((LENGTH3 < 0.0), param, "length3(%lg) < 0",LENGTH3); // modify condition to your needs

	// insert your code here

	switch (lround(SHAPE)) {
	    case 1:  // Sphere dR
	        N = 3./4.*FP/1E21/M_PI /Xn(3,param);
	        //exp(-3./2.*SIGMA*SIGMA*(-5.+2.*P));
	        break;
        case 2:  // Cylinder dR
	        N = FP/M_PI/1E21 / (Xn(2,param)*LENGTH2);
	        break;
        case 3:  // Cylinder dL
            N = FP/M_PI/1E21 / (Xn(1,param)*gsl_pow_2(LENGTH2));
	        break;
        case 4:  // Sph. Sh. iii dR;  volume fraction of core plus shell
            N = FP/4./M_PI/1E21 / (1./3.*Xn(3,param)+LENGTH2*Xn(2,param)+gsl_pow_2(LENGTH2)*Xn(1,param)+gsl_pow_3(LENGTH2)*Xn(0,param)/3.);
	        break;
        case 5:  // Sph. Sh. iii d DeltaR;  volume fraction of core plus shell
            N = FP/4./M_PI/1E21 / (1./3.*gsl_pow_3(LENGTH2)*Xn(0,param)+gsl_pow_2(LENGTH2)*Xn(1,param)+LENGTH2*Xn(2,param)+Xn(3,param)/3.);
	        break;
        case 6:  // Sph. Sh. iii dR;  volume fraction of core
            N = FP*3./4./M_PI/1E21/Xn(3,param);
	        break;
        case 7:  // Sph. Sh. iii d DeltaR;  volume fraction of core
            N = FP*3./4./M_PI/1E21/(gsl_pow_3(LENGTH2)*Xn(0,param));
	        break;
        case 8:  // Sph. Sh. iii d R;  volume fraction of shell
            N = FP/4./M_PI/1E21 / (LENGTH2*Xn(2,param)+gsl_pow_2(LENGTH2)*Xn(1,param)+gsl_pow_3(LENGTH2)*Xn(0,param)/3.);
	        break;
        case 9:  // Sph. Sh. iii d DeltaR;  volume fraction of shell
            N = FP/4./M_PI/1E21 / (gsl_pow_2(LENGTH2)*Xn(1,param)+LENGTH2*Xn(2,param)+Xn(3,param)/3.);
	        break;
        case 10: // CylShell1 dR;  volume fraction of core plus shell
            N = FP/M_PI/1E21 / (LENGTH3*(gsl_pow_2(LENGTH2)*Xn(0,param)+2*LENGTH2*Xn(1,param)+Xn(2,param)));
	        break;
        case 11: // CylShell1 d DeltaR;  volume fraction of core plus shell
            N = FP/M_PI/1E21 / (LENGTH3*(gsl_pow_2(LENGTH2)*Xn(0,param)+2*LENGTH2*Xn(1,param)+Xn(2,param)));
	        break;
        case 12: // CylShell1 d L;  volume fraction of core plus shell
            N = FP/M_PI/1E21 / (Xn(1,param)*(gsl_pow_2(LENGTH3)+2*LENGTH2*LENGTH3+gsl_pow_2(LENGTH2)));
	        break;
        case 13: // CylShell1 dR;  volume fraction of core
            N = FP/M_PI/1E21/(LENGTH3*Xn(2,param));
	        break;
        case 14: // CylShell1 d DeltaR;  volume fraction of core
            N = FP/M_PI/1E21/(LENGTH3*gsl_pow_2(LENGTH2)*Xn(0,param));
	        break;
        case 15: // CylShell1 dL;  volume fraction of core
            N = FP/M_PI/1E21/(gsl_pow_2(LENGTH2)*Xn(1,param));
	        break;
        case 16: // CylShell1 dR;  volume fraction of shell
            N = FP/M_PI/1E21/(LENGTH3*(gsl_pow_2(LENGTH2)*Xn(0,param)+2*Xn(1,param)*LENGTH2));
	        break;
        case 17: // CylShell1 d DeltaR;  volume fraction of shell
            N = FP/M_PI/1E21/(LENGTH3*(Xn(2,param)+2*LENGTH2*Xn(1,param)));
	        break;
        case 18: // CylShell1 dL;  volume fraction of shell
            N = FP/M_PI/1E21/(Xn(1,param)*(gsl_pow_2(LENGTH3)+2*LENGTH2*LENGTH3));
	        break;
        default:
            sasfit_err("UNKNOWN shape parameter, SHAPE in [1,18]\n");
	        return 0;
	}


	if (X == 0.0) return 0.0;

	c = 1.0/sqrt(M_PI*2.0)/SIGMA/pow(MU,1.0-P) / exp(0.5*pow(SIGMA*(1.0-P),2.0));
	LNf = N*c* pow(X,-P) * exp(-0.5*pow(log(X/MU)/SIGMA,2.0));

	return LNf;
	return 0.0;
}

scalar sasfit_sd_lognorm_fp_f(scalar X, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/* lognormal loc + scale exp(s W), W ~ N(0,1) (statistics of the _v function, 2026-12-12) */
typedef struct { double loc, scale, s; } fpln_ln;
static double fpln_ln_w(double x, void *v) { fpln_ln *c = (fpln_ln *) v; return log((x - c->loc) / c->scale) / c->s; }
static double fpln_ln_dw(double x, void *v) { fpln_ln *c = (fpln_ln *) v; return 1.0 / (c->s * (x - c->loc)); }
static double fpln_ln_t(double w, void *v) { fpln_ln *c = (fpln_ln *) v; return c->loc + c->scale * exp(c->s * w); }
static void fpln_ln_dist(sasfit_sdst_dist *d, sasfit_sdst_tr *tr, fpln_ln *c)
{
	tr->base = SASFIT_SDST_NORMAL;
	tr->w = &fpln_ln_w;
	tr->dw = &fpln_ln_dw;
	tr->t = &fpln_ln_t;
	tr->c = c;
	sasfit_sdst_dist_tr(d, tr, c->loc, GSL_POSINF, GSL_POSINF);
	d->has_mean = d->has_var = 1;
	d->mean = c->loc + c->scale * exp(0.5 * c->s * c->s);
	d->var = c->scale * c->scale * exp(c->s * c->s) * expm1(c->s * c->s);
	d->has_mode = 1;
	d->mode = c->loc + c->scale * exp(-c->s * c->s);
}

scalar sasfit_sd_lognorm_fp_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h): quantile, quantile density,
     *   N p(x), N F(x), mode, mean, variance, median, Bowley skewness, Moors kurtosis.
     *   Lognormal with scale mu exp((1-p) sigma^2); N from the volume fraction fp and the shape (set by
     *   sasfit_sd_lognorm_fp). Before 2026-12-12 this function returned 0.
     */
    fpln_ln c;
    sasfit_sdst_tr tr;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	sasfit_sd_lognorm_fp(MU, param);   /* checks the parameters and sets N = param->p[MAXPAR-1] */
	if (param->errStatus) return 0.0;
	c.loc = 0.0;
	c.s = SIGMA;
	c.scale = MU * exp((1 - P) * SIGMA * SIGMA);
	fpln_ln_dist(&d, &tr, &c);
	return sasfit_sdst_stat(&d, u, dist, N);
}


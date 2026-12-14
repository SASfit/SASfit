/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar e_l_ll__v0(scalar u, sasfit_param * param, int dist);
#include <gsl/gsl_cdf.h>

// define shortcuts for local parameters/variables (2026-12-11)
#define TH	param->p[4]
#define AL	param->p[5]
#define BE	param->p[6]

/*
 * E-L{LL}, exponential-Lindley{log-logistic} (Hamed, Alzaghal, J. Stat. Distrib. Appl. 8:11 (2021),
 * doi:10.1186/s40488-021-00127-y), R one-parameter Lindley(theta): with r = F_R/(1-F_R),
 * F(x) = 1 - exp(-alpha r^(1/beta)), x >= 0;
 * f(x) = alpha/beta r^(1/beta-1) f_R/(1-F_R)^2 exp(-alpha r^(1/beta)), f_R/(1-F_R)^2 = theta^2 (1+theta) (1+x) e^(theta x)/(1+theta+theta x)^2
 * (the paper prints (1+theta+theta x) without the square: not the derivative of its CDF);
 * Q(p) = -(1+theta)/theta - W_-1(-(1+theta) e^-(1+theta)/(1+r))/theta, r = (-log(1-p)/alpha)^beta.
 */
static scalar e_l_ll__mlogS(scalar x, scalar t)	// -log(1 - F_Lindley(x))
{
	return t*x - log1p(t*x/(t+1.0));
}

static int e_l_ll__check(sasfit_param * param)
{
	SASFIT_CHECK_COND1((TH <= 0.0), param, "theta(%lg) <= 0",TH);
	SASFIT_CHECK_COND1((AL <= 0.0), param, "alpha(%lg) <= 0",AL);
	SASFIT_CHECK_COND1((BE <= 0.0), param, "beta(%lg) <= 0",BE);
	return 0;
}

static scalar e_l_ll__logpdf(scalar x, sasfit_param * param)	// log of the normalised density
{
	scalar m, lr;
	if (x <= 0) return (x == 0 && BE == 1.0) ? log(AL*TH*TH/(1.0+TH)) : GSL_NEGINF;
	m = e_l_ll__mlogS(x, TH);
	lr = (m > 1.0) ? m + log(-expm1(-m)) : log(expm1(m));	// log r, r = e^m - 1
	return log(AL/BE) + (1.0/BE-1.0)*lr + log(TH*TH*(1.0+TH)*(1.0+x)) - 2.0*log(1.0+TH+TH*x) + TH*x
	       - AL*exp(lr/BE);
}

static scalar e_l_ll__cdf(scalar x, sasfit_param * param)
{
	if (x <= 0) return 0.0;
	return -expm1(-AL*pow(expm1(e_l_ll__mlogS(x, TH)), 1.0/BE));
}

static scalar e_l_ll__quantile(scalar p, sasfit_param * param)
{
	scalar r;
	if (p <= 0) return 0.0;
	r = pow(-log1p(-p)/AL, BE);
	return -(1.0+TH)/TH - gsl_sf_lambert_Wm1(-(1.0+TH)*exp(-(1.0+TH))/(1.0+r))/TH;
}

scalar sasfit_sd_e_l_ll_(scalar x, sasfit_param * param)
{
	scalar lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	e_l_ll__check(param);
	if (param->errStatus) return 0.0;
	lp = e_l_ll__logpdf(x, param);
	return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
}

scalar sasfit_sd_e_l_ll__f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	e_l_ll__check(param);
	if (param->errStatus) return 0.0;
	return N*e_l_ll__cdf(x, param);
}

static scalar e_l_ll__v0(scalar u, sasfit_param * param, int dist)
{
    scalar y, LQ, UQ, M, K, lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	e_l_ll__check(param);
	if (param->errStatus) return 0.0;
	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_QUANTILE;
        case DISTRIBUTION_QUANTILE:
                y = u;
                if (y >= 1) y = 1-sasfit_eps_get_nriq();
                return e_l_ll__quantile(y, param);
        case DISTRIBUTION_QUANTILE_DENS:
                y = u;
                if (y <= 0 || y >= 1) return GSL_POSINF;
                lp = e_l_ll__logpdf(e_l_ll__quantile(y, param), param);
                return exp(-lp);
        case DISTRIBUTION_PROBABILITY:
                lp = e_l_ll__logpdf(u, param);
                return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
        case DISTRIBUTION_CUMULATIVE:
                return N*e_l_ll__cdf(u, param);
        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_e_l_ll__v(0.5,param,DISTRIBUTION_QUANTILE);
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_e_l_ll__v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_e_l_ll__v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_e_l_ll__v(0.5,param,DISTRIBUTION_QUANTILE);
                return (LQ+UQ-2*M)/(UQ-LQ);
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_e_l_ll__v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_e_l_ll__v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_e_l_ll__v(7./8.,param,DISTRIBUTION_QUANTILE) + sasfit_sd_e_l_ll__v(3./8.,param,DISTRIBUTION_QUANTILE)
                   - sasfit_sd_e_l_ll__v(5./8.,param,DISTRIBUTION_QUANTILE) - sasfit_sd_e_l_ll__v(1./8.,param,DISTRIBUTION_QUANTILE);
                return K/(UQ-LQ);
        case DISTRIBUTION_MODE:
        case DISTRIBUTION_MEAN:
        case DISTRIBUTION_VARIANCE:
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_e_l_ll__v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that e_l_ll__v0 does not give (DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
     *   from its quantile (and density) by sasfit_sd_stats.h (2026-12-12): mode = Q(argmin q), mean and variance by
     *   quadrature of the quantile function (tails by quadrature of the density)
     */
    sasfit_param par;
    sasfit_sdst_vctx c;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	switch (dist) {
	case DISTRIBUTION_MODE:
	case DISTRIBUTION_MEAN:
	case DISTRIBUTION_VARIANCE:
		break;
	default:
		return e_l_ll__v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &e_l_ll__v0;
	c.param = &par;
	c.amp = 1.0;
	sasfit_sdst_dist_init(&d, &c);
	d.quant = &sasfit_sdst__vQ;
	d.q = &sasfit_sdst__vq;
	d.pdf = &sasfit_sdst__vp;
	d.native = DISTRIBUTION_QUANTILE;
	d.mode_from_q = 1;
	d.tails_from_pdf = 0;   /* the density comes from inverting Q */
	d.lo = 0.0;
	d.hi = GSL_POSINF;
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}

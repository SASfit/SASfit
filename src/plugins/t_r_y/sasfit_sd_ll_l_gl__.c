/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar ll_l_gl___v0(scalar u, sasfit_param * param, int dist);
#include <gsl/gsl_cdf.h>

// define shortcuts for local parameters/variables (2026-12-11)
#define BL2	GSL_MIN(param->p[1],param->p[2])
#define BU2	GSL_MAX(param->p[1],param->p[2])
#define MU2	param->p[4]
#define SG	param->p[5]
#define CC	param->p[6]
#define WW	param->p[7]

/*
 * LL-L{GL}, log-logistic-logistic{generalised lambda} (Aldeni, Lee, Famoye, J. Stat. Distrib. Appl. 4:25 (2017),
 * doi:10.1186/s40488-017-0081-4), T standard log-logistic, R logistic(mu, sigma), lambda2 = -c, lambda4 = -w:
 * F(x) = g/(1+g), g = ((1+e^z)^w - 1)/c, z = (x-mu)/sigma;
 * f(x) = c w e^z (1+e^z)^(w-1)/(sigma (c - 1 + (1+e^z)^w)^2); Q(p) = mu + sigma log((1 + c p/(1-p))^(1/w) - 1).
 * c = w = 1: logistic. Support: all x; the density is set to 0 outside [bl, bu].
 */
static scalar ll_l_gl__log1pexp(scalar z)	// log(1+e^z)
{
	return (z > 30.0) ? z + log1p(exp(-z)) : log1p(exp(z));
}

static int ll_l_gl___check(sasfit_param * param)
{
	SASFIT_CHECK_COND1((SG <= 0.0), param, "sigma(%lg) <= 0",SG);
	SASFIT_CHECK_COND1((CC <= 0.0), param, "c(%lg) <= 0",CC);
	SASFIT_CHECK_COND1((WW <= 0.0), param, "w(%lg) <= 0",WW);
	return 0;
}

static scalar ll_l_gl___logpdf(scalar x, sasfit_param * param)	// log of the normalised density
{
	scalar z = (x-MU2)/SG, L = ll_l_gl__log1pexp(z), G;
	// (c - 1 + (1+e^z)^w) = c (1 + g)
	G = log(CC) + log1p(expm1(WW*L)/CC);
	return log(CC*WW/SG) + z + (WW-1.0)*L - 2.0*G;
}

static scalar ll_l_gl___cdf(scalar x, sasfit_param * param)
{
	scalar z = (x-MU2)/SG, g = expm1(WW*ll_l_gl__log1pexp(z))/CC;
	return g/(1.0+g);
}

static scalar ll_l_gl___quantile(scalar p, sasfit_param * param)
{
	if (p <= 0) return GSL_NEGINF;
	return MU2 + SG*log(expm1(log1p(CC*p/(1.0-p))/WW));
}

scalar sasfit_sd_ll_l_gl__(scalar x, sasfit_param * param)
{
	scalar lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	ll_l_gl___check(param);
	if (param->errStatus) return 0.0;
	if (x<BL2 || x>BU2) return 0;
	lp = ll_l_gl___logpdf(x, param);
	return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
}

scalar sasfit_sd_ll_l_gl___f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	ll_l_gl___check(param);
	if (param->errStatus) return 0.0;
	return N*ll_l_gl___cdf(x, param);
}

static scalar ll_l_gl___v0(scalar u, sasfit_param * param, int dist)
{
    scalar y, LQ, UQ, M, K, lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	ll_l_gl___check(param);
	if (param->errStatus) return 0.0;
	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_QUANTILE;
        case DISTRIBUTION_QUANTILE:
                y = u;
                if (y >= 1) y = 1-sasfit_eps_get_nriq();
                return ll_l_gl___quantile(y, param);
        case DISTRIBUTION_QUANTILE_DENS:
                y = u;
                if (y <= 0 || y >= 1) return GSL_POSINF;
                lp = ll_l_gl___logpdf(ll_l_gl___quantile(y, param), param);
                return exp(-lp);
        case DISTRIBUTION_PROBABILITY:
                lp = ll_l_gl___logpdf(u, param);
                return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
        case DISTRIBUTION_CUMULATIVE:
                return N*ll_l_gl___cdf(u, param);
        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_ll_l_gl___v(0.5,param,DISTRIBUTION_QUANTILE);
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_ll_l_gl___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_ll_l_gl___v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_ll_l_gl___v(0.5,param,DISTRIBUTION_QUANTILE);
                return (LQ+UQ-2*M)/(UQ-LQ);
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_ll_l_gl___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_ll_l_gl___v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_ll_l_gl___v(7./8.,param,DISTRIBUTION_QUANTILE) + sasfit_sd_ll_l_gl___v(3./8.,param,DISTRIBUTION_QUANTILE)
                   - sasfit_sd_ll_l_gl___v(5./8.,param,DISTRIBUTION_QUANTILE) - sasfit_sd_ll_l_gl___v(1./8.,param,DISTRIBUTION_QUANTILE);
                return K/(UQ-LQ);
        case DISTRIBUTION_MODE:
        case DISTRIBUTION_MEAN:
        case DISTRIBUTION_VARIANCE:
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_ll_l_gl___v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that ll_l_gl___v0 does not give (DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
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
		return ll_l_gl___v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &ll_l_gl___v0;
	c.param = &par;
	c.amp = 1.0;
	sasfit_sdst_dist_init(&d, &c);
	d.quant = &sasfit_sdst__vQ;
	d.q = &sasfit_sdst__vq;
	d.pdf = &sasfit_sdst__vp;
	d.native = DISTRIBUTION_QUANTILE;
	d.mode_from_q = 1;
	d.tails_from_pdf = 0;   /* the density comes from inverting Q */
	d.lo = GSL_NEGINF;
	d.hi = GSL_POSINF;
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}

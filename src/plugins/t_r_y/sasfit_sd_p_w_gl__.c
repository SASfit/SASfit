/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar p_w_gl___v0(scalar u, sasfit_param * param, int dist);
#include <gsl/gsl_cdf.h>

// define shortcuts for local parameters/variables (2026-12-11)
#define SS	param->p[1]
#define BE	param->p[2]
#define CC	param->p[3]
#define GA	param->p[4]

/*
 * P-W{GL}, Pareto-Weibull{generalised lambda} (Aldeni, Lee, Famoye, J. Stat. Distrib. Appl. 4:25 (2017),
 * doi:10.1186/s40488-017-0081-4), T Pareto (shape s), R Weibull (shape c, scale gamma), lambda4 = -1,
 * lambda1 lambda2 = -beta:
 * F(x) = 1 - (1 + (exp((x/gamma)^c) - 1)/beta)^(-s), x >= 0;
 * f(x) = s c/(beta gamma) (x/gamma)^(c-1) exp((x/gamma)^c) (1 + (exp((x/gamma)^c) - 1)/beta)^(-s-1);
 * Q(p) = gamma log(1 + beta ((1-p)^(-1/s) - 1))^(1/c). s = beta = 1: Weibull; c = 1: gamma/Gompertz.
 */
static scalar p_w_gl__logterm(scalar y, scalar be)	// log(1 + (e^y - 1)/beta)
{
	if (y > 30.0) return y - log(be) + log1p((be-1.0)*exp(-y));
	return log1p(expm1(y)/be);
}

static int p_w_gl___check(sasfit_param * param)
{
	SASFIT_CHECK_COND1((SS <= 0.0), param, "s(%lg) <= 0",SS);
	SASFIT_CHECK_COND1((BE <= 0.0), param, "beta(%lg) <= 0",BE);
	SASFIT_CHECK_COND1((CC <= 0.0), param, "c(%lg) <= 0",CC);
	SASFIT_CHECK_COND1((GA <= 0.0), param, "gamma(%lg) <= 0",GA);
	return 0;
}

static scalar p_w_gl___logpdf(scalar x, sasfit_param * param)	// log of the normalised density
{
	scalar y;
	if (x < 0) return GSL_NEGINF;
	if (x == 0) return (CC < 1) ? GSL_POSINF : ((CC == 1) ? log(SS/(BE*GA)) : GSL_NEGINF);
	y = pow(x/GA, CC);
	return log(SS*CC/(BE*GA)) + (CC-1.0)*log(x/GA) + y - (SS+1.0)*p_w_gl__logterm(y, BE);
}

static scalar p_w_gl___cdf(scalar x, sasfit_param * param)
{
	if (x <= 0) return 0.0;
	return -expm1(-SS*p_w_gl__logterm(pow(x/GA, CC), BE));
}

static scalar p_w_gl___quantile(scalar p, sasfit_param * param)
{
	if (p <= 0) return 0.0;
	return GA*pow(log1p(BE*expm1(-log1p(-p)/SS)), 1.0/CC);
}

scalar sasfit_sd_p_w_gl__(scalar x, sasfit_param * param)
{
	scalar lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	p_w_gl___check(param);
	if (param->errStatus) return 0.0;
	lp = p_w_gl___logpdf(x, param);
	return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
}

scalar sasfit_sd_p_w_gl___f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	p_w_gl___check(param);
	if (param->errStatus) return 0.0;
	return N*p_w_gl___cdf(x, param);
}

static scalar p_w_gl___v0(scalar u, sasfit_param * param, int dist)
{
    scalar y, LQ, UQ, M, K, lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	p_w_gl___check(param);
	if (param->errStatus) return 0.0;
	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_QUANTILE;
        case DISTRIBUTION_QUANTILE:
                y = u;
                if (y >= 1) y = 1-sasfit_eps_get_nriq();
                return p_w_gl___quantile(y, param);
        case DISTRIBUTION_QUANTILE_DENS:
                y = u;
                if (y <= 0 || y >= 1) return GSL_POSINF;
                lp = p_w_gl___logpdf(p_w_gl___quantile(y, param), param);
                return exp(-lp);
        case DISTRIBUTION_PROBABILITY:
                lp = p_w_gl___logpdf(u, param);
                return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
        case DISTRIBUTION_CUMULATIVE:
                return N*p_w_gl___cdf(u, param);
        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_p_w_gl___v(0.5,param,DISTRIBUTION_QUANTILE);
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_p_w_gl___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_p_w_gl___v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_p_w_gl___v(0.5,param,DISTRIBUTION_QUANTILE);
                return (LQ+UQ-2*M)/(UQ-LQ);
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_p_w_gl___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_p_w_gl___v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_p_w_gl___v(7./8.,param,DISTRIBUTION_QUANTILE) + sasfit_sd_p_w_gl___v(3./8.,param,DISTRIBUTION_QUANTILE)
                   - sasfit_sd_p_w_gl___v(5./8.,param,DISTRIBUTION_QUANTILE) - sasfit_sd_p_w_gl___v(1./8.,param,DISTRIBUTION_QUANTILE);
                return K/(UQ-LQ);
        case DISTRIBUTION_MODE:
        case DISTRIBUTION_MEAN:
        case DISTRIBUTION_VARIANCE:
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_p_w_gl___v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that p_w_gl___v0 does not give (DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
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
		return p_w_gl___v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &p_w_gl___v0;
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

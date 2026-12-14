/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar g_c_e___v0(scalar u, sasfit_param * param, int dist);
#include <gsl/gsl_cdf.h>

// define shortcuts for local parameters/variables (2026-12-11)
#define BL2	GSL_MIN(param->p[1],param->p[2])
#define BU2	GSL_MAX(param->p[1],param->p[2])
#define TH	param->p[4]
#define AL	param->p[5]
#define BE	param->p[6]

/*
 * G-C{E}, gamma-Cauchy{exponential} (Alzaatreh, Lee, Famoye, Ghosh, J. Stat. Distrib. Appl. 3:12 (2016),
 * doi:10.1186/s40488-016-0050-3): F(x) = P(alpha, -log(1-F_C(x))/beta) with the Cauchy CDF
 * F_C(x) = 1/2 + atan(x/theta)/pi (1 - F_C = atan2(theta, x)/pi) and the regularised incomplete gamma function P;
 * f(x) = f_C(x) t^(alpha-1) S^(1/beta-1)/(Gamma(alpha) beta^alpha), t = -log S, S = 1-F_C(x);
 * Q(p) = theta cot(pi exp(-beta P^-1(alpha, p))). Support: all x; the density is set to 0 outside [bl, bu].
 */

static int g_c_e___check(sasfit_param * param)
{
	SASFIT_CHECK_COND1((TH <= 0.0), param, "theta(%lg) <= 0",TH);
	SASFIT_CHECK_COND1((AL <= 0.0), param, "alpha(%lg) <= 0",AL);
	SASFIT_CHECK_COND1((BE <= 0.0), param, "beta(%lg) <= 0",BE);
	return 0;
}

static scalar g_c_e___logpdf(scalar x, sasfit_param * param)	// log of the normalised density
{
	scalar Sv = atan2(TH, x)/M_PI, t = -log(Sv);
	return -log(M_PI*TH*(1.0+gsl_pow_2(x/TH))) + (AL-1.0)*log(t) + (1.0/BE-1.0)*log(Sv)
	       - gsl_sf_lngamma(AL) - AL*log(BE);
}

static scalar g_c_e___cdf(scalar x, sasfit_param * param)
{
	scalar Sv = atan2(TH, x)/M_PI;
	return gsl_sf_gamma_inc_P(AL, -log(Sv)/BE);
}

static scalar g_c_e___quantile(scalar p, sasfit_param * param)
{
	if (p <= 0) return GSL_NEGINF;
	return TH/tan(M_PI*exp(-gsl_cdf_gamma_Pinv(p, AL, BE)));
}

scalar sasfit_sd_g_c_e__(scalar x, sasfit_param * param)
{
	scalar lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	g_c_e___check(param);
	if (param->errStatus) return 0.0;
	if (x<BL2 || x>BU2) return 0;
	lp = g_c_e___logpdf(x, param);
	return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
}

scalar sasfit_sd_g_c_e___f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	g_c_e___check(param);
	if (param->errStatus) return 0.0;
	return N*g_c_e___cdf(x, param);
}

static scalar g_c_e___v0(scalar u, sasfit_param * param, int dist)
{
    scalar y, LQ, UQ, M, K, lp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	g_c_e___check(param);
	if (param->errStatus) return 0.0;
	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_QUANTILE;
        case DISTRIBUTION_QUANTILE:
                y = u;
                if (y >= 1) y = 1-sasfit_eps_get_nriq();
                return g_c_e___quantile(y, param);
        case DISTRIBUTION_QUANTILE_DENS:
                y = u;
                if (y <= 0 || y >= 1) return GSL_POSINF;
                lp = g_c_e___logpdf(g_c_e___quantile(y, param), param);
                return exp(-lp);
        case DISTRIBUTION_PROBABILITY:
                lp = g_c_e___logpdf(u, param);
                return (gsl_finite(lp)) ? N*exp(lp) : 0.0;
        case DISTRIBUTION_CUMULATIVE:
                return N*g_c_e___cdf(u, param);
        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_g_c_e___v(0.5,param,DISTRIBUTION_QUANTILE);
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_g_c_e___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_g_c_e___v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_g_c_e___v(0.5,param,DISTRIBUTION_QUANTILE);
                return (LQ+UQ-2*M)/(UQ-LQ);
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_g_c_e___v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_g_c_e___v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_g_c_e___v(7./8.,param,DISTRIBUTION_QUANTILE) + sasfit_sd_g_c_e___v(3./8.,param,DISTRIBUTION_QUANTILE)
                   - sasfit_sd_g_c_e___v(5./8.,param,DISTRIBUTION_QUANTILE) - sasfit_sd_g_c_e___v(1./8.,param,DISTRIBUTION_QUANTILE);
                return K/(UQ-LQ);
        case DISTRIBUTION_MODE:
        case DISTRIBUTION_MEAN:
        case DISTRIBUTION_VARIANCE:
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_g_c_e___v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that g_c_e___v0 does not give (DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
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
		return g_c_e___v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &g_c_e___v0;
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
	d.kmax = GSL_MIN(fabs(param->p[5]), 1.0 / fabs(param->p[6]));   /* power-law tails: E[X^k] exists for k < min(alpha, 1/beta) */
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}

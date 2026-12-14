/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar metalog_log_clipped_v0(scalar u, sasfit_param * param, int dist);

// define shortcuts for local parameters/variables

scalar sasfit_sd_metalog_log_clipped(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND2((BL == BU), param, "bl(%lg) == bu(%lf)",BL, BU); // modify condition to your needs

	// insert your code here
	if (x<=BL||x>=BU) return 0;
	if (gsl_finite(pow(x,-ALPHA))) {
        return sasfit_sd_metalog_log_clipped_v(x,param, DISTRIBUTION_PROBABILITY)*pow(x,-ALPHA);
    } else {
        return 0;
    }
}

scalar sasfit_sd_metalog_log_clipped_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

static scalar metalog_log_clipped_v0(scalar u, sasfit_param * param, int dist)
{
    scalar Qy,qy,px,Fx,x,y,v, LQ, UQ, IQR, M,K, p0tmp;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
		// insert your code here
		// case 0: quantile distribution function Q(y)=x
		// case 1: quantile density distribution function q(y)=dQ(y)/dy = 1/p(y)
		// case 2: probability distribution function p(x)
		// case 3: cumulative distribution function F(x)=y
		// case 4: mode
		// case 5: mean
		// case 5: variance
		// case 6: median
		// case 7: skewness
		// case 8: excess kurtosis

	switch (dist) {
        case DISTRIBUTION_QUANTILE:
                y = u;
                Qy =  MLog(10, y, &param->p[4], 10, BL, param);
                return Qy;
        case DISTRIBUTION_QUANTILE_DENS:
                y = u;
                qy =  mLog(10, y, &param->p[4], 10, param);
                // mk/mLog/mLogit return the density f(Q(y)) = 1/q(y); before 2026-11-24 it was returned here
                // and its reciprocal (= q(y)) was used as the probability density
                if (!(qy > 0) || !gsl_finite(qy) || qy >= GSL_DBL_MAX) return GSL_POSINF;
                return 1.0/qy;
        case DISTRIBUTION_PROBABILITY:
                x = u;
                p0tmp=N;
                N = 1;
                y = sasfit_invert_func_v(x,&sasfit_sd_metalog_log_clipped_v,DISTRIBUTION_QUANTILE,0,1, param);
                px = 1.0/sasfit_sd_metalog_log_clipped_v(y,param,DISTRIBUTION_QUANTILE_DENS);
                N = p0tmp;
                return N*px;
        case DISTRIBUTION_CUMULATIVE:
                x = u;
                p0tmp=N;
                N = 1;
                y = sasfit_invert_func_v(x,&sasfit_sd_metalog_log_clipped_v,DISTRIBUTION_QUANTILE,0,1, param);
                Fx = y;
                N = p0tmp;
                return N*Fx;

        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_metalog_log_clipped_v(0.5,param,DISTRIBUTION_QUANTILE);
                break;
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_metalog_log_clipped_v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_metalog_log_clipped_v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_metalog_log_clipped_v(0.5,param,DISTRIBUTION_QUANTILE);
                IQR = UQ - LQ;
                return (LQ+UQ-2*M)/IQR;
                break;
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_metalog_log_clipped_v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_metalog_log_clipped_v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_metalog_log_clipped_v(7./8.,param,DISTRIBUTION_QUANTILE);
                K  = K+sasfit_sd_metalog_log_clipped_v(3./8.,param,DISTRIBUTION_QUANTILE);
                K  = K-sasfit_sd_metalog_log_clipped_v(5./8.,param,DISTRIBUTION_QUANTILE);
                K  = K-sasfit_sd_metalog_log_clipped_v(1./8.,param,DISTRIBUTION_QUANTILE);
                IQR = UQ - LQ;
                return K/IQR;
                break;

        case DISTRIBUTION_MODE:

        case DISTRIBUTION_MEAN:

        case DISTRIBUTION_VARIANCE:

        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0;
}

scalar sasfit_sd_metalog_log_clipped_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that metalog_log_clipped_v0 does not give (DISTRIBUTION_TYPE, DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
     *   from its quantile (and density) by sasfit_sd_stats.h (2026-12-12): mode = Q(argmin q), mean and variance by
     *   quadrature of the quantile function (tails by quadrature of the density)
     */
    sasfit_param par;
    sasfit_sdst_vctx c;
    sasfit_sdst_dist d;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	switch (dist) {
	case DISTRIBUTION_TYPE:
	case DISTRIBUTION_MODE:
	case DISTRIBUTION_MEAN:
	case DISTRIBUTION_VARIANCE:
		break;
	default:
		return metalog_log_clipped_v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &metalog_log_clipped_v0;
	c.param = &par;
	c.amp = 1.0;
	sasfit_sdst_dist_init(&d, &c);
	d.quant = &sasfit_sdst__vQ;
	d.q = &sasfit_sdst__vq;
	d.pdf = &sasfit_sdst__vp;
	d.native = DISTRIBUTION_QUANTILE;
	d.mode_from_q = 1;
	d.tails_from_pdf = 0;   /* the density comes from inverting Q */
	d.lo = GSL_MIN(param->p[1], param->p[2]);
	d.hi = GSL_POSINF;
	return sasfit_sdst_stat(&d, u, dist, param->p[0]);
}


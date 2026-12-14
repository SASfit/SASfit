/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

static scalar w_l_e__v0(scalar u, sasfit_param * param, int dist);

// define shortcuts for local parameters/variables

scalar sasfit_sd_w_l_e_(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((THETA < 0.0), param, "theta(%lg) < 0",THETA); // modify condition to your needs
	SASFIT_CHECK_COND1((ALPHA < 0.0), param, "alpha(%lg) < 0",ALPHA); // modify condition to your needs
	SASFIT_CHECK_COND1((BETA < 0.0), param, "beta(%lg) < 0",BETA); // modify condition to your needs

	// insert your code here

	if (x<BL || x>BU) return 0;
	return sasfit_sd_w_l_e__v(x,param,DISTRIBUTION_PROBABILITY);
}

scalar sasfit_sd_w_l_e__f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return sasfit_sd_w_l_e__v(x,param,DISTRIBUTION_CUMULATIVE);;
}

static scalar w_l_e__v0(scalar u, sasfit_param * param, int dist)
{
    scalar tmp,x,y,LQ, UQ, IQR, M,K;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here

	// case 0: quantile distribution function
	// case 1: not yet defined (mode?, median?, ....)
	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_QUANTILE;
        case DISTRIBUTION_QUANTILE:
                y=u;
                if (y<=0) return 0;
                if (y>=1) y = 1-sasfit_eps_get_nriq();
                return -(1+THETA)/THETA-1/THETA*gsl_sf_lambert_Wm1(-(THETA+1)*exp(-((THETA+1)+pow(-log(1-y),1/ALPHA)/BETA)));
                break;
        case DISTRIBUTION_QUANTILE_DENS:
                y=u;
                if (y<=0) return 0;
                if (y>=1) return gsl_posinf();
                return -1/THETA*(pow(-log(1 - y),-1 + 1/ALPHA)*
                        gsl_sf_lambert_Wm1(-((1 + THETA)/
                        exp((BETA + BETA*THETA + pow(-log(1 - y),1/ALPHA))/BETA))) )/
                        (ALPHA*BETA*(-1 + y)*
                        (1 + gsl_sf_lambert_Wm1(-((1 + THETA)/
                        exp((BETA + BETA*THETA +
                        pow(-log(1 - y),
                        1/ALPHA))/BETA)))));
                break;
        case DISTRIBUTION_PROBABILITY:
                x = u;
                if (x<0) return 0.0;
                tmp = BETA*(THETA*x-log1p(THETA*x/(THETA+1))); // 2026-11-28: -log(1-F_Lindley) without cancellation (was -BETA*log(1-Lindley_F_R(x,THETA)))
                return N*ALPHA*BETA*THETA*THETA*(1+x)/(1+THETA+THETA*x)
                        *pow(tmp,ALPHA-1)*exp(-pow(tmp,ALPHA));
                break;
        case DISTRIBUTION_CUMULATIVE:
                x = u;
                if (x<0) return 0.0;
                tmp = BETA*(THETA*x-log1p(THETA*x/(THETA+1))); // 2026-11-28: -log(1-F_Lindley) without cancellation (was -BETA*log(1-Lindley_F_R(x,THETA)))
                return N*(1-exp(-pow(tmp,ALPHA)));
                break;
        case DISTRIBUTION_MEDIAN:
                return sasfit_sd_w_l_e__v(0.5,param,DISTRIBUTION_QUANTILE);
                break;
        case DISTRIBUTION_SKEWNESS:
                LQ = sasfit_sd_w_l_e__v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_w_l_e__v(0.75,param,DISTRIBUTION_QUANTILE);
                M  = sasfit_sd_w_l_e__v(0.5,param,DISTRIBUTION_QUANTILE);
                IQR = UQ - LQ;
                return (LQ+UQ-2*M)/IQR;
                break;
        case DISTRIBUTION_EXCESS_KURTOSIS:
                LQ = sasfit_sd_w_l_e__v(0.25,param,DISTRIBUTION_QUANTILE);
                UQ = sasfit_sd_w_l_e__v(0.75,param,DISTRIBUTION_QUANTILE);
                K  = sasfit_sd_w_l_e__v(7./8.,param,DISTRIBUTION_QUANTILE);
                K  = K+sasfit_sd_w_l_e__v(3./8.,param,DISTRIBUTION_QUANTILE);
                K  = K-sasfit_sd_w_l_e__v(5./8.,param,DISTRIBUTION_QUANTILE);
                K  = K-sasfit_sd_w_l_e__v(1./8.,param,DISTRIBUTION_QUANTILE);
                IQR = UQ - LQ;
                return K/IQR;
                break;
        case DISTRIBUTION_MODE:
        case DISTRIBUTION_MEAN:
        case DISTRIBUTION_VARIANCE:
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_w_l_e__v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   the selectors that w_l_e__v0 does not give (DISTRIBUTION_MODE, DISTRIBUTION_MEAN, DISTRIBUTION_VARIANCE) are computed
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
		return w_l_e__v0(u, param, dist);
	}
	par = *param;
	par.p[0] = 1.0;   /* N = 1: PROBABILITY is the normalised density */
	c.v = &w_l_e__v0;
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


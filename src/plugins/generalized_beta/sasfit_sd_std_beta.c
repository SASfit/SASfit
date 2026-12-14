/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <gsl/gsl_cdf.h>

static scalar std_beta_stat(scalar u, sasfit_param * param, int dist);

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define BL	GSL_MIN(param->p[1],param->p[2])
#define BU	GSL_MAX(param->p[1],param->p[2])
#define ALPHA	param->p[3]
#define P	fabs(param->p[4])
#define Q	fabs(param->p[5])


scalar sasfit_sd_std_beta(scalar x, sasfit_param * param)
{
    /*
     *   THIS IS THE PROBABILITY DISTRIBUTION FUNCTION
     */
    scalar powx; // was int: pow(x,alpha) was truncated to an integer (2026-11-24)
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "x(%lg) < 0",x);
	SASFIT_CHECK_COND1((BL < 0.0), param, "bl(%lg) < 0",BL); // modify condition to your needs
	SASFIT_CHECK_COND1((BU <= 0.0), param, "bu(%lg) <= 0",BU); // modify condition to your needs
	SASFIT_CHECK_COND1((P <= 0.0), param, "p(%lg) <= 0",P); // modify condition to your needs
	SASFIT_CHECK_COND1((Q <= 0.0), param, "q(%lg) <= 0",Q); // modify condition to your needs
    powx = (x==0) ? 0 : pow(x,ALPHA);
    return N*powx*std_beta_stat(x,param,DISTRIBUTION_PROBABILITY);
}

scalar sasfit_sd_std_beta_f(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return N*std_beta_stat(x,param,DISTRIBUTION_CUMULATIVE);
}

static scalar std_beta_stat(scalar u, sasfit_param * param, int dist)
{
    scalar x,y,z,za,zb, LQ, UQ, IQR, M,K;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
		// case 0: quantile distribution function Q(y)=x
		// case 1: quantile density distribution function q(y)=dQ(y)/dy = 1/p(y)
		// case 2: probability distribution function p(x)
		// case 3: cumulative distribution function F(x)=y
		// case 4: mode
		// case 5: mean
		// case 6: variance
		// case 7: median
		// case 8: skewness
		// case 9: excess kurtosis

	switch (dist) {
	    case DISTRIBUTION_TYPE: return DISTRIBUTION_PROBABILITY;
        case DISTRIBUTION_PROBABILITY:
            x=u;
	    	if ((x<=BL) || (x>=BU)) return 0;
            z = (x-BL)/(BU-BL);
            za = pow(z,P-1.);
            zb = pow(1.-z,Q-1.);
            return za*zb/(BU-BL)/gsl_sf_beta(P,Q);
            break;
        case DISTRIBUTION_CUMULATIVE:
            x=u; // x was not set (2026-11-24)
            if (x<=BL) return 0;
            if (x>=BU) return 1;
            z = (x-BL)/(BU-BL);
            return gsl_sf_beta_inc(P,Q,z);
            break;
        case DISTRIBUTION_VARIANCE:
            return P*Q/(gsl_pow_2(P+Q)*(P+Q+1))*gsl_pow_2(BU-BL);
        case DISTRIBUTION_MODE:
            // end point where the density diverges or is maximal there; undefined (nan) for p,q <= 1 (2026-11-24)
            if (P<=1 && Q>1) return BL;
            if (P>1 && Q<=1) return BU;
            if (P<=1 && Q<=1) return GSL_NAN;
            return BL+(BU-BL)*(P-1)/(P+Q-2);
            break;
        case DISTRIBUTION_QUANTILE:
            y=u;
            // was a fall-through into MEDIAN, which called QUANTILE again: endless recursion (2026-11-24)
            if (y<=0) return BL;
            if (y>=1) return BU;
            return BL+(BU-BL)*gsl_cdf_beta_Pinv(y,P,Q);
            break;
         case DISTRIBUTION_MEDIAN:
            return std_beta_stat(0.5,param,DISTRIBUTION_QUANTILE);
            break;
        case DISTRIBUTION_SKEWNESS:
            LQ = std_beta_stat(0.25,param,DISTRIBUTION_QUANTILE);
            UQ = std_beta_stat(0.75,param,DISTRIBUTION_QUANTILE);
            M  = std_beta_stat(0.5,param,DISTRIBUTION_QUANTILE);
            IQR = UQ - LQ;
            return (LQ+UQ-2*M)/IQR;
            break;
        case DISTRIBUTION_EXCESS_KURTOSIS:
            LQ = std_beta_stat(0.25,param,DISTRIBUTION_QUANTILE);
            UQ = std_beta_stat(0.75,param,DISTRIBUTION_QUANTILE);
            K  = std_beta_stat(7./8.,param,DISTRIBUTION_QUANTILE);
            K  = K+std_beta_stat(3./8.,param,DISTRIBUTION_QUANTILE);
            K  = K-std_beta_stat(5./8.,param,DISTRIBUTION_QUANTILE);
            K  = K-std_beta_stat(1./8.,param,DISTRIBUTION_QUANTILE);
            IQR = UQ - LQ;
            return K/IQR;
            break;
        case DISTRIBUTION_QUANTILE_DENS:
            y=u;
            // quantile density 1/p(Q(y)) and mean were missing (2026-11-24)
            return 1.0/std_beta_stat(std_beta_stat(y,param,DISTRIBUTION_QUANTILE),param,DISTRIBUTION_PROBABILITY);
            break;
        case DISTRIBUTION_MEAN:
            return BL+(BU-BL)*P/(P+Q);
            break;
        default: sasfit_err("parameter distr=%d not defined",dist);
    }
    return 0.0;
}

scalar sasfit_sd_std_beta_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist): as std_beta_stat, but PROBABILITY and CUMULATIVE are
     *   N p(x) and N F(x) like for the other size distributions (2026-12-12; before without N)
     */
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	if (dist == DISTRIBUTION_PROBABILITY || dist == DISTRIBUTION_CUMULATIVE) return N*std_beta_stat(u, param, dist);
	return std_beta_stat(u, param, dist);
}

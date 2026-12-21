/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <string.h>

// define shortcuts for local parameters/variables
#define RG	param->p[0]
#define FP	param->p[1]
#define ALPHA	param->p[2]
#define BETA	param->p[3]
#define GAMMA	param->p[4]
#define DELTA	param->p[5]
#define I0  param->p[6]
#define THETA0_DEG	param->p[7]
#define THETA0	(param->p[7]*M_PI/180)
#define PSI_DEG	param->p[8]
#define DELTA_THETA0DEG  param->p[9]
#define DELTA_THETA0    (param->p[9]*M_PI/180.)
#define Q   param->p[MAXPAR-1]
#define PSI	param->p[MAXPAR-2]
#define BB  param->p[MAXPAR-3]
#define CC  param->p[MAXPAR-4]

scalar r2expQRn2(scalar x,void *pam){
	sasfit_param * param;
	param = (sasfit_param *) pam;
	scalar mu,cscale;
	mu = fabs(x);

    cscale = sqrt(BB/(CC + 2*BB*FP - 2*CC*FP));

	if (mu<=FP) {
        return BB*mu*cscale;
	} else if (mu>=1-FP) {
	    return (CC - 2*CC*FP + BB*(-1 + 2*FP + mu))*cscale;
    } else {
	    return (BB*FP + CC*(-FP + mu))*cscale;
	}

}

scalar gsl_r2expQRn2(scalar x,sasfit_param * param){
    scalar t,t1;

    t=r2expQRn2(x,param);
    t1=r2expQRn2(1,param);

	return 2*(1-x)*exp(-2*gsl_pow_2(Q*RG)*t*(t1-t));
}

int rshearflow2_kernel_cub(unsigned ndim, const double *x, void *pam,
      unsigned fdim, double *fval)
{
	sasfit_param * param;
	param = (sasfit_param *) pam;

	if ((ndim < 1) || (fdim < 1)) {
		sasfit_out("false dimensions fdim:%d ndim:%d\n",fdim,ndim);
		return 1;
	}
	if (ndim==2) {
        BB= gsl_pow_2(ALPHA*cos(x[1]+THETA0-PSI))+gsl_pow_2(BETA *sin(x[1]+THETA0-PSI));
        CC= gsl_pow_2(GAMMA*cos(x[1]+THETA0-PSI))+gsl_pow_2(DELTA*sin(x[1]+THETA0-PSI));
	} else {
        BB= gsl_pow_2(ALPHA*cos(THETA0-PSI))+gsl_pow_2(BETA *sin(THETA0-PSI));
        CC= gsl_pow_2(GAMMA*cos(THETA0-PSI))+gsl_pow_2(DELTA*sin(THETA0-PSI));
	}

	fval[0]=gsl_r2expQRn2(x[0],param);
	return 0;
}

scalar rshearflow2_kernel_sasfit_cubature(const double *x, size_t ndim, void *pam) {
    scalar fval;
    int ierr;
    ierr = rshearflow2_kernel_cub(ndim, x, pam,1,&fval);
    return fval;
}


scalar sasfit_ff_ring_under_shearflow2(scalar q, sasfit_param * param)
{	scalar *aw, res,err,sum;
    scalar cubxmin[2], cubxmax[2], fval[1], ferr[1];
    int intstrategy, lenaw=4000, ierr;
	sasfit_param sub, *caller_param;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RG < 0.0), param, "Rg(%lg) < 0",RG); // modify condition to your needs
	// the path t(x) has kinks at x = f and 1-f: f > 1/2 is not defined
	SASFIT_CHECK_COND1((FP < 0.0 || FP > 0.5), param, "f(%lg) not in [0, 1/2]",FP);
	// insert your code here

	// the scratch values (Q, PSI, ...) live in a local copy of the parameters (before 2026-12-19 they were written
	// into p[MAXPAR-k] of the caller: not reentrant)
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	caller_param = param;
	param = &sub;
	PSI = sasfit_param_override_get_psi(PSI_DEG * M_PI/180.);
	Q = q;

	cubxmin[0]=0;
	cubxmax[0]=1;
	cubxmin[1]=-DELTA_THETA0/2.;
	cubxmax[1]= DELTA_THETA0/2.;

    if (DELTA_THETA0 == 0) {
        ierr  = sasfit_cubature(1,cubxmin,cubxmax,rshearflow2_kernel_sasfit_cubature,param,sasfit_eps_get_nriq(), &sum,&err);
        // no average for Delta_theta_0 = 0 (was divided by DELTA_THETA0 = 0)
    } else {
        ierr  = sasfit_cubature(2,cubxmin,cubxmax,rshearflow2_kernel_sasfit_cubature,param,sasfit_eps_get_nriq(), &sum,&err);
        sum = sum/DELTA_THETA0;  // mean over the sector (the integral was not divided by its width)
    }

	if (sub.errStatus) {
		sasfit_param_set_err(caller_param, "%s", sub.errStr);
		return 0.0;
	}
    return I0*sum;
}

scalar sasfit_ff_ring_under_shearflow2_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_ring_under_shearflow2_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

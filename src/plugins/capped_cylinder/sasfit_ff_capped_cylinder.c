/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <gsl/gsl_integration.h>
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define R	    param->p[0]
#define SIGMA_R param->p[1]
#define H	    param->p[2]
#define SIGMA_H param->p[3]
#define L	    param->p[4]
#define SIGMA_L param->p[5]
#define ETA	    param->p[6]

#define Q       param->p[MAXPAR-1]
#define RCAP    param->p[MAXPAR-2]
#define P       param->p[MAXPAR-3]
#define ALPHA   param->p[MAXPAR-4]
#define RR      param->p[MAXPAR-5]
#define LL      param->p[MAXPAR-6]

scalar AcaptQ0(scalar t, sasfit_param *param) {
    return (1-t*t)/2;
}

scalar Acapt(scalar t, sasfit_param *param) {
    return cos(Q*cos(ALPHA)*(RCAP*t+H+LL/2.))*(1-t*t)*sasfit_jinc(Q*RCAP*sin(ALPHA)*sqrt(1-t*t));
}

scalar Acapped(const double *x, sasfit_param *param) {
    scalar Acyl, Acap, Vcyl;
    Vcyl=M_PI*RR*RR*LL;
    if (Vcyl==0 && RCAP==0) return 0.0;
    Acyl=Vcyl*gsl_sf_bessel_j0(Q*LL/2.*cos(ALPHA))*2*sasfit_jinc(Q*RR*sin(ALPHA));
    if (RCAP==0) {
        Acap = 0;
    } else if (-H/RCAP==1) {
        Acap = 0;
    } else {
        Acap=4*M_PI*RCAP*RCAP*RCAP*sasfit_integrate(-H/RCAP,1,&Acapt,param);
    }
    return gsl_pow_int(ETA*(Acyl+Acap),lround(P))*sin(ALPHA);
}

scalar Acap_cubature(const double *x, size_t ndim,  void *pam) {
    scalar LNR, LNL;
	sasfit_param subParam;
	sasfit_init_param( &subParam );
	sasfit_param *param;
	param = (sasfit_param *) pam;

    ALPHA=x[0];

	subParam.p[0] = 1.0;
	subParam.p[1] = SIGMA_R;
	subParam.p[2] = 1.0;
	subParam.p[3] = 1.0;
	RR=R*x[1];
	LNR = sasfit_sd_LogNorm(x[1], &subParam);

	subParam.p[0] = 1.0;
	subParam.p[1] = SIGMA_L;
	subParam.p[2] = 1.0;
	subParam.p[3] = 1.0;
	LL=L*x[2];
	LNL = sasfit_sd_LogNorm(x[2], &subParam);

	return LNR*LNL*Acapped(x,param);
}

// 2026-12-23: the averages over the log-normal distributions of R and L (median R, L; widths sigma_R, sigma_L) by
// 48-point Gauss-Hermite quadrature in ln R and ln L and the orientation and cap integrals by Gauss-Legendre (as the
// Python port, opo.py). Before, sasfit_cubature integrated over find_LogNorm_int_range (99.9 % ranges, very slow).
// As before, the caps have the radius hypot(h, R) of the nominal R and only the cylinder radius is distributed.
static scalar capped_cylinder_avg(scalar q, sasfit_param *param, int power)
{
	const int n = 48;
	gsl_integration_fixed_workspace *gh;
	gsl_integration_glfixed_table *ta, *tt;
	const double *z, *wz;
	scalar Rc, t0, nuRmax, nuLmax, sum, al, wa, ca, sa, t, wt, lj, ri, Acap, Acyl, A, wl, sR, sL;
	scalar nuR[48], wR[48], nuL[48], wL[48];
	int i, j, k, m, na, nt;

	sR = fabs(SIGMA_R); sL = fabs(SIGMA_L);
	gh = gsl_integration_fixed_alloc(gsl_integration_fixed_hermite, n, 0.0, 0.5, 0.0, 0.0);	// weight exp(-z^2/2)
	z = gsl_integration_fixed_nodes(gh);
	wz = gsl_integration_fixed_weights(gh);
	nuRmax = nuLmax = 0;
	for (i = 0; i < n; i++) {
		nuR[i] = exp(sR*z[i]); wR[i] = wz[i]/sqrt(2.0*M_PI); nuRmax = GSL_MAX(nuRmax, nuR[i]);
		nuL[i] = exp(sL*z[i]); wL[i] = wz[i]/sqrt(2.0*M_PI); nuLmax = GSL_MAX(nuLmax, nuL[i]);
	}
	gsl_integration_fixed_free(gh);

	Rc = gsl_hypot(H, R);
	na = (int) GSL_MIN(400.0, 40.0 + 1.5*q*(R*nuRmax + L*nuLmax + 2.0*Rc));
	nt = (int) GSL_MIN(400.0, 30.0 + q*Rc);
	ta = gsl_integration_glfixed_table_alloc(na);
	tt = gsl_integration_glfixed_table_alloc(nt);
	t0 = (Rc == 0) ? 1.0 : -H/Rc;
	sum = 0;
	for (k = 0; k < na; k++) {
		gsl_integration_glfixed_point(0.0, M_PI_2, k, &al, &wa, ta);
		ca = cos(al); sa = sin(al);
		for (j = 0; j < n; j++) {
			lj = L*nuL[j];
			Acap = 0;
			if (Rc != 0 && t0 != 1.0) {
				for (m = 0; m < nt; m++) {
					gsl_integration_glfixed_point(t0, 1.0, m, &t, &wt, tt);
					Acap += wt*cos(q*ca*(Rc*t + H + lj/2.0))*(1.0 - t*t)
					        *sasfit_jinc(q*Rc*sa*sqrt(GSL_MAX(1.0 - t*t, 0.0)));
				}
				Acap *= 4.0*M_PI*Rc*Rc*Rc;
			}
			wl = wL[j]*wa*sa;
			for (i = 0; i < n; i++) {
				ri = R*nuR[i];
				Acyl = M_PI*ri*ri*lj*gsl_sf_bessel_j0(q*lj/2.0*ca)*2.0*sasfit_jinc(q*ri*sa);
				A = ETA*(Acyl + Acap);
				sum += wR[i]*wl*((power == 1) ? A : A*A);
			}
		}
	}
	gsl_integration_glfixed_table_free(ta);
	gsl_integration_glfixed_table_free(tt);
	return sum;
}

scalar sasfit_ff_capped_cylinder(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "r(%lg) < 0",R);                     // modify condition to your needs
	SASFIT_CHECK_COND1((SIGMA_R <= 0.0), param, "sigma_r(%lg) <= 0",SIGMA_R); // modify condition to your needs
	SASFIT_CHECK_COND1((L < 0.0), param, "L(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((SIGMA_L <= 0.0), param, "sigma_L(%lg) <= 0",SIGMA_L); // modify condition to your needs

	return capped_cylinder_avg(q, param, 2);
}

scalar sasfit_ff_capped_cylinder_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "r(%lg) < 0",R); // modify condition to your needs
	SASFIT_CHECK_COND1((L < 0.0), param, "L(%lg) < 0",L); // modify condition to your needs

	return capped_cylinder_avg(q, param, 1);
}

scalar sasfit_ff_capped_cylinder_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return M_PI*R*R*L+4*M_PI*gsl_pow_3(RCAP)*(1./3.-gsl_pow_3(H/RCAP)/6.+H/RCAP/2.);
}


/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <gsl/gsl_integration.h>

scalar gy1(scalar r, sasfit_param *param) {
    scalar r_xi;
    r_xi = r/XI;
    if (r==0) return 1;
    if (fabs(r_xi) > 300) {
        return exp(-gsl_sf_lncosh(r_xi))*gsl_sf_bessel_j0(2*M_PI*r/DD);
    }
    return 1.0/cosh(r_xi)*gsl_sf_bessel_j0(2*M_PI*r/DD);
}

scalar gy2(scalar r, sasfit_param *param) {
    if (r==0) return 1;
    return (exp(-r/XI) - RM/XI*exp(-r/RM))/(1 - RM/XI)*gsl_sf_bessel_j0(2*M_PI*r/DD);
}

scalar gy3(scalar r, sasfit_param *param) {
    scalar a;
    a=XI/RM;
    if (r==0) return 1;
    return a*(a + 1)/gsl_pow_2(a - 1)* (exp(-r/XI) + exp(-a*r/XI)/a -
                                        4*XI/(r*(a*a - 1))*
                                           (exp(-r/XI) - exp(-a*r/XI)))
                            *gsl_sf_bessel_j0(2*M_PI*r/DD);
}

static scalar gy4_raw(scalar r, sasfit_param *param) {
    scalar a2, b2, c2,c4, abc;
    a2=AA*AA;
    b2=BB*BB;
    c2=CC*CC;
    c4=c2*c2;
    abc = a2+c2-b2;
//    return 1./abc*(abc*gsl_sf_bessel_j0(AA*r)*exp(-BB*r)+2*BB/r*(exp(-CC*r)-exp(-BB*r)*cos(AA*r)));
    return 4*BB*CC*gsl_pow_2(a2+gsl_pow_2(BB+CC))/((BB+CC)*r)*
            (exp(-CC*r)*((a2-b2+c2)/gsl_pow_2(4*a2*b2+gsl_pow_2(a2-b2+c2))
                         +r/(4*CC*(gsl_pow_2(a2+b2)+2*(a2-b2)*c2+c4))
                        ) +
             exp(-BB*r)/(AA*BB)*( (-8*a2*b2+gsl_pow_2(a2+b2)+2*(a2-b2)*c2+c4)/(4*gsl_pow_2(4*a2*b2+gsl_pow_2(a2-b2+c2)))
                                 *sin(AA*r)-(AA*BB*(a2-b2+c2))/(gsl_pow_2(4*a2*b2+gsl_pow_2(a2-b2+c2)))*cos(AA*r)
                                 )
             );
}

// gy4 normalised to 1 at r = 0 (2026-11-23): the expression above tends to a finite value != 1 for r -> 0
// (about 2.7 for d = 50, xi = 10, rc = 2), so it was clipped to 1 over a finite range; below r0 it loses digits
scalar gy4(scalar r, sasfit_param *param) {
    scalar r0;
    r0 = 1e-6*GSL_MIN(DD, GSL_MIN(XI, RM));
    if (r <= r0) return 1;
    return gy4_raw(r, param)/gy4_raw(r0, param);
}

scalar gy5(scalar r, sasfit_param *param) {
    scalar a2, b2, c2,c4, abc;
    a2=AA*AA;
    b2=BB*BB;
    c2=CC*CC;
    c4=c2*c2;
    abc = a2+c2-b2;
    if (r==0.0) return 1;
    return 1./(a2+gsl_pow_2(CC-BB))*(abc*gsl_sf_bessel_j0(AA*r)*exp(-BB*r)+2*BB/r*(exp(-CC*r)-exp(-BB*r)*cos(AA*r)));
}

scalar C11kernel(scalar x, sasfit_param *param) {
    return exp(-gsl_pow_2(ALPHA)/(1+sin(x)));
}

// two cuts, phase |y| < alpha (2026-11-23): difference of the two exponentials (was the sum)
scalar C11_twocut_kernel(scalar x, sasfit_param *param) {
    scalar s, k;
    s = sin(x);
    if (1+s <= 0) return (1-s > 0) ? -exp(-gsl_pow_2(ALPHA)/(1-s)) : 0;
    if (1-s <= 0) return exp(-gsl_pow_2(ALPHA)/(1+s));
    // e^{-a/(1+s)} - e^{-a/(1-s)} without cancellation for small s
    k = -exp(-gsl_pow_2(ALPHA)/(1+s))*expm1(-2*gsl_pow_2(ALPHA)*s/((1-s)*(1+s)));
    return k;
}

// normalised correlation function gamma(r) (gamma(0) = 1, gamma(inf) = 0) of level-cut Gaussian fields (2026-11-23):
//   one cut,  phase y > alpha, alpha = sqrt(2) erfinv(1-2 phi):  X = 1/(2 pi) int_0^asin g exp(-alpha^2/(1+sin t)) dt
//   two cuts, phase |y| < alpha, alpha = sqrt(2) erfinv(phi):    X = 1/pi int_0^asin g [exp(-a^2/(1+sin t)) - exp(-a^2/(1-sin t))] dt
//   intersection of two independent two-cut fields with phi_s = sqrt(phi): X = 2 phi_s^2 X_s + X_s^2
//   gamma = X/(phi(1-phi))   (int_0^pi/2 gives phi(1-phi) in both cases)
// Was: (C11^n/(2 pi) - phi^2)/(phi(1-phi)) for all three, and abs() (integer) instead of fabs() on asin g.
scalar gama(scalar r, void *pam) {
    scalar gy,C11,X;
    sasfit_param * param;
    sm_param *smpam;
	smpam = (sm_param *) pam;
	param = smpam->param;
	gy = (smpam->gy)(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    C11=0;
    if (ASIN_GR>0) C11=sasfit_integrate(0,ASIN_GR,smpam->C11kernel,param);
    if (ASIN_GR<0) C11=-sasfit_integrate(ASIN_GR,0,smpam->C11kernel,param);  // g < 0: limits in increasing order
    if (smpam->C11kernel == &C11kernel) {
        X = C11/(2*M_PI);
    } else {
        X = C11/M_PI;
    }
    if (smpam->sm_intersect == 2) {  // phi_s^2 = phi
        X = 2*FP*X + X*X;
    }
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*X/(FP*(1-FP));
}

scalar gamaY1(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy1(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}

scalar gamaY2(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy2(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}

scalar gamaY3(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy3(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}
scalar gamaY4(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy4(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}
scalar gamaY5(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy5(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}

scalar gamaY1_twocut(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy1(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11_twocut_kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}

scalar gamaY2_twocut(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy2(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11_twocut_kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}

scalar gamaY3_twocut(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy3(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11_twocut_kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}
scalar gamaY4_twocut(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy4(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11_twocut_kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}
scalar gamaY5_twocut(scalar r, void *pam) {
    scalar gy;
    sasfit_param * param;
	param = (sasfit_param *) pam;
	gy = gy5(r,param);
	gy = (gy>1?1:gy);
	gy = (gy<-1?-1:gy);
    ASIN_GR=asin(gy);
    return gsl_sf_bessel_j0(Q*r)*4*M_PI*gsl_pow_2(r)*(sasfit_integrate(0,ASIN_GR,&C11_twocut_kernel,param)/(2*M_PI)-gsl_pow_2(FP))/(FP*(1-FP));
}
double ThetaK(scalar r, sasfit_param * param) {
    scalar sigma2, mu2, mu3,mu2_r,logfp;
    sigma2=SIGMA*SIGMA;
    mu2=MU*MU;
    mu3=mu2*MU;
    mu2_r=2*MU/r;
    logfp=log(FP);
    if (r/MU < 1e-10) return -logfp + (3*r*logfp)/(4.*exp((5*sigma2)/2.)*MU);
    // 2026-12-12: monodisperse limit SIGMA = 0 (sphere covariogram; was 0/0 at r = 2 MU), and erfc(-x) instead of
    // 1+erf(x), which cancelled for r >> MU (relative error ~1e-8 in the forward scattering for SIGMA = 0.5)
    if (SIGMA == 0) return (r < 2*MU) ? -logfp*(1.0 - 0.75*r/MU + gsl_pow_3(r/MU)/16.0) : 0.0;

    return -((gsl_pow_3(r)*gsl_sf_erfc(-log(mu2_r)/(sqrt(2)*SIGMA)) -
        12*exp(2*sigma2)*mu2*r*gsl_sf_erfc(-(2*sigma2 + log(mu2_r))/(sqrt(2)*SIGMA)) +
        16*exp((9*sigma2)/2.)*mu3*gsl_sf_erfc(-(3*sigma2 + log(mu2_r))/(sqrt(2)*SIGMA)))*
      logfp)/(32.*exp((9*sigma2)/2.)*mu3);
}

scalar gammaBoolean(scalar r, void *pam){
    sasfit_param * param;
	param = (sasfit_param *) pam;
    // gamma = (e^K - 1)/(1/phi - 1) (2026-11-23, was exp(K-1))
    return 4*M_PI*r*r*gsl_sf_bessel_j0(Q*r)*(expm1(ThetaK(r,param))/(1.0/FP-1.0));
}

// 2026-12-12: forward scattering I(0)/Scale = int_0^oo 4 pi r^2 gamma(r) dr of the Boolean-type models. The Ooura
// Fourier transform sasfit_intdeo(f,0,q,...) divides by q and gives NaN at q = 0; f must be evaluated with Q = 0
// (j0 = 1). gamma vanishes for r > 2 R_max, R log-normal (median MU, width SIGMA): integrate up to
// 2 MU exp(3 SIGMA^2 + 9 SIGMA) in panels [0, 2 MU e^{-3 SIGMA}], then geometric panels of ratio max(e^{SIGMA}, 1.25).
scalar sasfit_stoch_forward(scalar (*f)(scalar, void *), sasfit_param *param)
{
	gsl_integration_cquad_workspace *w;
	gsl_function F;
	scalar a, b, rmax, ratio, res, sum, err;
	size_t nev;
	F.function = f;
	F.params = param;
	rmax = 2.0*MU*exp(3.0*SIGMA*SIGMA + 9.0*SIGMA)*1.05;
	ratio = GSL_MAX(exp(SIGMA), 1.25);
	w = gsl_integration_cquad_workspace_alloc(200);
	a = 0.0;
	b = 2.0*MU*exp(-3.0*SIGMA)/1.05;
	sum = 0.0;
	while (a < rmax) {
		gsl_integration_cquad(&F, a, b, 0.0, 1e-12, w, &res, &err, &nev);
		sum += res;
		a = b;
		b = GSL_MIN(b*ratio, rmax);
	}
	gsl_integration_cquad_workspace_free(w);
	return sum;
}

scalar gammaDeadLeaves(scalar r, void *pam){
    sasfit_param * param;
    scalar Kr, K0;
	param = (sasfit_param *) pam;
    FP=0.5;
	Kr = ThetaK(r,param);
	K0 = ThetaK(0,param);
    return 4*M_PI*r*r*gsl_sf_bessel_j0(Q*r)*Kr/(2*K0-Kr);
}

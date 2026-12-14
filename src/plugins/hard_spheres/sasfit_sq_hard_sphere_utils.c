/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>
#include <gsl/gsl_complex.h>
#include <gsl/gsl_complex_math.h>

/*
 * Rational-function approximation (RFA) of Yuste & Santos for hard spheres. 2026-12-13: the coefficients are held
 * in a local hs_rfa_coef instead of param->p[MAXPAR-1..MAXPAR-10] (those scratch slots made the functions
 * non-reentrant: parallel evaluations with different eta overwrote each other's coefficients).
 */
void hs_rfa_set(hs_rfa_coef *c, double eta, double zhs, double chi) {
    double eta2 = eta*eta, zpy, chipy;
    zpy   = (1+2*eta+3*eta2)/gsl_pow_2(1-eta);
    chipy = gsl_pow_4(1-eta)/gsl_pow_2(1+2*eta);
    c->eta = eta;
    c->S4 = (1-eta)/(36*eta*(zhs-1./3.))
          *(1-sqrt(1+(zhs-1./3.)/(zhs-zpy)*(chi/chipy-1.)));
    c->L2 = -3*(zhs-1)*c->S4;
    c->S3 = 1./12. * (2*eta-eta2+12*eta2*c->L2-12*eta*c->L2-1-72*eta2*c->S4)/((2*eta+1)*eta);
    c->S2 = -0.5*(-eta+8*eta*c->L2+1-2*c->L2-24*eta*c->S4)/(2*eta+1);
    c->S1 = 1.5*eta*(-1+4*c->L2-8*c->S4)/(2*eta+1);
    c->L1 = 0.5*(eta+12*eta*c->L2+2-24*eta*c->S4)/(2*eta+1);
}

static gsl_complex rfa_phi(gsl_complex t, const hs_rfa_coef *c) {
    gsl_complex t2, t3, t4, resD, resN;
    t2 = gsl_complex_mul(t,t);
    t3 = gsl_complex_mul(t2,t);
    t4 = gsl_complex_mul(t2,t2);
    resN = gsl_complex_rect(1,0);
    resN = gsl_complex_add(resN, gsl_complex_mul_real(t,c->S1));
    resN = gsl_complex_add(resN, gsl_complex_mul_real(t2,c->S2));
    resN = gsl_complex_add(resN, gsl_complex_mul_real(t3,c->S3));
    resN = gsl_complex_add(resN, gsl_complex_mul_real(t4,c->S4));
    resD = gsl_complex_rect(1,0);
    resD = gsl_complex_add(resD, gsl_complex_mul_real(t,c->L1));
    resD = gsl_complex_add(resD, gsl_complex_mul_real(t2,c->L2));
    return gsl_complex_div(resN,resD);
}

static gsl_complex rfa_G(gsl_complex t, const hs_rfa_coef *c) {
    gsl_complex res;
    res=gsl_complex_mul(gsl_complex_exp(t),rfa_phi(t,c));
    res=gsl_complex_add_real(gsl_complex_negative(res),1);
    res=gsl_complex_div(t,res);
    return gsl_complex_div_real(res,12.0*c->eta);
}

static gsl_complex rfa_f(gsl_complex t, const hs_rfa_coef *c){
    gsl_complex t2, t3, res;
    t2 = gsl_complex_mul(t,t);
    t3 = gsl_complex_mul(t2,t);
    res=gsl_complex_mul(t2,rfa_G(t,c));
    res=gsl_complex_add_real(res,-1);
    return gsl_complex_div(res,t3);
}

/*
 * Re[(t^2 G(t) - 1)/t^3] at t = i q 2R. The expression is analytic at t = 0 but cancels as 1/t^3 there; for
 * |q 2R| < 0.25 it is evaluated with Cauchy's integral formula on the circle |t| = 0.5 (64-point trapezoid rule,
 * error ~ 2^-64). Before 2026-12-12 the closed form was used down to q = 0: S(q) was wrong below q 2R ~ 0.03
 * (e.g. 2.6e3 at q 2R = 1e-3, eta = 0.2) and NaN at q = 0.
 */
scalar hs_rfa_regfunc(scalar q, scalar r_hs, const hs_rfa_coef *c){
    gsl_complex t, w, sum, term;
    double x;
    int j;
    const int n = 64;
    const double rho = 0.5;
    x = q*2*r_hs;
    t = gsl_complex_rect(0,x);
    if (fabs(x) >= 0.25) return GSL_REAL(rfa_f(t,c));
    sum = gsl_complex_rect(0,0);
    for (j=0; j<n; j++) {
        w = gsl_complex_polar(rho, 2*M_PI*j/n);
        term = gsl_complex_mul(rfa_f(w,c), gsl_complex_div(w, gsl_complex_sub(w,t)));
        sum = gsl_complex_add(sum, term);
    }
    return GSL_REAL(sum)/n;
}

/*
 * S(q) of hard spheres (radius r_hs, volume fraction eta) in the RFA with the equation of state Z(eta):
 * Z_HS = Z(eta), chi = 1/(d(eta Z)/d eta) (central difference, h = 1e-8). Reentrant: no state outside the stack.
 */
scalar hs_rfa_sq(scalar q, scalar r_hs, scalar eta, double (*Z)(double, void *), void *pam) {
    gsl_function F;
    double result, abserr, zhs, chi;
    hs_rfa_coef c;
    if (eta == 0.0) return 1.0;
    F.function = Z;
    F.params = pam;
    gsl_deriv_central (&F, eta, 1e-8, &result, &abserr);
    zhs = Z(eta, pam);
    chi = 1./(eta*result+zhs);
    hs_rfa_set(&c, eta, zhs, chi);
    return 1-24*eta*hs_rfa_regfunc(q, r_hs, &c);
}

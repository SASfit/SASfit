/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables

/* Kernels of the Fourier transforms of polynomial direct correlation functions on 0 < r < sigma,
 *   kf1(x) = (1 - cos x)/x^2,            kf2(x) = (sin x - x cos x)/x^3,
 *   kf3(x) = (2x sin x - (x^2-2) cos x - 2)/x^4,
 *   kf5(x) = ((4x^3 - 24x) sin x - (x^4 - 12x^2 + 24) cos x + 24)/x^6,
 * with their Taylor series for |x| < 1 (the closed forms cancel as 1/x^n; 2026-12-12). */
static const double KF_C[4][10] = {
    {1./2, -1./24, 1./720, -1./40320, 1./3628800, -1./479001600, 1./87178291200., -1./20922789888000.,
     1./6402373705728000., -1./2432902008176640000.},
    {1./3, -1./30, 1./840, -1./45360, 1./3991680, -1./518918400, 1./93405312000., -1./22230464256000.,
     1./6758061133824000., -1./2554547108585472000.},
    {1./4, -1./36, 1./960, -1./50400, 1./4354560, -1./558835200, 1./99632332800., -1./23538138624000.,
     1./7113748561920000., -1./2676192208994304000.},
    {1./6, -1./48, 1./1200, -1./60480, 1./5080320, -1./638668800, 1./112086374400., -1./26153487360000.,
     1./7825123418112000., -1./2919482409811968000.}};
static double kf_series(int j, double x)
{
    double x2 = x*x, s = 0.0;
    int k;
    for (k = 9; k >= 0; k--) s = s*x2 + KF_C[j][k];
    return s;
}

static double hs_kf2(double x)
{
    if (fabs(x) < 1.0) return kf_series(1, x);
    return (sin(x)-x*cos(x))/(x*x*x);
}
static double hs_kf3(double x)
{
    if (fabs(x) < 1.0) return kf_series(2, x);
    return (2.*x*sin(x)-(x*x-2.0)*cos(x)-2.0)/(x*x*x*x);
}
static double hs_kf5(double x)
{
    if (fabs(x) < 1.0) return kf_series(3, x);
    return ((4.*x*x*x-24.*x)*sin(x)-(x*x*x*x-12.*x*x+24.)*cos(x)+24.)/(x*x*x*x*x*x);
}

// G(A)/A of the PY solution (2026-12-12: via the kernels with Taylor series; the closed form cancelled as 1/A^5,
// S(q) was wrong for 1e-6 < 2qR < ~0.05: e.g. 6.7e-1 at 2qR = 3e-3 instead of 0.209, eta = 0.2)
scalar GPY_A(scalar fp, scalar A)
{
        scalar gamma, alpha, beta;

        alpha = gsl_pow_2(1.0+2.0*fp)/gsl_pow_4(1.0-fp);
        beta  = -6.0*fp*gsl_pow_2(1.0+fp/2.0)/gsl_pow_4(1.0-fp);
        gamma = fp*alpha/2.0;
        return alpha*hs_kf2(A) + beta*hs_kf3(A) + gamma*hs_kf5(A);
}

scalar GPY(scalar fp, scalar A)
{
        return A*GPY_A(fp, A);
}

scalar sasfit_sq_hard_sphere__py_(scalar q, sasfit_param * param)
{
    scalar fp, A;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "R(%lg) < 0",R); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA < 0.0), param, "eta(%lg) < 0",ETA); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA >= 1.0), param, "eta(%lg) >= 1",ETA);

	// insert your code here

	fp=ETA;

	if (fp == 0.0) return 1.0;

	A=2.0*R*q;
	return 1.0/(1.0+24.0*fp*GPY_A(fp,A));
}

scalar sasfit_sq_hard_sphere__py__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_hard_sphere__py__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


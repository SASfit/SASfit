/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
scalar g0(scalar s, scalar eta0) {
    return (1+0.5*eta0)/gsl_pow_2(1-eta0) - 4.5*eta0*(1+eta0)/gsl_pow_3(1-eta0)*(s-1);
}

/*
 * Verlet-Weis (1972) hard-sphere g(r) with the Henderson-Grundke (1975) S(q):
 *   g(r) = 0 (r < sigma),  g(r) = g_PY(r; sigma0, eta0) + C/r exp(-m(r-sigma)) cos(m(r-sigma)) (r > sigma),
 *   eta0 = eta (1-eta/16), sigma0 = sigma (eta0/eta)^(1/3), so that n = 6 eta/(pi sigma^3) = 6 eta0/(pi sigma0^3).
 * C fixes the Carnahan-Starling contact value, m the Carnahan-Starling compressibility S(0) = chi_CS.
 *   S(q) = S_PY(q; sigma0, eta0) + n [ - int_sigma0^sigma 4 pi r^2 g0(r/sigma0) j0(qr) dr + tail(q) ],
 * with the linear contact expansion g0 of g_PY in the thin shell sigma0 < r < sigma.
 *
 * 2026-12-12 fixes: (1) the shell term in the compressibility condition for m had the wrong sign (m < 0, the
 * "damped" tail grew, S(0) = 0.146 instead of chi_CS = 0.212 at eta = 0.2 and S(q) < 0 at eta = 0.4);
 * (2) m = 12 eta C / sigma^2 (was sigma0^2); (3) prefactor n = 6 eta/(pi sigma^3) (was 6 eta0/(pi sigma^3));
 * (4) the shell integral by 10-point Gauss-Legendre quadrature (the closed form cancelled as 1/(q sigma0)^3 for
 * small q).
 */
static scalar gh_shell(scalar q, scalar sigma0, scalar sigma, scalar eta0)
{
    static const double x[5] = {0.1488743389816312, 0.4333953941292472, 0.6794095682990244,
                                0.8650633666889845, 0.9739065285171717};
    static const double w[5] = {0.2955242247147529, 0.2692667193099963, 0.2190863625159820,
                                0.1494513491505806, 0.0666713443086881};
    scalar c, h, r, qr, s;
    int i, j;
    c = 0.5*(sigma+sigma0);
    h = 0.5*(sigma-sigma0);
    s = 0.0;
    for (i=0; i<5; i++) {
        for (j=-1; j<=1; j+=2) {
            r = c + j*h*x[i];
            qr = q*r;
            s += w[i]*4*M_PI*r*r*g0(r/sigma0,eta0)*(fabs(qr) < 1e-4 ? 1.0-qr*qr/6. : sin(qr)/qr);
        }
    }
    return h*s;
}

scalar sasfit_sq_hard_sphere__gh_(scalar q, sasfit_param * param)
{
    scalar sigma, sigma0, eta0, C, m, n, shell0, tail, sq;
    sasfit_param subParam;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "R(%lg) < 0",R); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA < 0.0), param, "eta(%lg) < 0",ETA); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA >= 1.0), param, "eta(%lg) >= 1",ETA);

	if (ETA == 0.0) return 1.0;
	sigma = 2*R;
	sigma0=pow(1-ETA/16.,1./3.)*sigma;
	eta0 = ETA*(1.-ETA/16.);
	n = 6*ETA/(M_PI*gsl_pow_3(sigma));
	C=sigma*((2-ETA)/(2*gsl_pow_3(1-ETA))-g0(sigma/sigma0,eta0));
	shell0 = gh_shell(0.0, sigma0, sigma, eta0);
	m =   gsl_pow_4(1-ETA)/(1+4*ETA+4*ETA*ETA-4*gsl_pow_3(ETA)+gsl_pow_4(ETA))
	    - gsl_pow_4(1-eta0)/gsl_pow_2(1+2*eta0)
	    + n*shell0;
	m=12*ETA*C/gsl_pow_2(sigma) / m;
	if (q*sigma < 1e-8) {
	    tail = 2*M_PI*C*sigma/m;
	} else {
	    tail = 2*M_PI/q*C*
	       ( cos(q*sigma)*((q+m)/(m*m+gsl_pow_2(q+m))+(q-m)/(m*m+gsl_pow_2(q-m)))
	        +sin(q*sigma)*(  (m)/(m*m+gsl_pow_2(q+m))+  (m)/(m*m+gsl_pow_2(q-m)))
	       );
	}
	sq = n*(tail - gh_shell(q, sigma0, sigma, eta0));
    // PY at (sigma0/2, eta0) through a local parameter set (2026-12-13: before, R and ETA of param were
    // overwritten temporarily, which was not reentrant)
    sasfit_init_param( &subParam );
    subParam.p[0] = sigma0/2.;
    subParam.p[1] = eta0;
    sq += sasfit_sq_hard_sphere__py_(q,&subParam);
	return sq;
}

scalar sasfit_sq_hard_sphere__gh__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_hard_sphere__gh__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


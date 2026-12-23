/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <gsl/gsl_integration.h>

scalar sphere_f(scalar q, scalar R, scalar Deta) {
	scalar x,beta;
	x=q*R;
	beta=4./3.*M_PI*gsl_pow_3(R)*Deta;
//	return beta*gsl_sf_hyperg_0F1(2.5,-0.25*x*x);
	if (fabs(x) < 1e-6)	{
		return beta*(1-gsl_pow_2(x)/10.+gsl_pow_4(x)/280.0-gsl_pow_6(x)/15120.+gsl_pow_8(x)/1330560.);
	} else {
		return beta*3*gsl_sf_bessel_j1(x)/x;
	}

}

// 2026-12-23: int_0^xmax x^beta f(x) sin(qx)/(qx) dx by panels (as _oscillatory_integral of the pySASfit port
// fractals.py): Gauss-Jacobi with weight x^beta on the first panel, Gauss-Legendre panels with <= ~4 oscillations of
// sin(qx) beyond, panels not wider than hmax (the decay scale of f). grade != 0: f is not analytic at 0 (e.g.
// exp(-x^alpha) with non-integer alpha), the first panel is split geometrically into h 2^-40 ... h.
static scalar fractal_sinc(scalar x)
{
	return (fabs(x) < 1e-4) ? 1.0 - x*x/6.0 : sin(x)/x;
}

static scalar fractal_gl_panel(scalar q, sasfit_fractal_fun f, const scalar *c, scalar beta, scalar a, scalar b,
                               gsl_integration_glfixed_table *t)
{
	scalar s = 0, x, w;
	size_t i;
	for (i = 0; i < t->n; i++) {
		gsl_integration_glfixed_point(a, b, i, &x, &w, t);
		s += w*pow(x, beta)*f(x, c)*fractal_sinc(q*x);
	}
	return s;
}

static scalar fractal_gj_panel(scalar q, sasfit_fractal_fun f, const scalar *c, scalar beta, scalar h, int n)
{
	gsl_integration_fixed_workspace *w = gsl_integration_fixed_alloc(gsl_integration_fixed_jacobi, n, 0.0, h, 0.0, beta);
	const double *x = gsl_integration_fixed_nodes(w), *wt = gsl_integration_fixed_weights(w);
	scalar s = 0;
	int i;
	for (i = 0; i < n; i++) s += wt[i]*f(x[i], c)*fractal_sinc(q*x[i]);
	gsl_integration_fixed_free(w);
	return s;
}

scalar sasfit_fractal_oscillatory(scalar q, sasfit_fractal_fun f, const scalar *c, scalar xmax, scalar beta,
                                  scalar hmax, int grade)
{
	scalar n_osc = q*xmax/M_PI, h, s, lo, m;
	int k, n;
	gsl_integration_glfixed_table *t;
	m = GSL_MAX(1.0, ceil(n_osc/4.0));
	if (hmax > 0 && gsl_finite(hmax)) m = GSL_MAX(m, ceil(xmax/hmax));
	h = xmax/m;
	n = 3*(int) ceil(n_osc/m) + 24;
	t = gsl_integration_glfixed_table_alloc(n);
	if (grade) {
		s = fractal_gj_panel(q, f, c, beta, h*pow(2.0, -40), 24);
		for (k = 40; k >= 1; k--) {
			lo = h*pow(2.0, -k);
			s += fractal_gl_panel(q, f, c, beta, lo, 2*lo, t);
		}
	} else {
		s = fractal_gj_panel(q, f, c, beta, h, n);
	}
	for (k = 1; k < (int) m; k++) s += fractal_gl_panel(q, f, c, beta, k*h, (k+1)*h, t);
	gsl_integration_glfixed_table_free(t);
	return s;
}

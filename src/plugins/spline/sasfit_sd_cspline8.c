/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define XMIN	param->p[0]
#define XMAX	param->p[1]
#define Y1	param->p[2]
#define Y2	param->p[3]
#define Y3	param->p[4]
#define Y4	param->p[5]
#define Y5	param->p[6]
#define Y6	param->p[7]
#define Y7	param->p[8]
#define Y8	param->p[9]

scalar sasfit_sd_cspline8(scalar x, sasfit_param * param)
{
	scalar tmp, xcs[10], ycs[10];
	gsl_spline *spl;
	int i;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (x < XMIN) return 0;
	if (x > XMAX) return 0;

	if (XMIN > XMAX) {
		tmp = XMAX;
		XMAX = XMIN;
		XMIN = tmp;
	}
	xcs[0]=XMIN;
	ycs[0]=0;
	xcs[9]=XMAX;
	ycs[9]=0;
	for (i=1; i<=8; i++) {
		xcs[i] = XMIN+i*(XMAX-XMIN)/(8.0+1.0);
		ycs[i] = param->p[1+i];
	}
	// local spline object (2026-11-24): the static spline pointers of private.h were only allocated in the
	// translation unit of interface.c (NULL here); steffen8 evaluated the cspline object
	spl = gsl_spline_alloc(gsl_interp_cspline, 10);
	gsl_spline_init(spl, xcs, ycs, 10);
	tmp = gsl_spline_eval(spl, x, NULL);
	gsl_spline_free(spl);
	return tmp;
}

scalar sasfit_sd_cspline8_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/* spline through (xmin, 0), 8 equidistant nodes, (xmax, 0) as a distribution (statistics of _v, 2026-12-12) */
typedef struct { gsl_spline *s; double lo, hi, I; } cspline8_ctx;
static double cspline8_pdf(double x, void *v)
{
	cspline8_ctx *c = (cspline8_ctx *) v;
	if (x < c->lo || x > c->hi) return 0.0;
	return gsl_spline_eval(c->s, x, NULL) / c->I;
}
static double cspline8_cdf(double x, void *v)
{
	cspline8_ctx *c = (cspline8_ctx *) v;
	if (x <= c->lo) return 0.0;
	if (x >= c->hi) return 1.0;
	return gsl_spline_eval_integ(c->s, c->lo, x, NULL) / c->I;
}

scalar sasfit_sd_cspline8_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h) of the normalised spline
     *   (meaningful for a non-negative spline): quantile, quantile density, PROBABILITY = the spline itself,
     *   CUMULATIVE = its integral from xmin (N = the integral over [xmin, xmax]), mode, mean, variance, median,
     *   Bowley skewness, Moors kurtosis. Before 2026-12-12 this function returned 0.
     */
    cspline8_ctx c;
    sasfit_sdst_dist d;
    double xcs[10], ycs[10], res;
    int i;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	if (!(XMIN < XMAX)) return GSL_NAN;
	xcs[0] = XMIN;
	ycs[0] = 0;
	xcs[9] = XMAX;
	ycs[9] = 0;
	for (i = 1; i <= 8; i++) {
		xcs[i] = XMIN + i * (XMAX - XMIN) / (8.0 + 1.0);
		ycs[i] = param->p[1 + i];
	}
	c.s = gsl_spline_alloc(gsl_interp_cspline, 10);
	gsl_spline_init(c.s, xcs, ycs, 10);
	c.lo = XMIN;
	c.hi = XMAX;
	c.I = gsl_spline_eval_integ(c.s, XMIN, XMAX, NULL);
	sasfit_sdst_dist_init(&d, &c);
	d.pdf = &cspline8_pdf;
	d.cdf = &cspline8_cdf;
	d.lo = XMIN;
	d.hi = XMAX;
	d.moments_from_pdf = 1;
	d.breaks = &xcs[1];
	d.nbreaks = 8;
	res = sasfit_sdst_stat(&d, u, dist, c.I);
	gsl_spline_free(c.s);
	return res;
}


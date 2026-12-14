/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sd.h>
#include <sasfit_sd_stats.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define XMIN	param->p[1]
#define FD1	param->p[2]
#define XMAX	param->p[3]

scalar sasfit_sd_fractal_series1(scalar x, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "q(%lg) < 0",x);
	SASFIT_CHECK_COND1((N < 0.0), param, "N(%lg) < 0",N); // modify condition to your needs
	SASFIT_CHECK_COND1((XMIN < 0.0), param, "xmin(%lg) < 0",XMIN); // modify condition to your needs
	SASFIT_CHECK_COND1((FD1 < 0.0), param, "fd1(%lg) < 0",FD1); // modify condition to your needs
	SASFIT_CHECK_COND1((XMAX < 0.0), param, "xmax(%lg) < 0",XMAX); // modify condition to your needs

	// insert your code here
	// the distribution is normalised on [xmin, xmax] (like series2/3): 0 outside (2026-11-24)
	if (x < GSL_MIN(XMIN,XMAX) || x > GSL_MAX(XMIN,XMAX)) return 0.0;
	return fractalSD_single(x,N,FD1,XMIN,XMAX,param);
}

scalar sasfit_sd_fractal_series1_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/* continuous piecewise power law x^-(1+fd_i) on [xmin, xmax] as a distribution (statistics of _v, 2026-12-12):
 * closed-form CDF, quantile and moments; segment i has the weight c_i (sum 1) on [lo_i, hi_i] */
typedef struct { int n; double c[3], fd[3], lo[3], hi[3]; } fs1_ctx;
static double fs1_pdf(double x, void *v)
{
	fs1_ctx *s = (fs1_ctx *) v;
	int i;
	for (i = 0; i < s->n; i++)
		if ((i == 0 ? x >= s->lo[i] : x > s->lo[i]) && x <= s->hi[i])
			return s->c[i] * pow(x, -(1 + s->fd[i])) * s->fd[i] / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
	return 0.0;
}
static double fs1_cdf(double x, void *v)
{
	fs1_ctx *s = (fs1_ctx *) v;
	double tot = 0, xx;
	int i;
	for (i = 0; i < s->n; i++) {
		xx = GSL_MIN(GSL_MAX(x, s->lo[i]), s->hi[i]);
		tot += s->c[i] * (pow(s->lo[i], -s->fd[i]) - pow(xx, -s->fd[i])) / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
	}
	return tot;
}
static double fs1_Q(double y, void *v)
{
	fs1_ctx *s = (fs1_ctx *) v;
	double acc = 0, u;
	int i;
	for (i = 0; i < s->n; i++) {
		if (y > acc && y <= acc + s->c[i] + 1e-300) {
			u = GSL_MIN(GSL_MAX((y - acc) / s->c[i], 0.0), 1.0);
			return pow(pow(s->lo[i], -s->fd[i]) - u * (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i])), -1.0 / s->fd[i]);
		}
		acc += s->c[i];
	}
	return s->hi[s->n - 1];
}
static double fs1_moment(int k, void *v)
{
	fs1_ctx *s = (fs1_ctx *) v;
	double tot = 0, nrm;
	int i;
	for (i = 0; i < s->n; i++) {
		nrm = s->c[i] * s->fd[i] / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
		tot += nrm * (k == s->fd[i] ? log(s->hi[i] / s->lo[i]) : (pow(s->hi[i], k - s->fd[i]) - pow(s->lo[i], k - s->fd[i])) / (k - s->fd[i]));
	}
	return tot;
}

scalar sasfit_sd_fractal_series1_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h) of the normalised piecewise power law:
     *   quantile, quantile density, N p(x), N F(x), mode (= xmin), mean, variance, median, Bowley skewness,
     *   Moors kurtosis. Before 2026-12-12 this function returned 0.
     */
    fs1_ctx s;
    sasfit_sdst_dist d;
    double den, a[3];
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	s.n = 1;
	s.c[0] = 1.0;
	s.fd[0] = FD1;
	s.lo[0] = XMIN;
	s.hi[0] = XMAX;
	sasfit_sdst_dist_init(&d, &s);
	d.pdf = &fs1_pdf;
	d.cdf = &fs1_cdf;
	d.quant = &fs1_Q;
	d.moment = &fs1_moment;
	d.lo = s.lo[0];
	d.hi = s.hi[s.n - 1];
	d.has_mode = 1;
	d.mode = s.lo[0];
	(void) den;
	(void) a;
	return sasfit_sdst_stat(&d, u, dist, N);
}


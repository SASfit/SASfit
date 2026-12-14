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
#define X12	param->p[3]
#define FD2	param->p[4]
#define X23	param->p[5]
#define FD3	param->p[6]
#define XMAX	param->p[7]

scalar sasfit_sd_fractal_series3(scalar x, sasfit_param * param)
{
    scalar a1,a2,a3;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((x < 0.0), param, "q(%lg) < 0",x);
	SASFIT_CHECK_COND1((XMIN <= 0.0), param, "xmin(%lg) <= 0",XMIN); // modify condition to your needs
	SASFIT_CHECK_COND1((FD1 <= 0.0), param, "fd1(%lg) <= 0",FD1); // modify condition to your needs
	SASFIT_CHECK_COND1((X12 <= 0.0), param, "x12(%lg) <= 0",X12); // modify condition to your needs
	SASFIT_CHECK_COND1((FD2 <= 0.0), param, "fd2(%lg) <= 0",FD2); // modify condition to your needs
	SASFIT_CHECK_COND1((X23 <= 0.0), param, "x23(%lg) <= 0",X23); // modify condition to your needs
	SASFIT_CHECK_COND1((FD3 <= 0.0), param, "fd3(%lg) <= 0",FD3); // modify condition to your needs
	SASFIT_CHECK_COND1((XMAX <= 0.0), param, "xmax(%lg) <= 0",XMAX); // modify condition to your needs

	// insert your code here
	a1 = (FD2*FD3*N*pow(X23,FD2)*pow(XMAX,FD3)*
         (pow(X12,FD1) - pow(XMIN,FD1)))/
       (FD2*FD3*pow(X12,FD1)*pow(X23,FD2)*pow(XMAX,FD3) -
         (FD1*FD2*pow(X12,FD2)*pow(X23,FD3) +
            (-(FD1*(FD2 - FD3)*pow(X12,FD2)) +
               (-FD1 + FD2)*FD3*pow(X23,FD2))*pow(XMAX,FD3))*
          pow(XMIN,FD1));
    a2 = (FD1*FD3*N*(pow(X12,FD2) - pow(X23,FD2))*
         pow(XMAX,FD3)*pow(XMIN,FD1))/
       (-(FD2*FD3*pow(X12,FD1)*pow(X23,FD2)*pow(XMAX,FD3)) +
         (FD1*FD2*pow(X12,FD2)*pow(X23,FD3) +
            (-(FD1*(FD2 - FD3)*pow(X12,FD2)) +
               (-FD1 + FD2)*FD3*pow(X23,FD2))*pow(XMAX,FD3))*
          pow(XMIN,FD1));
    a3 = (FD1*FD2*N*pow(X12,FD2)*
         (pow(X23,FD3) - pow(XMAX,FD3))*pow(XMIN,FD1))/
       (-(FD2*FD3*pow(X12,FD1)*pow(X23,FD2)*pow(XMAX,FD3)) +
         (FD1*FD2*pow(X12,FD2)*pow(X23,FD3) +
            (-(FD1*(FD2 - FD3)*pow(X12,FD2)) +
               (-FD1 + FD2)*FD3*pow(X23,FD2))*pow(XMAX,FD3))*
          pow(XMIN,FD1));
	if (x>=XMIN && x<=X12) {
        return fractalSD_single(x,a1,FD1,XMIN,X12,param);
    } else if (x>X12 && x<=X23) {
        return fractalSD_single(x,a2,FD2,X12,X23,param);
    } else if (x>X23 && x<=XMAX) {
        return fractalSD_single(x,a3,FD3,X23,XMAX,param);
    } else {
        return 0;
    }
}

scalar sasfit_sd_fractal_series3_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/* continuous piecewise power law x^-(1+fd_i) on [xmin, xmax] as a distribution (statistics of _v, 2026-12-12):
 * closed-form CDF, quantile and moments; segment i has the weight c_i (sum 1) on [lo_i, hi_i] */
typedef struct { int n; double c[3], fd[3], lo[3], hi[3]; } fs3_ctx;
static double fs3_pdf(double x, void *v)
{
	fs3_ctx *s = (fs3_ctx *) v;
	int i;
	for (i = 0; i < s->n; i++)
		if ((i == 0 ? x >= s->lo[i] : x > s->lo[i]) && x <= s->hi[i])
			return s->c[i] * pow(x, -(1 + s->fd[i])) * s->fd[i] / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
	return 0.0;
}
static double fs3_cdf(double x, void *v)
{
	fs3_ctx *s = (fs3_ctx *) v;
	double tot = 0, xx;
	int i;
	for (i = 0; i < s->n; i++) {
		xx = GSL_MIN(GSL_MAX(x, s->lo[i]), s->hi[i]);
		tot += s->c[i] * (pow(s->lo[i], -s->fd[i]) - pow(xx, -s->fd[i])) / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
	}
	return tot;
}
static double fs3_Q(double y, void *v)
{
	fs3_ctx *s = (fs3_ctx *) v;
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
static double fs3_moment(int k, void *v)
{
	fs3_ctx *s = (fs3_ctx *) v;
	double tot = 0, nrm;
	int i;
	for (i = 0; i < s->n; i++) {
		nrm = s->c[i] * s->fd[i] / (pow(s->lo[i], -s->fd[i]) - pow(s->hi[i], -s->fd[i]));
		tot += nrm * (k == s->fd[i] ? log(s->hi[i] / s->lo[i]) : (pow(s->hi[i], k - s->fd[i]) - pow(s->lo[i], k - s->fd[i])) / (k - s->fd[i]));
	}
	return tot;
}

scalar sasfit_sd_fractal_series3_v(scalar u, sasfit_param * param, int dist)
{
    /*
     *   statistics selected by dist (enum sasfit_dist, see sasfit_sd_stats.h) of the normalised piecewise power law:
     *   quantile, quantile density, N p(x), N F(x), mode (= xmin), mean, variance, median, Bowley skewness,
     *   Moors kurtosis. Before 2026-12-12 this function returned 0.
     */
    fs3_ctx s;
    sasfit_sdst_dist d;
    double den, a[3];
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	den = FD2*FD3*pow(X12,FD1)*pow(X23,FD2)*pow(XMAX,FD3)
	      - (FD1*FD2*pow(X12,FD2)*pow(X23,FD3) + (-(FD1*(FD2 - FD3)*pow(X12,FD2)) + (-FD1 + FD2)*FD3*pow(X23,FD2))*pow(XMAX,FD3))*pow(XMIN,FD1);
	a[0] = FD2*FD3*pow(X23,FD2)*pow(XMAX,FD3)*(pow(X12,FD1) - pow(XMIN,FD1))/den;
	a[1] = FD1*FD3*(pow(X12,FD2) - pow(X23,FD2))*pow(XMAX,FD3)*pow(XMIN,FD1)/(-den);
	a[2] = FD1*FD2*pow(X12,FD2)*(pow(X23,FD3) - pow(XMAX,FD3))*pow(XMIN,FD1)/(-den);
	s.n = 3;
	s.c[0] = a[0]/(a[0]+a[1]+a[2]);
	s.c[1] = a[1]/(a[0]+a[1]+a[2]);
	s.c[2] = a[2]/(a[0]+a[1]+a[2]);
	s.fd[0] = FD1;
	s.fd[1] = FD2;
	s.fd[2] = FD3;
	s.lo[0] = XMIN;
	s.hi[0] = s.lo[1] = X12;
	s.hi[1] = s.lo[2] = X23;
	s.hi[2] = XMAX;
	sasfit_sdst_dist_init(&d, &s);
	d.pdf = &fs3_pdf;
	d.cdf = &fs3_cdf;
	d.quant = &fs3_Q;
	d.moment = &fs3_moment;
	d.lo = s.lo[0];
	d.hi = s.hi[s.n - 1];
	d.has_mode = 1;
	d.mode = s.lo[0];
	(void) den;
	(void) a;
	return sasfit_sdst_stat(&d, u, dist, N);
}


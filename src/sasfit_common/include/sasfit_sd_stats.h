/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 *
 * sasfit_sd_stats.h -- generic statistics for the _v functions of size distributions (2026-12-12)
 *
 * The third argument of a size distribution's _v(u, param, dist) selects a statistic (enum sasfit_dist in
 * sasfit_common.h):
 *
 *   0 DISTRIBUTION_TYPE             DISTRIBUTION_QUANTILE (defined by its quantile) or DISTRIBUTION_PROBABILITY
 *   1 DISTRIBUTION_QUANTILE         Q(y), u = y in (0,1)
 *   2 DISTRIBUTION_QUANTILE_DENS    q(y) = dQ/dy = 1/p(Q(y)), u = y
 *   3 DISTRIBUTION_PROBABILITY      N p(x), u = x
 *   4 DISTRIBUTION_CUMULATIVE       N F(x), u = x
 *   5 DISTRIBUTION_MODE             position of the maximum of p
 *   6 DISTRIBUTION_MEAN             E[X]      (NaN if it does not exist)
 *   7 DISTRIBUTION_VARIANCE         Var[X]    (Inf / NaN if it does not exist)
 *   8 DISTRIBUTION_MEDIAN           Q(1/2)
 *   9 DISTRIBUTION_SKEWNESS         Bowley: (Q(3/4) + Q(1/4) - 2 Q(1/2)) / (Q(3/4) - Q(1/4))
 *  10 DISTRIBUTION_EXCESS_KURTOSIS  Moors:  (Q(7/8) - Q(5/8) + Q(3/8) - Q(1/8)) / (Q(3/4) - Q(1/4))
 *
 * The statistics refer to the normalised shape p (integral 1), without the amplitude N, without clipping to
 * [bl, bu] and without x^alpha weightings. A plugin describes its distribution by a sasfit_sdst_dist: any of the
 * normalised density pdf, the CDF cdf, the quantile Q and the quantile density q (the missing ones are derived:
 * F <-> Q by root finding, p = 1/q(F(x)), q = 1/p(Q(y))), the support [lo, hi], the order kmax of the first moment
 * that does not exist, and optionally closed forms of the mode, the moments, the mean and the variance.
 *
 * Header only (static functions, GSL only): no change of the sasfit_common library is needed. The same
 * algorithms are used by the Python ports (pysasfit.studio.ports.distributions / sdists).
 */

#ifndef SASFIT_SD_STATS_H
#define SASFIT_SD_STATS_H

/*
 * Plugins define short parameter shortcuts in their private.h (e.g. "#define N param->p[0]",
 * "#define Q param->p[MAXPAR-1]") and typically include this header afterwards. The GSL prototypes use the same
 * short names as parameter names (gsl_cdf_beta_Qinv(const double Q, ...), gsl_ran_multinomial(..., N, ...)), so the
 * macros would rewrite them to "param->p[...]" and break the declarations ("expected ';', ',' or ')' before '->'",
 * followed by implicit declarations of the affected GSL functions). Hide such macros while the system and GSL
 * headers are read, then restore them for the plugin code.
 */
#pragma push_macro("N")
#pragma push_macro("P")
#pragma push_macro("Q")
#pragma push_macro("K")
#pragma push_macro("M")
#pragma push_macro("R")
#undef N
#undef P
#undef Q
#undef K
#undef M
#undef R

#include <math.h>
#include <stddef.h>
#include <gsl/gsl_math.h>
#include <gsl/gsl_errno.h>
#include <gsl/gsl_integration.h>
#include <gsl/gsl_cdf.h>
#include <gsl/gsl_randist.h>
#include <gsl/gsl_sf_gamma.h>

#pragma pop_macro("R")
#pragma pop_macro("M")
#pragma pop_macro("K")
#pragma pop_macro("Q")
#pragma pop_macro("P")
#pragma pop_macro("N")

typedef double (*sasfit_sdst_fn)(double, void *);

typedef struct {
	sasfit_sdst_fn pdf;      /* normalised density p(x)          (or NULL) */
	sasfit_sdst_fn cdf;      /* F(x)                             (or NULL) */
	sasfit_sdst_fn quant;        /* quantile Q(y), 0 < y < 1          (or NULL) */
	sasfit_sdst_fn q;        /* quantile density dQ/dy            (or NULL) */
	double (*moment)(int k, void *ctx);   /* closed form of E[X^k] (or NULL) */
	void *ctx;
	double lo, hi;         /* support */
	double kmax;           /* E[X^k] does not exist for k >= kmax */
	int native;            /* DISTRIBUTION_QUANTILE or DISTRIBUTION_PROBABILITY (answer of DISTRIBUTION_TYPE) */
	int moments_from_pdf;  /* 1: moments by quadrature of x^k p(x) instead of Q(y)^k */
	int mode_from_q;       /* 1: mode = Q(argmin q) (quantile-defined), 0: argmax p */
	int tails_from_pdf;    /* 1: tails of the moments by quadrature of x^k p(x) on infinite sides (default) */
	int has_mode, has_mean, has_var;
	double mode, mean, var;  /* closed forms (used if has_*) */
	const double *breaks;  /* optional break points of p inside (lo, hi) for the quadrature */
	int nbreaks;
} sasfit_sdst_dist;

static inline void sasfit_sdst_dist_init(sasfit_sdst_dist *d, void *ctx)
{
	d->pdf = d->cdf = d->quant = d->q = NULL;
	d->moment = NULL;
	d->ctx = ctx;
	d->lo = GSL_NEGINF;
	d->hi = GSL_POSINF;
	d->kmax = GSL_POSINF;
	d->native = DISTRIBUTION_PROBABILITY;
	d->moments_from_pdf = 0;
	d->mode_from_q = 0;
	d->tails_from_pdf = 1;
	d->has_mode = d->has_mean = d->has_var = 0;
	d->mode = d->mean = d->var = GSL_NAN;
	d->breaks = NULL;
	d->nbreaks = 0;
}

/* ------------------------------------------------------------------ 1D root finding and minimisation */

/* Brent's zeroin on [a, b] with f(a) f(b) <= 0 (fa, fb given); relative tolerance rtol, absolute xtol */
static inline double sasfit_sdst_zeroin(double (*f)(double, void *), void *ctx, double a, double b, double fa, double fb,
                               double xtol, double rtol)
{
	double c = a, fc = fa, d = b - a, e = d, tol, m, p, q, r, s;
	int it;
	if (fa == 0) return a;
	if (fb == 0) return b;
	for (it = 0; it < 500; it++) {
		if ((fb > 0 && fc > 0) || (fb < 0 && fc < 0)) {
			c = a; fc = fa; d = b - a; e = d;
		}
		if (fabs(fc) < fabs(fb)) {
			a = b; b = c; c = a;
			fa = fb; fb = fc; fc = fa;
		}
		tol = 2 * rtol * fabs(b) + 0.5 * xtol;
		m = 0.5 * (c - b);
		if (fabs(m) <= tol || fb == 0) return b;
		if (fabs(e) >= tol && fabs(fa) > fabs(fb)) {
			s = fb / fa;
			if (a == c) {
				p = 2 * m * s;
				q = 1 - s;
			} else {
				q = fa / fc;
				r = fb / fc;
				p = s * (2 * m * q * (q - r) - (b - a) * (r - 1));
				q = (q - 1) * (r - 1) * (s - 1);
			}
			if (p > 0) q = -q; else p = -p;
			if (2 * p < GSL_MIN(3 * m * q - fabs(tol * q), fabs(e * q))) {
				e = d;
				d = p / q;
			} else {
				d = m;
				e = d;
			}
		} else {
			d = m;
			e = d;
		}
		a = b;
		fa = fb;
		b += (fabs(d) > tol) ? d : (m > 0 ? tol : -tol);
		fb = f(b, ctx);
		if (!gsl_finite(fb)) fb = (m > 0) ? -fabs(fc) : fabs(fc);   /* treat non-finite as on the far side */
	}
	return b;
}

/* Brent's minimiser (golden section + parabolic) of f on [a, b] */
static inline double sasfit_sdst_fminbound(double (*f)(double, void *), void *ctx, double a, double b, double xtol)
{
	const double cg = 0.3819660112501051;
	double x, w, v, fx, fw, fv, d = 0, e = 0, u, fu, m, tol, tol2, r, q, p;
	int it;
	x = w = v = a + cg * (b - a);
	fx = fw = fv = f(x, ctx);
	for (it = 0; it < 500; it++) {
		m = 0.5 * (a + b);
		tol = 1.4901161193847656e-08 * fabs(x) + xtol / 3.0;
		tol2 = 2 * tol;
		if (fabs(x - m) <= tol2 - 0.5 * (b - a)) break;
		if (fabs(e) > tol) {
			r = (x - w) * (fx - fv);
			q = (x - v) * (fx - fw);
			p = (x - v) * q - (x - w) * r;
			q = 2 * (q - r);
			if (q > 0) p = -p; else q = -q;
			r = e;
			e = d;
			if (fabs(p) < fabs(0.5 * q * r) && p > q * (a - x) && p < q * (b - x)) {
				d = p / q;
				u = x + d;
				if (u - a < tol2 || b - u < tol2) d = (x < m) ? tol : -tol;
			} else {
				e = (x < m) ? b - x : a - x;
				d = cg * e;
			}
		} else {
			e = (x < m) ? b - x : a - x;
			d = cg * e;
		}
		u = (fabs(d) >= tol) ? x + d : x + (d > 0 ? tol : -tol);
		fu = f(u, ctx);
		if (!gsl_finite(fu)) fu = GSL_DBL_MAX;
		if (fu <= fx) {
			if (u < x) b = x; else a = x;
			v = w; fv = fw;
			w = x; fw = fx;
			x = u; fx = fu;
		} else {
			if (u < x) a = u; else b = u;
			if (fu <= fw || w == x) {
				v = w; fv = fw;
				w = u; fw = fu;
			} else if (fu <= fv || v == x || v == w) {
				v = u; fv = fu;
			}
		}
	}
	return x;
}

/* ------------------------------------------------------------------ Q, F, p, q */

typedef struct { const sasfit_sdst_dist *d; double t; } sasfit_sdst_aux;

static inline double sasfit_sdst__Qminus(double y, void *v)
{
	sasfit_sdst_aux *a = (sasfit_sdst_aux *) v;
	return a->d->quant(y, a->d->ctx) - a->t;
}

static inline double sasfit_sdst_cdf(const sasfit_sdst_dist *d, double x);

static inline double sasfit_sdst__Fminus(double x, void *v)
{
	sasfit_sdst_aux *a = (sasfit_sdst_aux *) v;
	double f = sasfit_sdst_cdf(a->d, x) - a->t;
	return gsl_finite(f) ? f : 1.0;
}

static inline double sasfit_sdst_cdf(const sasfit_sdst_dist *d, double x)
{
	sasfit_sdst_aux a;
	double ya = 1e-300, yb = 1.0 - 1e-16, fa, fb;
	if (x <= d->lo) return 0.0;
	if (x >= d->hi) return 1.0;
	if (d->cdf) return d->cdf(x, d->ctx);
	if (!d->quant) return GSL_NAN;
	a.d = d;
	a.t = x;
	fa = sasfit_sdst__Qminus(ya, &a);
	if (!(fa < 0)) return 0.0;
	fb = sasfit_sdst__Qminus(yb, &a);
	if (!(fb > 0)) return 1.0;
	return sasfit_sdst_zeroin(sasfit_sdst__Qminus, &a, ya, yb, fa, fb, 1e-300, 1e-15);
}

static inline double sasfit_sdst_quantile(const sasfit_sdst_dist *d, double y)
{
	sasfit_sdst_aux a;
	double lo, hi, step, flo, fhi;
	int k;
	if (y <= 0) return d->lo;
	if (y >= 1) return d->hi;
	if (d->quant) return d->quant(y, d->ctx);
	if (!d->cdf) return GSL_NAN;
	a.d = d;
	a.t = y;
	lo = gsl_finite(d->lo) ? d->lo : (gsl_finite(d->hi) ? d->hi - 1.0 : -1.0);
	hi = gsl_finite(d->hi) ? d->hi : lo + 1.0;
	flo = sasfit_sdst__Fminus(lo, &a);
	step = GSL_MAX(hi - lo, 1e-300);
	for (k = 0; flo > 0 && k < 2000; k++) {
		hi = lo;
		lo = gsl_finite(d->lo) ? GSL_MAX(lo - step, d->lo) : lo - step;
		step *= 2;
		flo = sasfit_sdst__Fminus(lo, &a);
	}
	fhi = sasfit_sdst__Fminus(hi, &a);
	step = GSL_MAX(hi - lo, 1e-300);
	for (k = 0; fhi < 0 && k < 2000; k++) {
		lo = hi;
		flo = fhi;
		hi = gsl_finite(d->hi) ? GSL_MIN(hi + step, d->hi) : hi + step;
		step *= 2;
		fhi = sasfit_sdst__Fminus(hi, &a);
	}
	return sasfit_sdst_zeroin(sasfit_sdst__Fminus, &a, lo, hi, flo, fhi, 1e-300, 1e-15);
}

static inline double sasfit_sdst_pdf(const sasfit_sdst_dist *d, double x)
{
	double y, qy;
	if (d->pdf) return d->pdf(x, d->ctx);
	y = sasfit_sdst_cdf(d, x);
	if (!(y > 0 && y < 1)) return 0.0;
	qy = d->q ? d->q(y, d->ctx) : GSL_NAN;
	if (!gsl_finite(1.0 / qy)) return 0.0;
	return 1.0 / qy;
}

static inline double sasfit_sdst_qdens(const sasfit_sdst_dist *d, double y)
{
	if (d->q) return d->q(y, d->ctx);
	if (!(y > 0 && y < 1)) return GSL_POSINF;
	return 1.0 / sasfit_sdst_pdf(d, sasfit_sdst_quantile(d, y));
}

/* ------------------------------------------------------------------ moments */

typedef struct { const sasfit_sdst_dist *d; int k; double c; } sasfit_sdst_maux;

static inline double sasfit_sdst__Qk(double y, void *v)
{
	sasfit_sdst_maux *a = (sasfit_sdst_maux *) v;
	double yy = GSL_MIN(GSL_MAX(y, 1e-300), 1.0 - 1.1102230246251565e-16);
	double t = sasfit_sdst_quantile(a->d, yy) - a->c;
	return gsl_pow_int(t, a->k);
}

static inline double sasfit_sdst__xkp(double x, void *v)
{
	sasfit_sdst_maux *a = (sasfit_sdst_maux *) v;
	double p = sasfit_sdst_pdf(a->d, x);
	if (p == 0 || !gsl_finite(p)) return 0.0;
	return gsl_pow_int(x - a->c, a->k) * p;
}

/* int_a^b f, finite or infinite ends; returns NaN on failure */
static inline double sasfit_sdst__quad(gsl_function *fq, double a, double b, double epsrel, gsl_integration_workspace *w, int strict)
{
	double r = 0, err = 0;
	int st;
	if (!(b > a)) return 0.0;
	if (gsl_finite(a) && gsl_finite(b)) st = gsl_integration_qags(fq, a, b, 0, epsrel, 1000, w, &r, &err);
	else if (gsl_finite(a)) st = gsl_integration_qagiu(fq, a, 0, epsrel, 1000, w, &r, &err);
	else if (gsl_finite(b)) st = gsl_integration_qagil(fq, b, 0, epsrel, 1000, w, &r, &err);
	else st = gsl_integration_qagi(fq, 0, epsrel, 1000, w, &r, &err);
	if (!gsl_finite(r) || (strict && st && !(err <= 1e-6 * fabs(r)))) return GSL_NAN;
	return r;
}

/* E[(X - c)^k] */
static inline double sasfit_sdst_central(const sasfit_sdst_dist *d, int k, double c)
{
	sasfit_sdst_maux a;
	gsl_function fq;
	gsl_integration_workspace *w;
	gsl_error_handler_t *old;
	double tot = 0, v, pts[64];
	int i, n = 0;
	if (k >= d->kmax) return GSL_POSINF;
	a.d = d;
	a.k = k;
	a.c = c;
	fq.params = &a;
	old = gsl_set_error_handler_off();
	w = gsl_integration_workspace_alloc(1000);
	if (d->mode_from_q && d->quant && !d->moments_from_pdf) {
		/* quantile-defined: int_0^1 (Q(y) - c)^k dy on (0, 1/2), (1/2, 1); NaN where the quadrature fails (the
		 * moment does not exist or converges too slowly) */
		fq.function = &sasfit_sdst__Qk;
		for (i = 0; i < 2; i++) {
			v = sasfit_sdst__quad(&fq, 0.5 * i, 0.5 * (i + 1), 1e-11, w, 1);
			if (!gsl_finite(v)) { tot = GSL_NAN; break; }
			tot += v;
		}
	} else if (!d->moments_from_pdf && (d->quant || d->cdf)) {
		static const double yb[5] = {0.0, 1e-6, 0.5, 1.0 - 1e-6, 1.0};
		fq.function = &sasfit_sdst__Qk;
		for (i = 0; i < 4; i++) {
			if (d->pdf && d->tails_from_pdf && ((i == 0 && !gsl_finite(d->lo)) || (i == 3 && !gsl_finite(d->hi)))) {
				/* tails by quadrature of (x - c)^k p(x): the quantile near y = 0, 1 loses digits */
				gsl_function fp;
				fp.function = &sasfit_sdst__xkp;
				fp.params = &a;
				if (i == 0) v = sasfit_sdst__quad(&fp, d->lo, sasfit_sdst_quantile(d, yb[1]), 1e-12, w, 1);
				else v = sasfit_sdst__quad(&fp, sasfit_sdst_quantile(d, yb[3]), d->hi, 1e-12, w, 1);
				if (!gsl_finite(v)) v = sasfit_sdst__quad(&fq, yb[i], yb[i + 1], 1e-12, w, 0);  /* fall back to Q^k */
			} else {
				v = sasfit_sdst__quad(&fq, yb[i], yb[i + 1], 1e-12, w, 0);
			}
			if (!gsl_finite(v)) { tot = GSL_NAN; break; }
			tot += v;
		}
	} else {
		fq.function = &sasfit_sdst__xkp;
		pts[n++] = d->lo;
		for (i = 0; i < d->nbreaks && n < 62; i++)
			if (d->breaks[i] > d->lo && d->breaks[i] < d->hi) pts[n++] = d->breaks[i];
		pts[n++] = d->hi;
		for (i = 0; i + 1 < n; i++) {
			v = sasfit_sdst__quad(&fq, pts[i], pts[i + 1], 1e-12, w, 0);
			if (!gsl_finite(v)) { tot = GSL_NAN; break; }
			tot += v;
		}
	}
	gsl_integration_workspace_free(w);
	gsl_set_error_handler(old);
	return tot;
}

static inline double sasfit_sdst_mean(const sasfit_sdst_dist *d)
{
	double m;
	if (d->has_mean) return d->mean;
	if (1 >= d->kmax) return GSL_NAN;
	m = d->moment ? d->moment(1, d->ctx) : sasfit_sdst_central(d, 1, 0.0);
	return gsl_finite(m) ? m : GSL_NAN;
}

static inline double sasfit_sdst_variance(const sasfit_sdst_dist *d)
{
	double m, v;
	if (d->has_var) return d->var;
	if (2 >= d->kmax) return GSL_POSINF;
	m = sasfit_sdst_mean(d);
	if (!gsl_finite(m)) return GSL_NAN;
	if (d->moment) v = d->moment(2, d->ctx) - m * m;
	else v = sasfit_sdst_central(d, 2, m);
	return gsl_finite(v) ? v : GSL_POSINF;
}

/* ------------------------------------------------------------------ mode */

static inline double sasfit_sdst__qlogit(double t, void *v)
{
	const sasfit_sdst_dist *d = (const sasfit_sdst_dist *) v;
	double y = 1.0 / (1.0 + exp(-t)), r = sasfit_sdst_qdens(d, y);
	return (gsl_finite(r) && r > 0) ? r : GSL_DBL_MAX;
}

static inline double sasfit_sdst__mpdf(double x, void *v)
{
	const sasfit_sdst_dist *d = (const sasfit_sdst_dist *) v;
	double p = sasfit_sdst_pdf(d, x);
	return gsl_finite(p) ? -p : -GSL_DBL_MAX;
}

static inline double sasfit_sdst_mode(const sasfit_sdst_dist *d)
{
	int i, k, n;
	double best, v, t, xs[2001], prev;
	if (d->has_mode) return d->mode;
	if (d->mode_from_q) {
		/* minimum of q(y) on the logit scale t in [-30, 30] */
		k = 0;
		best = GSL_DBL_MAX;
		for (i = 0; i < 241; i++) {
			v = sasfit_sdst__qlogit(-30.0 + 0.25 * i, (void *) d);
			if (v < best) { best = v; k = i; }
		}
		if (k == 0 || k == 240) t = -30.0 + 0.25 * k;
		else t = sasfit_sdst_fminbound(sasfit_sdst__qlogit, (void *) d, -30.0 + 0.25 * (k - 1), -30.0 + 0.25 * (k + 1), 1e-12);
		return sasfit_sdst_quantile(d, 1.0 / (1.0 + exp(-t)));
	}
	/* density defined: maximum of p over the quantiles y = 1e-12 ... 1 - 1e-12 (or a grid on [lo, hi]) */
	n = 0;
	if (d->quant || !(gsl_finite(d->lo) && gsl_finite(d->hi))) {
		double y;
		prev = GSL_NAN;
		for (i = 0; i < 277; i++) {
			if (i < 40) y = pow(10.0, -12.0 + 10.0 * i / 39.0);
			else if (i < 237) y = 0.01 + 0.98 * (i - 40) / 196.0;
			else y = 1.0 - pow(10.0, -2.0 - 10.0 * (i - 237) / 39.0);
			v = sasfit_sdst_quantile(d, y);
			if (gsl_finite(v) && v != prev) xs[n++] = v;
			prev = v;
		}
	} else {
		for (i = 0; i < 2001; i++) xs[n++] = d->lo + (d->hi - d->lo) * i / 2000.0;
	}
	if (n == 0) return GSL_NAN;
	k = 0;
	best = -GSL_DBL_MAX;
	for (i = 0; i < n; i++) {
		v = sasfit_sdst_pdf(d, xs[i]);
		if (!gsl_finite(v)) { return xs[i]; }
		if (v > best) { best = v; k = i; }
	}
	if (k == 0 || k == n - 1) return xs[k];
	return sasfit_sdst_fminbound(sasfit_sdst__mpdf, (void *) d, xs[k - 1], xs[k + 1], 1e-12 * GSL_MAX(1.0, fabs(xs[k])));
}

/* ------------------------------------------------------------------ dispatcher */

static inline double sasfit_sdst_stat(const sasfit_sdst_dist *d, double u, int dist, double amp)
{
	double q1, q2, q3, e1, e2, e3, e5, e6, e7;
	switch (dist) {
	case DISTRIBUTION_TYPE:
		return d->native;
	case DISTRIBUTION_QUANTILE:
		return sasfit_sdst_quantile(d, u);
	case DISTRIBUTION_QUANTILE_DENS:
		return sasfit_sdst_qdens(d, u);
	case DISTRIBUTION_PROBABILITY:
		return amp * sasfit_sdst_pdf(d, u);
	case DISTRIBUTION_CUMULATIVE:
		return amp * sasfit_sdst_cdf(d, u);
	case DISTRIBUTION_MODE:
		return sasfit_sdst_mode(d);
	case DISTRIBUTION_MEAN:
		return sasfit_sdst_mean(d);
	case DISTRIBUTION_VARIANCE:
		return sasfit_sdst_variance(d);
	case DISTRIBUTION_MEDIAN:
		return sasfit_sdst_quantile(d, 0.5);
	case DISTRIBUTION_SKEWNESS:
		q1 = sasfit_sdst_quantile(d, 0.25);
		q2 = sasfit_sdst_quantile(d, 0.5);
		q3 = sasfit_sdst_quantile(d, 0.75);
		return (q3 + q1 - 2 * q2) / (q3 - q1);
	case DISTRIBUTION_EXCESS_KURTOSIS:
		e1 = sasfit_sdst_quantile(d, 1. / 8.);
		e2 = sasfit_sdst_quantile(d, 2. / 8.);
		e3 = sasfit_sdst_quantile(d, 3. / 8.);
		e5 = sasfit_sdst_quantile(d, 5. / 8.);
		e6 = sasfit_sdst_quantile(d, 6. / 8.);
		e7 = sasfit_sdst_quantile(d, 7. / 8.);
		return (e7 - e5 + e3 - e1) / (e6 - e2);
	default:
		return GSL_NAN;
	}
}


/* ------------------------------------------------------------------ X = T(W): monotone transforms of a standard variable
 * W normal, logistic, Cauchy, Beta(a, b) or BetaPrime(a, b); w(x) = T^-1(x), dw(x) = dw/dx, t(w) = T(w). Density, CDF and
 * quantile are exact: p(x) = g(w(x)) |dw(x)|, F(x) = G(w(x)) (or 1 - G for decreasing T), Q(y) = t(G^-1(y)). */

static inline double sasfit_sdst_beta_ppf(double y, double a, double b, int upper)
{
	return upper ? gsl_cdf_beta_Qinv(y, a, b) : gsl_cdf_beta_Pinv(y, a, b);
}

enum { SASFIT_SDST_NORMAL, SASFIT_SDST_LOGISTIC, SASFIT_SDST_CAUCHY, SASFIT_SDST_BETA, SASFIT_SDST_BETAPRIME };

typedef struct {
	int base;
	double a, b;             /* shape parameters of Beta / BetaPrime */
	double (*w)(double, void *);
	double (*dw)(double, void *);
	double (*t)(double, void *);
	void *c;                 /* context of w, dw, t */
	int incr;                /* 1: T increasing */
	double lo, hi;           /* support of X */
} sasfit_sdst_tr;

static inline double sasfit_sdst__gpdf(const sasfit_sdst_tr *tr_, double w)
{
	double e;
	switch (tr_->base) {
	case SASFIT_SDST_NORMAL: return exp(-0.5 * w * w) / sqrt(2 * M_PI);
	case SASFIT_SDST_LOGISTIC: e = exp(-fabs(w)); return e / ((1 + e) * (1 + e));
	case SASFIT_SDST_CAUCHY: return 1.0 / (M_PI * (1 + w * w));
	case SASFIT_SDST_BETA: return gsl_ran_beta_pdf(w, tr_->a, tr_->b);
	case SASFIT_SDST_BETAPRIME:
		if (!(w > 0)) return 0.0;
		return exp((tr_->a - 1) * log(w) - (tr_->a + tr_->b) * log1p(w) - gsl_sf_lnbeta(tr_->a, tr_->b));
	}
	return GSL_NAN;
}

/* lower (upper = 0) or upper (upper = 1) tail probability of W at w */
static inline double sasfit_sdst__gcdf(const sasfit_sdst_tr *tr_, double w, int upper)
{
	double z;
	switch (tr_->base) {
	case SASFIT_SDST_NORMAL: return upper ? gsl_cdf_ugaussian_Q(w) : gsl_cdf_ugaussian_P(w);
	case SASFIT_SDST_LOGISTIC: z = upper ? -w : w; return z < 0 ? exp(z) / (1 + exp(z)) : 1.0 / (1 + exp(-z));
	case SASFIT_SDST_CAUCHY: z = upper ? -w : w; return z < 0 ? atan2(1.0, -z) / M_PI : 0.5 + atan(z) / M_PI;
	case SASFIT_SDST_BETA:
		if (w <= 0) return upper ? 1.0 : 0.0;
		if (w >= 1) return upper ? 0.0 : 1.0;
		return upper ? gsl_cdf_beta_Q(w, tr_->a, tr_->b) : gsl_cdf_beta_P(w, tr_->a, tr_->b);
	case SASFIT_SDST_BETAPRIME:
		if (!(w > 0)) return upper ? 1.0 : 0.0;
		if (!gsl_finite(w)) return upper ? 0.0 : 1.0;
		/* W/(1+W) ~ Beta(a, b); the upper tail via 1/(1+W) ~ Beta(b, a) */
		return upper ? gsl_cdf_beta_P(1.0 / (1.0 + w), tr_->b, tr_->a) : gsl_cdf_beta_P(w / (1.0 + w), tr_->a, tr_->b);
	}
	return GSL_NAN;
}

/* w with lower (upper = 0) or upper (upper = 1) tail probability y */
static inline double sasfit_sdst__gppf(const sasfit_sdst_tr *tr_, double y, int upper)
{
	double v;
	switch (tr_->base) {
	case SASFIT_SDST_NORMAL: return upper ? gsl_cdf_ugaussian_Qinv(y) : gsl_cdf_ugaussian_Pinv(y);
	case SASFIT_SDST_LOGISTIC: v = log(y) - log1p(-y); return upper ? -v : v;
	case SASFIT_SDST_CAUCHY: v = (y < 0.5) ? -1.0 / tan(M_PI * y) : tan(M_PI * (y - 0.5)); return upper ? -v : v;
	case SASFIT_SDST_BETA: return sasfit_sdst_beta_ppf(y, tr_->a, tr_->b, upper);
	case SASFIT_SDST_BETAPRIME:
		/* lower tail y: W/(1+W) = Beta^-1(y; a, b); upper tail y: 1/(1+W) = Beta^-1(y; b, a) */
		if (upper) { v = sasfit_sdst_beta_ppf(y, tr_->b, tr_->a, 0); return (1.0 - v) / v; }
		v = sasfit_sdst_beta_ppf(y, tr_->a, tr_->b, 0);
		return v / (1.0 - v);
	}
	return GSL_NAN;
}

static inline double sasfit_sdst_tr_pdf(double x, void *v)
{
	const sasfit_sdst_tr *tr_ = (const sasfit_sdst_tr *) v;
	double r;
	if (!(x > tr_->lo && x < tr_->hi)) return 0.0;
	r = sasfit_sdst__gpdf(tr_, tr_->w(x, tr_->c)) * fabs(tr_->dw(x, tr_->c));
	return gsl_finite(r) ? r : 0.0;
}

static inline double sasfit_sdst_tr_cdf(double x, void *v)
{
	const sasfit_sdst_tr *tr_ = (const sasfit_sdst_tr *) v;
	if (x <= tr_->lo) return 0.0;
	if (x >= tr_->hi) return 1.0;
	return sasfit_sdst__gcdf(tr_, tr_->w(x, tr_->c), !tr_->incr);
}

static inline double sasfit_sdst_tr_Q(double y, void *v)
{
	const sasfit_sdst_tr *tr_ = (const sasfit_sdst_tr *) v;
	return tr_->t(sasfit_sdst__gppf(tr_, y, !tr_->incr), tr_->c);
}

/* fills d for X = T(W) on (lo, hi); the direction of T is taken at the median */
static inline void sasfit_sdst_dist_tr(sasfit_sdst_dist *d, sasfit_sdst_tr *tr_, double lo, double hi, double kmax)
{
	sasfit_sdst_dist_init(d, tr_);
	tr_->incr = 1;
	d->pdf = &sasfit_sdst_tr_pdf;
	d->cdf = &sasfit_sdst_tr_cdf;
	d->quant = &sasfit_sdst_tr_Q;
	d->lo = tr_->lo = lo;
	d->hi = tr_->hi = hi;
	d->kmax = kmax;
	tr_->incr = tr_->dw(tr_->t(sasfit_sdst__gppf(tr_, 0.5, 0), tr_->c), tr_->c) > 0;
}

/* ------------------------------------------------------------------ distributions defined by their own _v
 * For plugins whose _v already gives some selectors: the missing ones are computed from the plugin's own
 * QUANTILE (and QUANTILE_DENS / PROBABILITY / CUMULATIVE) cases. */

typedef struct {
	double (*v)(double, sasfit_param *, int);   /* the plugin _v, called with (u, param, dist) */
	sasfit_param *param;
	double amp;                           /* amplitude contained in PROBABILITY / CUMULATIVE */
} sasfit_sdst_vctx;

static inline double sasfit_sdst__vQ(double y, void *c) { sasfit_sdst_vctx *a = (sasfit_sdst_vctx *) c; return a->v(y, a->param, DISTRIBUTION_QUANTILE); }
static inline double sasfit_sdst__vq(double y, void *c) { sasfit_sdst_vctx *a = (sasfit_sdst_vctx *) c; return a->v(y, a->param, DISTRIBUTION_QUANTILE_DENS); }
static inline double sasfit_sdst__vp(double x, void *c) { sasfit_sdst_vctx *a = (sasfit_sdst_vctx *) c; return a->v(x, a->param, DISTRIBUTION_PROBABILITY) / a->amp; }
static inline double sasfit_sdst__vF(double x, void *c) { sasfit_sdst_vctx *a = (sasfit_sdst_vctx *) c; return a->v(x, a->param, DISTRIBUTION_CUMULATIVE) / a->amp; }

#endif

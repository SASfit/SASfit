/*
 * src/plugins/triax_ellip_shell/sasfit_ff_triax_ellip_shell.c
 *
 * Copyright (c) 2008-2009, Paul Scherrer Institute (PSI)
 *
 * This file is part of SASfit.
 *
 * SASfit is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * SASfit is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with SASfit.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 *   Ingo Bressler (ingo.bressler@bam.de)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <gsl/gsl_integration.h>

// define shortcuts for local parameters/variables
#define A	param->p[0]
#define B	param->p[1]
#define C	param->p[2]
#define R0	param->p[3]
#define ALPHA	param->p[4]

/*
 * Carved triaxial ellipsoidal shell (finished 2026-12-11). In the frame of the unit sphere (x/a, y/b, z/c) the
 * object is the shell r0 <= r <= 1 cut to the belt |latitude| <= alpha around the equator (the polar caps beyond the
 * cones of half angle pi/2 - alpha around the c axis are carved away; alpha = pi/2: complete homothetic shell).
 * With q' = (a qx, b qy, c qz) and the multipole expansion of exp(i q'.r) the amplitude is
 *   F = 2 pi a b c (eta_sh - eta_sol) sum_(l even) (-1)^(l/2) (2l+1) P_l(cos beta') B_l int_r0^1 r^2 j_l(|q'| r) dr,
 *   B_l = int_(-sin alpha)^(sin alpha) P_l(x) dx = 2 (P_(l+1)(s) - P_(l-1)(s))/(2l+1), B_0 = 2 sin alpha,
 * cos beta' = q'_z/|q'|; F(0) = Delta_eta 4 pi/3 a b c (1 - r0^3) sin(alpha). Random orientation: mean of F^2 over the
 * octant of directions of q (F depends on cos^2 of the azimuth and is even in qz). All integrals by Gauss-Legendre
 * (16 nodes) on panels of at most 2 rad phase, the series up to l = |q'| + 30.
 * The draft integrated over beta in [0, pi], gamma in [0, 2 pi] without normalisation and with only half the belt.
 */

#define CTES_NGL 16
#define CTES_LMAX 600

static void ctes_gl(scalar lo, scalar hi, int npan, scalar *x, scalar *w)	// npan*CTES_NGL nodes
{
	gsl_integration_glfixed_table *t = gsl_integration_glfixed_table_alloc(CTES_NGL);
	scalar xi, wi, h = (hi-lo)/npan;
	int i, k;
	for (k = 0; k < npan; k++) {
		for (i = 0; i < CTES_NGL; i++) {
			gsl_integration_glfixed_point(lo+k*h, lo+(k+1)*h, i, &xi, &wi, t);
			x[k*CTES_NGL+i] = xi; w[k*CTES_NGL+i] = wi;
		}
	}
	gsl_integration_glfixed_table_free(t);
}

// amplitude / (Delta_eta a b c) for |q'| = qp and cos(beta') = mu
static scalar ctes_amp(scalar qp, scalar mu, scalar r0, scalar alpha, const scalar *Bl, int lmax_all)
{
	scalar *x, *w, *jl, *pl, Rl, sum = 0.0;
	int npan, n, k, l, L;
	if (qp == 0.0) return 4.0*M_PI/3.0*(1.0-r0*r0*r0)*sin(alpha);
	L = (int) qp + 30;
	if (L % 2) L++;
	if (L > lmax_all) L = lmax_all;
	npan = GSL_MAX(1, (int) ceil(qp*(1.0-r0)/2.0));
	n = npan*CTES_NGL;
	x = (scalar *) malloc(n*sizeof(scalar)); w = (scalar *) malloc(n*sizeof(scalar));
	jl = (scalar *) malloc((L+1)*sizeof(scalar)); pl = (scalar *) malloc((L+1)*sizeof(scalar));
	ctes_gl(r0, 1.0, npan, x, w);
	gsl_sf_legendre_Pl_array(L, mu, pl);
	{
		scalar *R = (scalar *) calloc(L+1, sizeof(scalar));
		for (k = 0; k < n; k++) {
			gsl_sf_bessel_jl_steed_array(L, qp*x[k], jl);
			for (l = 0; l <= L; l += 2) R[l] += w[k]*x[k]*x[k]*jl[l];
		}
		for (l = 0; l <= L; l += 2) {
			Rl = R[l];
			sum += ((l/2) % 2 ? -1.0 : 1.0)*(2*l+1)*pl[l]*Bl[l]*Rl;
		}
		free(R);
	}
	free(x); free(w); free(jl); free(pl);
	return 2.0*M_PI*sum;
}

static void ctes_bl(scalar alpha, int lmax, scalar *Bl)
{
	scalar *p = (scalar *) malloc((lmax+2)*sizeof(scalar)), s = sin(alpha);
	int l;
	gsl_sf_legendre_Pl_array(lmax+1, s, p);
	Bl[0] = 2.0*s;
	for (l = 1; l <= lmax; l++) Bl[l] = 2.0*(p[l+1]-p[l-1])/(2*l+1);
	free(p);
}

static scalar ctes_average(scalar q, sasfit_param * param, int amplitude)
{
	scalar *xb, *wb, *xg, *wg, Bl[CTES_LMAX+1], rmax, qx, qy, qz, qp, f, sum = 0.0;
	int nb, ng, i, j;
	rmax = GSL_MAX(A, GSL_MAX(B, C));
	ctes_bl(ALPHA, CTES_LMAX, Bl);
	nb = GSL_MAX(2, (int) ceil(q*rmax*M_PI_2/2.0));
	ng = nb;
	xb = (scalar *) malloc(nb*CTES_NGL*sizeof(scalar)); wb = (scalar *) malloc(nb*CTES_NGL*sizeof(scalar));
	xg = (scalar *) malloc(ng*CTES_NGL*sizeof(scalar)); wg = (scalar *) malloc(ng*CTES_NGL*sizeof(scalar));
	ctes_gl(0.0, M_PI_2, nb, xb, wb);
	ctes_gl(0.0, M_PI_2, ng, xg, wg);
	for (i = 0; i < nb*CTES_NGL; i++) {
		for (j = 0; j < ng*CTES_NGL; j++) {
			qx = A*q*sin(xb[i])*cos(xg[j]);
			qy = B*q*sin(xb[i])*sin(xg[j]);
			qz = C*q*cos(xb[i]);
			qp = sqrt(qx*qx + qy*qy + qz*qz);
			f = ctes_amp(qp, (qp > 0.0) ? qz/qp : 1.0, R0, ALPHA, Bl, CTES_LMAX);
			sum += wb[i]*wg[j]*sin(xb[i])*((amplitude) ? f : f*f);
		}
	}
	free(xb); free(wb); free(xg); free(wg);
	return sum/M_PI_2;
}

#define CTES_CHECKS \
	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q); \
	SASFIT_CHECK_COND1((A <= 0.0), param, "a(%lg) <= 0",A); \
	SASFIT_CHECK_COND1((B <= 0.0), param, "b(%lg) <= 0",B); \
	SASFIT_CHECK_COND1((C <= 0.0), param, "c(%lg) <= 0",C); \
	SASFIT_CHECK_COND1((R0 < 0.0), param, "r0(%lg) < 0",R0); \
	SASFIT_CHECK_COND1((R0 >= 1.0), param, "r0(%lg) >= 1",R0); \
	SASFIT_CHECK_COND1((ALPHA <= 0.0), param, "alpha(%lg) <= 0",ALPHA); \
	SASFIT_CHECK_COND1((ALPHA > M_PI_2), param, "alpha(%lg) > pi/2",ALPHA); \
	SASFIT_CHECK_COND1((q*GSL_MAX(A, GSL_MAX(B, C)) > CTES_LMAX-60), param, "q max(a,b,c) (%lg) too large",q*GSL_MAX(A, GSL_MAX(B, C)))

scalar sasfit_ff_carved_triax_ellip_shell(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	CTES_CHECKS;
	return gsl_pow_2((ETA_SH-ETA_SOL)*A*B*C)*ctes_average(q, param, 0);
}

scalar sasfit_ff_carved_triax_ellip_shell_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	CTES_CHECKS;
	return (ETA_SH-ETA_SOL)*A*B*C*ctes_average(q, param, 1);
}

scalar sasfit_ff_carved_triax_ellip_shell_v(scalar x, sasfit_param * param, int dist)
{
	scalar a = A, b = B, c = C, r0 = R0, al = ALPHA;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid
	switch (dist) {
		case 0: a = x; break;
		case 1: b = x; break;
		case 2: c = x; break;
		case 3: r0 = x; break;
		case 4: al = x; break;
		default: break;
	}
	return 4.0/3.0*M_PI*a*b*c*(1.0-r0*r0*r0)*sin(al);
}

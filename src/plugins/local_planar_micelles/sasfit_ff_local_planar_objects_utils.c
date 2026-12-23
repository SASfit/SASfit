/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */


#include "include/private.h"
#include <sasfit_error_ff.h>

/*
 * Local planar micelles: a planar bilayer (core of thickness L_core, Gaussian chains on both faces) folded into a
 * thin disc, spherical, ellipsoidal or cylindrical unilamellar vesicle (ULV),
 *
 *   I(q) = P'(q) [Nagg^2 rs^2 Fs^2 + Nagg (Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc,
 *
 * Fs = sin(q L_core/2)/(q L_core/2) (core), Fc Debye function of the chains, Scc and Ssc chain-chain and
 * core-chain interference of chains starting at L_core/2 + d Rg from the mid plane (core: sasfit_planar_gauss_chains
 * of libsasfit, DISC+Chains(RW)). P'(q) is the form factor of the infinitely thin mid surface, P'(0) = 1:
 *   disc (diameter D):           2/(qR)^2 (1 - J1(2qR)/(qR)), R = D/2
 *   spherical ULV (radius R):    (sin(qR)/(qR))^2
 *   ellipsoidal ULV (R, eps):    int_0^pi/2 [F(q, a)/F(0, a)]^2 sin(a) da, F the amplitude per thickness of the thin
 *                                spheroidal shell of ff_ellipsoidal_shell_0 (thin limit t -> 0 of the shell between
 *                                (R, R, eps R) and (R+t, R+t, eps R+t), as ThinEllShell; 2026-12-23, was the
 *                                homothetic [sin(q r)/(q r)]^2, r = R sqrt(sin^2(a) + eps^2 cos^2(a)))
 *   cylindrical ULV (R, L):      int_0^pi/2 XI^2 sin(a) da, closed cylinder: XI = R/(R+L) 2 J1(x)/x cos(y)
 *                                + L/(R+L) J0(x) sin(y)/y, x = qR sin(alpha), y = qL cos(alpha)/2
 * (thin-shell amplitudes as ThinSphShell, ThinEllShell and ThinCylShell of libsasfit).
 *
 * Nagg = 2 S nagg chains (S: area of the mid surface, nagg: chains per area and face), each with one core block
 * of volume V_core, so that S L_core (1 - xsolv_core) = Nagg V_core, i.e. L_core (1 - xsolv_core) = 2 nagg V_core.
 * rs = V_core (eta_core - eta_solv), rc = V_brush (eta_brush - eta_solv).
 */

scalar lpm_planar_gauss_chains(scalar q, scalar Lc, scalar Rg, scalar d, scalar Nagg, scalar rc, scalar rs, scalar Pprime)
{
	scalar Fs, Fc, Scc, Ssc, w, cs;

	Fc = sasfit_gauss_fc(q, Rg);
	w = sasfit_rwbrush_w(q, Rg);
	if (q*Lc/2. == 0) {
		Fs = 1.0;
	} else {
		Fs = sin(q*Lc/2.)/(q*Lc/2.);
	}
	cs = cos(q*(Lc/2.+d*Rg));
	Scc = gsl_pow_2(w*cs);
	Ssc = w*Fs*cs;

	return    Pprime*Nagg*Nagg*rs*rs*Fs*Fs
		+        Nagg*rc*rc*Fc
		+ Pprime*Nagg*(Nagg-1.)*((Nagg < 1.) ? 0 : 1)*rc*rc*Scc
		+ Pprime*2.*Nagg*Nagg*rs*rc*Ssc;
}

scalar lpm_surface(int shape, scalar a, scalar b)
{
	scalar e;
	switch (shape) {
	case LPM_DISC:
		return M_PI*a*a/4.0;				// a = D
	case LPM_SPH:
		return 4.0*M_PI*a*a;
	case LPM_ELL:						// spheroid, semi-axes a, a, b*a
		if (b < 1.0) {
			e = sqrt(1.0-b*b);
			return 2.0*M_PI*a*a*(1.0+b*b*gsl_atanh(e)/e);
		} else if (b > 1.0) {
			e = sqrt(1.0-1.0/(b*b));
			return 2.0*M_PI*a*a*(1.0+b*asin(e)/e);
		}
		return 4.0*M_PI*a*a;
	case LPM_CYL:
		return 2.0*M_PI*a*a + 2.0*M_PI*a*b;		// closed cylinder, radius a, length b
	}
	return 0.0;
}

// integrands over the angle a between the symmetry axis and q (in mu = cos(a) the phase of J(qR sin a) is
// singular at mu = 1)
// 2026-12-23: amplitude of the thin spheroidal shell (R, R, eps R) normalised to 1 at q = 0, the thin limit of the
// shell (R, R, eps R) -> (R+t, R+t, eps R+t) of ff_ellipsoidal_shell_0 (as ThinEllShell of libsasfit and the plugin
// thin_objects): [(1 + 2 eps) Phi(x) + 3 eps (eps cos^2 + sin^2)/(sin^2 + eps^2 cos^2) (sin x/x - Phi(x))]/(1 + 2 eps),
// Phi(x) = 3 (sin x - x cos x)/x^3, x = q R sqrt(sin^2 + eps^2 cos^2); series for x < 0.1 (sin x/x - Phi cancels).
// It replaces sin(x)/x, the thin limit of a homothetic shell. Compared with the P' of a thin layer of uniform
// thickness on the spheroid, the old form was up to a factor 2 off near the first minimum; this one is within 3 %
// for 0.5 <= eps <= 1.25 and within about 10 % (eps = 0.3, 2) to 16 % (eps = 3) near the first minimum.
static scalar lpm_ell_core(scalar a, sasfit_param * sub)
{
	scalar q = sub->p[0], R = sub->p[1], eps = sub->p[2], s2, g2, x, x2, phi, w, A;
	s2 = gsl_pow_2(sin(a));
	g2 = s2 + gsl_pow_2(eps*cos(a));
	x = q*R*sqrt(g2);
	if (fabs(x) < 0.1) {
		x2 = x*x;
		phi = 1.0 + x2*(-1.0/10.0 + x2*(1.0/280.0 + x2*(-1.0/15120.0 + x2*(1.0/1330560.0 - x2/172972800.0))));
		w = x2*(-1.0/15.0 + x2*(1.0/210.0 + x2*(-1.0/7560.0 + x2*(1.0/498960.0 - x2/51891840.0))));
	} else {
		phi = 3.0*(sin(x) - x*cos(x))/(x*x*x);
		w = sin(x)/x - phi;
	}
	A = phi + 3.0*eps*(eps*(1.0 - s2) + s2)/(g2*(1.0 + 2.0*eps))*w;
	return A*A*sin(a);
}

static scalar lpm_cyl_core(scalar a, sasfit_param * sub)
{
	scalar q = sub->p[0], R = sub->p[1], H = sub->p[2], x, y, xi;
	x = q*R*sin(a);
	y = q*H*cos(a)/2.0;
	if (R+H == 0.0) return 0.0;
	xi  = R/(R+H) * ((x == 0.0) ? 1.0 : 2.0*gsl_sf_bessel_J1(x)/x) * cos(y);
	xi += H/(R+H) * gsl_sf_bessel_J0(x) * ((y == 0.0) ? 1.0 : sin(y)/y);
	return xi*xi*sin(a);
}

scalar lpm_pprime(scalar q, int shape, scalar a, scalar b, sasfit_param * param)
{
	scalar R, u, res;
	sasfit_param sub;

	if (q == 0.0) return (a > 0.0) ? 1.0 : 0.0;
	switch (shape) {
	case LPM_DISC:
		if (a == 0.0) return 0.0;
		R = 0.5*a;
		u = q*R;
		if (u < 1.0) {	// 2/u^2 (1 - J1(2u)/u) = 2 sum_k>=1 (-1)^(k+1) u^(2k-2)/(k! (k+1)!)
			scalar t = 0.5, s = 0.0;
			int k;
			for (k = 1; k <= 14; k++) {
				s += t;
				t *= -u*u/((k+1.0)*(k+2.0));
			}
			return 2.0*s;
		}
		return 2.0/(u*u) * (1.0-gsl_sf_bessel_J1(2.0*u)/u);
	case LPM_SPH:
		u = q*a;
		if (u == 0.0) return 1.0;
		return gsl_pow_2(sin(u)/u);
	case LPM_ELL:
	case LPM_CYL:
		if (shape == LPM_ELL && b == 1.0) return lpm_pprime(q, LPM_SPH, a, b, param);
		sasfit_init_param(&sub);
		sub.p[0] = q;
		sub.p[1] = a;
		sub.p[2] = b;
		res = sasfit_integrate(0.0, M_PI/2.0, (shape == LPM_ELL) ? lpm_ell_core : lpm_cyl_core, &sub);
		SASFIT_CHECK_SUB_ERR(param, sub);
		return res;
	}
	return 0.0;
}

// core thickness Lc, chains per area and face nagg and core block volume Vc of the parametrisation
static int lpm_core(sasfit_param * param, int variant, scalar *Lc, scalar *nagg, scalar *Vc)
{
	scalar x = 1.0-LPM_XSOLV_CORE;
	switch (variant) {
	case LPM_PLAIN:
		*Lc = param->p[0]; *nagg = param->p[1];
		*Vc = (*nagg > 0.0) ? *Lc*x/(2.0 * *nagg) : 0.0;
		break;
	case LPM_LC:
		*Lc = param->p[0]; *Vc = param->p[1];
		*nagg = (*Vc > 0.0) ? *Lc*x/(2.0 * *Vc) : 0.0;
		break;
	case LPM_NAGG:
		*nagg = param->p[0]; *Vc = param->p[1];
		*Lc = 2.0 * *nagg * *Vc/x;
		break;
	}
	return 0;
}

scalar lpm_local_planar(scalar q, sasfit_param * param, int shape, int variant)
{
	scalar Lc, nagg, Vc, a, b, Nagg, pprime, rs, rc;

	SASFIT_ASSERT_PTR(param);

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((param->p[0] < 0.0), param, "p0(%lg) < 0",param->p[0]);
	SASFIT_CHECK_COND1((variant == LPM_PLAIN && param->p[1] <= 0.0), param, "nagg(%lg) <= 0",param->p[1]);
	SASFIT_CHECK_COND1((variant != LPM_PLAIN && param->p[1] <= 0.0), param, "V_core(%lg) <= 0",param->p[1]);
	SASFIT_CHECK_COND1((LPM_V_BRUSH < 0.0), param, "V_brush(%lg) < 0",LPM_V_BRUSH);
	SASFIT_CHECK_COND1((LPM_RG < 0.0), param, "Rg(%lg) < 0",LPM_RG);
	SASFIT_CHECK_COND1((LPM_XSOLV_CORE < 0.0 || LPM_XSOLV_CORE >= 1.0), param, "xsolv_core(%lg) not in [0,1)",LPM_XSOLV_CORE);
	SASFIT_CHECK_COND1((LPM_SHAPE1 < 0.0), param, "p9(%lg) < 0",LPM_SHAPE1);
	SASFIT_CHECK_COND1((shape == LPM_ELL && LPM_SHAPE2 <= 0.0), param, "epsilon(%lg) <= 0",LPM_SHAPE2);
	SASFIT_CHECK_COND1((shape == LPM_CYL && LPM_SHAPE2 < 0.0), param, "L(%lg) < 0",LPM_SHAPE2);

	lpm_core(param, variant, &Lc, &nagg, &Vc);
	a = LPM_SHAPE1;
	b = (shape == LPM_DISC || shape == LPM_SPH) ? 0.0 : LPM_SHAPE2;

	Nagg = 2.0*lpm_surface(shape, a, b)*nagg;
	pprime = lpm_pprime(q, shape, a, b, param);
	rs = Vc*(LPM_ETA_CORE-LPM_ETA_SOLV);
	rc = LPM_V_BRUSH*(LPM_ETA_BRUSH-LPM_ETA_SOLV);

	return lpm_planar_gauss_chains(q, Lc, LPM_RG, LPM_D, Nagg, rc, rs, pprime);
}

// volume of the core, S L_core; x replaces parameter p[dist]
scalar lpm_local_planar_v(scalar x, sasfit_param * param, int dist, int shape, int variant)
{
	scalar Lc, nagg, Vc, p[MAXPAR];
	int i;

	SASFIT_ASSERT_PTR(param);

	for (i = 0; i < MAXPAR; i++) p[i] = param->p[i];
	if (dist >= 0 && dist < MAXPAR) param->p[dist] = x;
	lpm_core(param, variant, &Lc, &nagg, &Vc);
	Vc = lpm_surface(shape, LPM_SHAPE1, (shape == LPM_DISC || shape == LPM_SPH) ? 0.0 : LPM_SHAPE2)*Lc;
	for (i = 0; i < MAXPAR; i++) param->p[i] = p[i];
	return Vc;
}

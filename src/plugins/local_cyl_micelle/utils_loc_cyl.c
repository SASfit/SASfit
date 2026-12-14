/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// the shortcuts of private.h are not used here
#undef PARAM0
#undef PARAM1
#undef V_BRUSH
#undef ETA_CORE
#undef ETA_BRUSH
#undef ETA_SOLV
#undef XSOLV_CORE
#undef RG
#undef D
#undef H
#undef NAGG
#undef N_AGG
#undef V_CORE
#undef R
#undef Q

/*
 * Local cylindrical micelles (2026-12-11): plugin versions of the libsasfit functions CYL+Chains(RW)
 * (sasfit_ff_cyl_rwbrush*), WORM+Chains(RW) (sasfit_ff_Worm_RWbrush), ROD+Chains(RW) (sasfit_ff_Rod_RWbrush),
 * ROD+R^-a (sasfit_ff_Rod_R_ma_Profile), ROD+Gauss (sasfit_ff_Rod_Gauss_Profile) and ROD+Exp
 * (sasfit_ff_Rod_Exp_Profile), each as plain (R_core, n_agg), _Rc (R_core, V_core) and _nagg variant.
 *
 * Parametrisations (core of radius R, length H, solvent fraction x, n_agg chains per core surface):
 *   plain: Nagg = n_agg S, V_core = pi R^2 H (1-x)/Nagg
 *   _Rc:   Nagg = pi R^2 H (1-x)/V_core
 *   _nagg: rods and worms (S = 2 pi R H): R = 2 n_agg V_core/(1-x), Nagg = n_agg S;
 *          finite cylinder: p0 = Nagg (number of chains), R = sqrt(Nagg V_core/((1-x) pi H))
 *   S = 2 pi R H for rods and worms, 2 pi R H + 2 pi R^2 for the finite cylinder.
 *
 * Differences to the libsasfit functions:
 *   - all: q = 0 is the limit (the rods returned NaN or, very_long_cyl_w_gauss_chains, 1);
 *   - ROD+R^-a: the self term of the corona is normalised to 1 at q = 0, sin(nu atan(qt))/(nu qt (1+q^2t^2)^(nu/2)),
 *     nu = 2(1-alpha) (libsasfit: times Gamma(nu+1)), and the _nagg variant has the self term too;
 *   - ROD+Exp: p[6] is the ratio ro of the corona density at Rc+t and at Rc in all three variants and the core is
 *     dry (libsasfit read xsolv_core from p[6] in the plain variant), Nagg = n_agg S in the _nagg variant
 *     (libsasfit: n_agg H);
 *   - WORM: Kholodenko worm S(q) (R = 0) integrated to x = 3 L/l, for q l/3 > 1 at most to x = 50 (the integrand
 *     then decays like e^-x).
 */

static scalar lcm_debye(scalar q, scalar rg)
{
	return sasfit_gauss_fc(q, rg);
}

// 2 Si(qH)/(qH) - (sin(qH/2)/(qH/2))^2, the orientation average of a thin rod of length H, 1 at q = 0
scalar lcm_rod_pp(scalar q, scalar H)
{
	scalar x = q*H, s, t, x2;
	int k;
	if (x < 0.5) {	// series: sum_k (-1)^k x^(2k) 2/((2k+1)(2k+1)!) - sum (-1)^k x^(2k) 2/((2k+2)!) ... direct below
		// 2 Si(x)/x = 2 sum_k (-1)^k x^(2k)/((2k+1)(2k+1)!)
		// sinc^2(x/2) = (1-cos x)*2/x^2 = 2 sum_k (-1)^k x^(2k)/(2k+2)!
		s = 0.0; x2 = x*x;
		for (k = 0; k < 12; k++) {
			t = 2.0*gsl_pow_int(-x2, k)*(1.0/((2*k+1)*gsl_sf_fact(2*k+1)) - 1.0/gsl_sf_fact(2*k+2));
			s += t;
		}
		return s;
	}
	return 2.0*gsl_sf_Si(x)/x - gsl_pow_2(sin(0.5*x)/(0.5*x));
}

static scalar lcm_jinc2(scalar x)	// 2 J1(x)/x
{
	if (fabs(x) < 1e-4) return 1.0 - x*x/8.0;
	return 2.0*gsl_sf_bessel_J1(x)/x;
}

static scalar lcm_sinc(scalar x)
{
	if (fabs(x) < 1e-4) return 1.0 - x*x/6.0;
	return sin(x)/x;
}

// ---------------------------------------------------------------- Kholodenko worm (sasfit_ff_KholodenkoWorm, R = 0)
static scalar lcm_kholodenko_core(scalar x, sasfit_param * sub)
{
	scalar q = sub->p[0], l = sub->p[1], np = sub->p[2], E, F, fy;
	if (x == 0.0) {
		fy = 1.0;
	} else if (q*l/3.0 == 1.0) {
		fy = x/sinh(x);
	} else if (q < 3.0/l) {
		E = sqrt(1.0-gsl_pow_2(q*l/3.0));
		fy = sinh(E*x)/(E*sinh(x));
	} else {
		F = sqrt(gsl_pow_2(q*l/3.0)-1.0);
		fy = sin(F*x)/(F*sinh(x));
	}
	return 2.0/(3.0*np) * (1.0-x/(3.0*np)) * fy;
}

scalar lcm_kholodenko(scalar q, scalar l, scalar L, sasfit_param * param)
{
	scalar np, res;
	sasfit_param sub;
	if (l <= 0.0 || L <= 0.0) return 1.0;
	np = L/l;
	if (q == 0.0) return 1.0;
	sasfit_init_param(&sub);
	sub.p[0] = q; sub.p[1] = l; sub.p[2] = np;
	// for q l/3 > 1 the integrand decays like e^-x: up to x = 50 is enough
	res = sasfit_integrate(0.0, (q*l/3.0 > 1.0) ? GSL_MIN(3.0*np, 50.0) : 3.0*np, lcm_kholodenko_core, &sub);
	SASFIT_CHECK_SUB_ERR(param, sub);
	return res;
}

// ---------------------------------------------------------------- core parametrisation of rods and worms
static void lcm_rod_core(int variant, scalar p0, scalar p1, scalar x, scalar H, scalar *Rc, scalar *Nagg, scalar *Vc)
{
	switch (variant) {
	case LCM_PLAIN:
		*Rc = p0;
		*Nagg = p1*2.0*M_PI*p0*H;
		*Vc = (*Nagg > 0.0) ? M_PI*p0*p0*H*(1.0-x)/(*Nagg) : 0.0;
		break;
	case LCM_RC:
		*Rc = p0; *Vc = p1;
		*Nagg = M_PI*p0*p0*H*(1.0-x)/p1;
		break;
	default:
		*Vc = p1;
		*Rc = 2.0*p0*p1/(1.0-x);
		*Nagg = p0*2.0*M_PI*(*Rc)*H;
		break;
	}
}

// long cylinder (thin-rod average Pp) with Gaussian chains (sasfit_ff_very_long_cyl_w_gauss_chains)
static scalar lcm_long_cyl_chains(scalar q, scalar Pp, scalar Rc, scalar Rg, scalar d, scalar Nagg,
				  scalar r_core, scalar r_chain)
{
	scalar w, Fc, J, J0, Pcs;
	w = sasfit_rwbrush_w(q, Rg);
	Fc = lcm_debye(q, Rg);
	J = lcm_jinc2(q*Rc);
	J0 = gsl_sf_bessel_J0(q*(Rc+d*Rg));
	Pcs = gsl_pow_2(r_core*J)
	    + Nagg*(Nagg-1.0)*r_chain*r_chain*gsl_pow_2(w*J0)*((Nagg < 1.0) ? 0 : 1)
	    + 2.0*Nagg*r_chain*r_core*w*J*J0;
	return Pp*Pcs + r_chain*r_chain*Nagg*Fc;
}

#define LCM_CHECK_COMMON \
	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q); \
	SASFIT_CHECK_COND1((param->p[0] < 0.0), param, "p0(%lg) < 0",param->p[0]); \
	SASFIT_CHECK_COND1((param->p[1] < 0.0), param, "p1(%lg) < 0",param->p[1]); \
	SASFIT_CHECK_COND1((param->p[2] < 0.0), param, "V_brush(%lg) < 0",param->p[2])

// ---------------------------------------------------------------- WORM+Chains(RW): p = [., ., V_brush, eta_core,
// eta_brush, eta_solv, xsolv_core, Rg, l, L]
scalar lcm_worm_chains(scalar q, sasfit_param * param, int variant)
{
	scalar Rc, Nagg, Vc, x, L, r_core, r_chain;
	SASFIT_ASSERT_PTR(param);
	LCM_CHECK_COMMON;
	x = param->p[6]; L = param->p[9];
	SASFIT_CHECK_COND1((param->p[7] < 0.0), param, "Rg(%lg) < 0",param->p[7]);
	SASFIT_CHECK_COND1((x < 0.0 || x >= 1.0), param, "xsolv_core(%lg) not in [0,1)",x);
	SASFIT_CHECK_COND1((L <= 0.0), param, "L(%lg) <= 0",L);
	SASFIT_CHECK_COND1((variant != LCM_PLAIN && param->p[1] <= 0.0), param, "V_core(%lg) <= 0",param->p[1]);
	lcm_rod_core(variant, param->p[0], param->p[1], x, L, &Rc, &Nagg, &Vc);
	if (Nagg == 0.0) return 0.0;
	r_core  = Nagg*Vc*(param->p[3]-param->p[5]);
	r_chain = param->p[2]*(param->p[4]-param->p[5]);
	return lcm_long_cyl_chains(q, lcm_kholodenko(q, param->p[8], L, param), Rc, param->p[7], 1.0, Nagg,
				   r_core, r_chain);
}

// ---------------------------------------------------------------- CYL+Chains(RW) (finite cylinder, average over
// the orientation): p = [., ., V_brush, eta_core, eta_brush, eta_solv, xsolv_core, Rg, d, H]
static scalar lcm_xi(scalar q, scalar R, scalar H, scalar a)
{
	scalar xR = q*R*sin(a), xH = q*H*cos(a)/2.0;
	if (R+H == 0.0) return 0.0;
	return R/(R+H)*lcm_jinc2(xR)*cos(xH) + H/(R+H)*gsl_sf_bessel_J0(xR)*lcm_sinc(xH);
}

static scalar lcm_psi(scalar q, scalar R, scalar H, scalar a)
{
	return lcm_jinc2(q*R*sin(a))*lcm_sinc(q*H*cos(a)/2.0);
}

// sub: q, R, H, Rg, d, which (0: Psi^2, 1: (w XI)^2, 2: w Psi XI)
static scalar lcm_cyl_core(scalar a, sasfit_param * sub)
{
	scalar q = sub->p[0], R = sub->p[1], H = sub->p[2], rg = sub->p[3], d = sub->p[4], w;
	int which = (int) sub->p[5];
	w = sasfit_rwbrush_w(q, rg);
	if (which == 0) return gsl_pow_2(lcm_psi(q, R, H, a))*sin(a);
	if (which == 1) return gsl_pow_2(w*lcm_xi(q, R+d*rg, H+2.0*d*rg, a))*sin(a);
	return w*lcm_psi(q, R, H, a)*lcm_xi(q, R+d*rg, H+2.0*d*rg, a)*sin(a);
}

scalar lcm_cyl_chains(scalar q, sasfit_param * param, int variant)
{
	scalar R, Nagg, Vc, x, H, rg, d, r_core, r_chain, s, i0, i1, i2;
	sasfit_param sub;
	SASFIT_ASSERT_PTR(param);
	LCM_CHECK_COMMON;
	x = param->p[6]; rg = param->p[7]; d = param->p[8]; H = param->p[9];
	SASFIT_CHECK_COND1((rg < 0.0), param, "Rg(%lg) < 0",rg);
	SASFIT_CHECK_COND1((x < 0.0 || x >= 1.0), param, "xsolv_core(%lg) not in [0,1)",x);
	SASFIT_CHECK_COND1((H < 0.0), param, "H(%lg) < 0",H);
	SASFIT_CHECK_COND1((variant != LCM_PLAIN && param->p[1] <= 0.0), param, "V_core(%lg) <= 0",param->p[1]);
	switch (variant) {
	case LCM_PLAIN:
		R = param->p[0];
		s = 2.0*M_PI*R*H + 2.0*M_PI*R*R;
		Nagg = param->p[1]*s;
		Vc = (Nagg > 0.0) ? M_PI*R*R*H*(1.0-x)/Nagg : 0.0;
		break;
	case LCM_RC:
		R = param->p[0]; Vc = param->p[1];
		Nagg = M_PI*R*R*H*(1.0-x)/Vc;
		break;
	default:
		SASFIT_CHECK_COND1((H <= 0.0), param, "H(%lg) <= 0",H);
		Nagg = param->p[0]; Vc = param->p[1];
		R = sqrt(Nagg*Vc/((1.0-x)*M_PI*H));
		break;
	}
	r_core  = Nagg*Vc*(param->p[3]-param->p[5]);
	r_chain = param->p[2]*(param->p[4]-param->p[5]);
	sasfit_init_param(&sub);
	sub.p[0] = q; sub.p[1] = R; sub.p[2] = H; sub.p[3] = rg; sub.p[4] = d;
	if (q == 0.0) {
		i0 = i1 = i2 = 1.0;
	} else {
		sub.p[5] = 0; i0 = sasfit_integrate(0.0, M_PI_2, lcm_cyl_core, &sub);
		sub.p[5] = 1; i1 = sasfit_integrate(0.0, M_PI_2, lcm_cyl_core, &sub);
		sub.p[5] = 2; i2 = sasfit_integrate(0.0, M_PI_2, lcm_cyl_core, &sub);
		SASFIT_CHECK_SUB_ERR(param, sub);
	}
	return r_core*r_core*i0 + Nagg*r_chain*r_chain*lcm_debye(q, rg)
	     + Nagg*(Nagg-1.0)*r_chain*r_chain*i1*((Nagg < 1.0) ? 0 : 1)
	     + 2.0*Nagg*r_core*r_chain*i2;
}

// ---------------------------------------------------------------- rods: chains and radial corona profiles
// sub: q, Rc, kind, a, b, c
static scalar lcm_profile_core(scalar r, sasfit_param * sub)
{
	scalar q = sub->p[0], Rc = sub->p[1], a = sub->p[3], b = sub->p[4], c = sub->p[5], phi, arg;
	int kind = (int) sub->p[2];
	switch (kind) {
	case LCM_RMA:		// a = alpha
		phi = pow(r, -a);
		break;
	case LCM_GAUSS:		// a = t, b = sigma
		phi = (r < Rc+a) ? 1.0 : exp(-0.5*gsl_pow_2((r-(Rc+a))/b));
		break;
	default:		// LCM_EXP: a = ro, b = t, c = alpha
		arg = (r-Rc)/b;
		if (c < 0) phi = 1.0+(a-1.0)*arg*exp((1.0-arg)*c);
		else       phi = a+(1.0-a)*(1.0-arg)*exp(-arg*c);
		break;
	}
	return phi*2.0*M_PI*r*((q == 0.0) ? 1.0 : gsl_sf_bessel_J0(q*r));
}

// self term of the corona of ROD+R^-a, normalised: sin(nu atan(x))/(nu x (1+x^2)^(nu/2)), nu = 2(1-alpha), x = qt
static scalar lcm_rma_local(scalar x, scalar alpha)
{
	scalar nu = 2.0*(1.0-alpha);
	if (x == 0.0) return 1.0;
	if (fabs(nu) < 1e-12) return atan(x)/x;
	return sin(nu*atan(x))/(nu*x*pow(1.0+x*x, 0.5*nu));
}

scalar lcm_rod_profile(scalar q, sasfit_param * param, int profile, int variant)
{
	scalar Rc, Nagg, Vc, x, H, b_c, b_sh, Fc, Fsh, Pp, Plocal, Pcs, rmax, f0;
	sasfit_param sub;
	SASFIT_ASSERT_PTR(param);
	LCM_CHECK_COMMON;
	H = param->p[9];
	SASFIT_CHECK_COND1((H <= 0.0), param, "H(%lg) <= 0",H);
	SASFIT_CHECK_COND1((variant != LCM_PLAIN && param->p[1] <= 0.0), param, "V_core(%lg) <= 0",param->p[1]);
	x = (profile == LCM_EXP) ? 0.0 : param->p[6];
	SASFIT_CHECK_COND1((x < 0.0 || x >= 1.0), param, "xsolv_core(%lg) not in [0,1)",x);
	lcm_rod_core(variant, param->p[0], param->p[1], x, H, &Rc, &Nagg, &Vc);
	if (Nagg == 0.0 || Rc == 0.0) return 0.0;
	b_c  = Vc*(param->p[3]-param->p[5]);
	b_sh = param->p[2]*(param->p[4]-param->p[5]);
	Pp = lcm_rod_pp(q, H);
	if (profile == LCM_CHAINS) {
		SASFIT_CHECK_COND1((param->p[7] < 0.0), param, "Rg(%lg) < 0",param->p[7]);
		return lcm_long_cyl_chains(q, Pp, Rc, param->p[7], param->p[8], Nagg, Nagg*b_c, b_sh);
	}
	sasfit_init_param(&sub);
	sub.p[1] = Rc; sub.p[2] = profile;
	switch (profile) {
	case LCM_RMA:	// p7 = alpha, p8 = t
		SASFIT_CHECK_COND1((param->p[8] < 0.0), param, "t(%lg) < 0",param->p[8]);
		sub.p[3] = param->p[7];
		rmax = Rc+param->p[8];
		Plocal = lcm_rma_local(q*param->p[8], param->p[7]);
		break;
	case LCM_GAUSS:	// p7 = t, p8 = sigma
		SASFIT_CHECK_COND1((param->p[7] < 0.0), param, "t(%lg) < 0",param->p[7]);
		SASFIT_CHECK_COND1((param->p[8] < 0.0), param, "sigma(%lg) < 0",param->p[8]);
		sub.p[3] = param->p[7]; sub.p[4] = param->p[8];
		rmax = Rc+param->p[7]+4.0*param->p[8];
		Plocal = lcm_rod_pp(q, param->p[7]+2.0*param->p[8]);
		break;
	default:	// LCM_EXP: p6 = ro, p7 = t, p8 = alpha
		SASFIT_CHECK_COND1((param->p[7] < 0.0), param, "t(%lg) < 0",param->p[7]);
		sub.p[3] = param->p[6]; sub.p[4] = param->p[7]; sub.p[5] = param->p[8];
		rmax = Rc+param->p[7];
		Plocal = lcm_rod_pp(q, param->p[7]);
		break;
	}
	Fc = lcm_jinc2(q*Rc);
	if (b_sh == 0.0 || rmax == Rc) {
		Fsh = 0.0;
	} else {
		sub.p[0] = 0.0;
		f0 = sasfit_integrate(Rc, rmax, lcm_profile_core, &sub);
		sub.p[0] = q;
		Fsh = (q == 0.0) ? 1.0 : sasfit_integrate(Rc, rmax, lcm_profile_core, &sub)/f0;
		SASFIT_CHECK_SUB_ERR(param, sub);
	}
	Pcs = Nagg*Nagg*b_c*b_c*Fc*Fc
	    + Nagg*(Nagg-1.0)*b_sh*b_sh*Fsh*Fsh*((Nagg < 1.0) ? 0 : 1)
	    + 2.0*Nagg*Nagg*b_c*b_sh*Fc*Fsh;
	return Pp*Pcs + Nagg*b_sh*b_sh*Plocal;
}

// core volume pi R^2 H (H: p[9], length of the rod or contour length of the worm); x replaces p[dist]
scalar lcm_volume(scalar xv, sasfit_param * param, int dist, int shape, int variant)  // shape: -1 finite cylinder, else LCM_CHAINS (rods, worms), LCM_RMA, ...
{
	scalar p[MAXPAR], Rc, Nagg, Vc, H, x;
	int i;
	SASFIT_ASSERT_PTR(param);
	for (i = 0; i < MAXPAR; i++) p[i] = param->p[i];
	if (dist >= 0 && dist < MAXPAR) p[dist] = xv;
	H = p[9];
	x = (shape == LCM_EXP) ? 0.0 : p[6];
	if (shape == -1) {	// finite cylinder
		if (variant == LCM_NAGG) {
			if (H <= 0.0) return 0.0;
			Rc = sqrt(p[0]*p[1]/((1.0-x)*M_PI*H));
		} else {
			Rc = p[0];
		}
	} else {
		lcm_rod_core(variant, p[0], p[1], x, H, &Rc, &Nagg, &Vc);
	}
	return M_PI*Rc*Rc*H;
}

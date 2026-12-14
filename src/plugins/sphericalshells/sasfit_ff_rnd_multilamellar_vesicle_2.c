/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables

// implemented 2026-12-11 as plugin version of RNDMultiLamellarVesicle2 of libsasfit
// p = [t_sh, sigma_tsh, R_c, sigma_Rc, n, sigma_n, t_sol, sigma_tsol, Dt_sol, Delta_eta]
// N shells, shell i of thickness tsh_i between R_i and R_i + tsh_i, R_{i+1} = R_i + tsh_i + DR_i (solvent layer
// DR_i); the centres of successive shells are displaced in random directions by distances uniform in
// [0, Dt_sol DR_i] (Dt_sol > 0) or by the fixed distance |Dt_sol| DR_i (Dt_sol <= 0). The displacements are
// averaged exactly (characteristic function of the random walk): I = sum_ij F_i F_j prod_{k=i+1..j} D_k,
// D_k = Si(q a_k)/(q a_k) resp. sin(q a_k)/(q a_k), F_i = Delta_eta (K(R_i+tsh_i) - K(R_i)).
// Distributions (as libsasfit): N = (int) of a lognormal variable (median n, width sigma_n, 1 <= N <= 200),
// R_0 lognormal (median R_c, width sigma_Rc), tsh_i and DR_i Gauss (t_sh, sigma_tsh), (t_sol, sigma_tsol)
// truncated to positive values.
// sigma_tsh = sigma_tsol = 0: deterministic (sum over N with its probabilities, Gauss-Hermite in ln R_0);
// otherwise Monte Carlo over MLV2_NAV (or SASfit's iter_4_mc if larger) configurations with a fixed seed, so that
// the result is reproducible and smooth in q.

#define T_SH	param->p[0]
#define S_TSH	param->p[1]
#define R_C2	param->p[2]
#define S_RC	param->p[3]
#define NL	param->p[4]
#define S_N	param->p[5]
#define T_SOL	param->p[6]
#define S_TSOL	param->p[7]
#define DT_SOL	param->p[8]
#define DETA	param->p[9]

#define MLV2_NMAX 200
#define MLV2_NAV 1000
#define MLV2_SEED 20261211

// cumulative intensities S[N-1] of the first N shells for given radii/thicknesses
static void mlv2_cumulative(scalar q, int nmax, const scalar *Ri, const scalar *tsh, const scalar *dr,
			    scalar dt_sol, scalar deta, scalar *S)
{
	scalar F, Fprev = 0.0, G = 0.0, s = 0.0, D;
	int i;
	for (i = 0; i < nmax; i++) {
		F = mlv_k(q, Ri[i]+tsh[i], deta) - mlv_k(q, Ri[i], deta);
		if (i > 0) {
			D = mlv_step(q, dt_sol*dr[i-1], dt_sol <= 0.0);
			G = D*(G + Fprev);
		}
		s += F*F + 2.0*F*G;
		S[i] = s;
		Fprev = F;
	}
}

static scalar mlv2_pn(int N, scalar n, scalar sn)	// P(N <= X < N+1), X lognormal(median n, width sn)
{
	return gsl_cdf_ugaussian_P((log(N+1.0)-log(n))/sn) - gsl_cdf_ugaussian_P((log((scalar) N)-log(n))/sn);
}

scalar sasfit_ff_rnd_multilamellar_vesicle_2(scalar q, sasfit_param * param)
{
	scalar Ri[MLV2_NMAX], tsh[MLV2_NMAX], dr[MLV2_NMAX], S[MLV2_NMAX], pn[MLV2_NMAX];
	scalar xr[24], wr[24], sum, sw, psum, R0;
	int i, k, N, nmax, nr, nav, iav;
	gsl_rng *rng;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R_C2 <= 0.0), param, "R_c(%lg) <= 0",R_C2);
	SASFIT_CHECK_COND1((S_RC < 0.0), param, "s_Rc(%lg) < 0",S_RC);
	SASFIT_CHECK_COND1((T_SOL < 0.0), param, "t_sol(%lg) < 0",T_SOL);
	SASFIT_CHECK_COND1((S_TSOL < 0.0), param, "s_tsol(%lg) < 0",S_TSOL);
	SASFIT_CHECK_COND1((T_SH < 0.0), param, "t_sh(%lg) < 0",T_SH);
	SASFIT_CHECK_COND1((S_TSH < 0.0), param, "s_tsh(%lg) < 0",S_TSH);
	SASFIT_CHECK_COND1((NL < 1.0), param, "n(%lg) < 1",NL);
	SASFIT_CHECK_COND1((NL > 100.0), param, "n(%lg) > 100",NL);
	SASFIT_CHECK_COND1((S_N < 0.0), param, "s_n(%lg) < 0",S_N);
	SASFIT_CHECK_COND1((S_TSH > 0.0 && T_SH <= 0.0), param, "t_sh(%lg) <= 0 with s_tsh > 0",T_SH);

	if (S_TSH == 0.0 && S_TSOL == 0.0) {
		// probabilities of N
		if (S_N == 0.0) {
			nmax = (int) NL;
			for (i = 0; i < nmax; i++) pn[i] = 0.0;
			pn[nmax-1] = 1.0;
		} else {
			nmax = MLV2_NMAX;
			psum = 0.0;
			for (i = 0; i < nmax; i++) { pn[i] = mlv2_pn(i+1, NL, S_N); psum += pn[i]; }
			for (i = 0; i < nmax; i++) pn[i] /= psum;
		}
		nr = mlv_gauss_nodes(log(R_C2), S_RC, xr, wr);
		sum = 0.0;
		for (k = 0; k < nr; k++) {
			R0 = exp(xr[k]);
			for (i = 0; i < nmax; i++) {
				tsh[i] = T_SH; dr[i] = T_SOL;
				Ri[i] = R0 + i*(T_SH+T_SOL);
			}
			mlv2_cumulative(q, nmax, Ri, tsh, dr, DT_SOL, DETA, S);
			for (i = 0; i < nmax; i++) sum += wr[k]*pn[i]*S[i];
		}
		return sum;
	}

	nav = MLV2_NAV;
	if (sasfit_eps_get_iter_4_mc() > nav) nav = (int) sasfit_eps_get_iter_4_mc();
	rng = gsl_rng_alloc(gsl_rng_mt19937);
	gsl_rng_set(rng, MLV2_SEED);
	sum = 0.0; sw = 0.0;
	for (iav = 0; iav < nav; iav++) {
		if (S_N == 0.0) {
			N = (int) NL;
		} else {
			do { N = (int) gsl_ran_lognormal(rng, log(NL), S_N); } while (N > MLV2_NMAX || N < 1);
		}
		R0 = (S_RC == 0.0) ? R_C2 : gsl_ran_lognormal(rng, log(R_C2), S_RC);
		for (i = 0; i < N; i++) {
			if (S_TSH == 0.0) tsh[i] = T_SH;
			else do { tsh[i] = T_SH + gsl_ran_gaussian(rng, S_TSH); } while (tsh[i] <= 0.0);
			if (S_TSOL == 0.0) dr[i] = T_SOL;
			else do { dr[i] = T_SOL + gsl_ran_gaussian(rng, S_TSOL); } while (dr[i] < 0.0);
		}
		Ri[0] = R0;
		for (i = 1; i < N; i++) Ri[i] = Ri[i-1] + tsh[i-1] + dr[i-1];
		mlv2_cumulative(q, N, Ri, tsh, dr, DT_SOL, DETA, S);
		sum += S[N-1]; sw += 1.0;
	}
	gsl_rng_free(rng);
	return sum/sw;
}

scalar sasfit_ff_rnd_multilamellar_vesicle_2_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no amplitude (incoherent average over the displacements)
	return 0.0;
}

scalar sasfit_ff_rnd_multilamellar_vesicle_2_v(scalar q, sasfit_param * param, int dist)
{
	scalar p[MAXPAR], r;
	int i, N;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	for (i = 0; i < MAXPAR; i++) p[i] = param->p[i];
	if (dist >= 0 && dist < MAXPAR) p[dist] = q;
	// sphere of the outermost shell at the median values
	N = (int) p[4];
	r = p[2] + N*p[0] + (N-1)*p[6];
	return 4.0/3.0*M_PI*r*r*r;
}

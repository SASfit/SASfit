/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define R_C	param->p[0]

// implemented 2026-12-11 as plugin version of RNDMultiLamellarVesicle of libsasfit
// p = [R_c, t_sh, t_sol, Dt_sol, eta_sh, eta_sol, n, sigma_Rc, sigma_tsol]
// N = (int) n shells of thickness t_sh separated by solvent layers t, shell i between R_i = R + i (t_sh + t) and
// R_i + t_sh; the centres of successive shells are displaced in random directions by distances uniform in
// [0, |Dt_sol| t]. The average over the displacements is exact (characteristic function of a random walk),
//   I = sum_ij F_i F_j D^|i-j|,  F_i = K(R_i+t_sh, eta_sh-eta_sol) - K(R_i, eta_sh-eta_sol),  D = Si(q a)/(q a),
// a = |Dt_sol| t, and is averaged over R ~ Gauss(R_c, sigma_Rc) and t ~ Gauss(t_sol, sigma_tsol) (Gauss-Hermite,
// 24 nodes each, nodes with R < 0 or t < 0 dropped).
// libsasfit (Monte Carlo) used the solvent thickness t as shell thickness in the radii, drew the displacements of
// configuration l but used those of index k, and truncated the Gauss averages at +-2 sigma without renormalisation.

#define T_SH	param->p[1]
#define T_SOL	param->p[2]
#define DT_SOL	param->p[3]
#define ETA_SH	param->p[4]
#define ETA_SOL	param->p[5]
#define NL	param->p[6]
#define S_RC	param->p[7]
#define S_TSOL	param->p[8]


static scalar mlv1_sum(scalar q, scalar R, scalar tsh, scalar t, scalar a, int N, scalar deta)
{
	scalar D, F, Fprev = 0.0, G = 0.0, S = 0.0, Ri;
	int i;
	D = mlv_step(q, a, 0);
	for (i = 0; i < N; i++) {
		Ri = R + i*(tsh+t);
		F = mlv_k(q, Ri+tsh, deta) - mlv_k(q, Ri, deta);
		if (i > 0) G = D*(G + Fprev);
		S += F*F + 2.0*F*G;
		Fprev = F;
	}
	return S;
}

scalar sasfit_ff_rnd_multilamellar_vesicle(scalar q, sasfit_param * param)
{
	scalar xr[24], wr[24], xt[24], wt[24], sw, s, R, t;
	int nr, nt, i, j, N;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R_C < 0.0), param, "R_c(%lg) < 0",R_C);
	SASFIT_CHECK_COND1((T_SH < 0.0), param, "t_sh(%lg) < 0",T_SH);
	SASFIT_CHECK_COND1((T_SOL < 0.0), param, "t_sol(%lg) < 0",T_SOL);
	SASFIT_CHECK_COND1((fabs(DT_SOL) > 1.0), param, "|Dt_sol|(%lg) > 1",DT_SOL);
	SASFIT_CHECK_COND1((NL < 1.0), param, "n(%lg) < 1",NL);
	SASFIT_CHECK_COND1((NL > 1000.0), param, "n(%lg) > 1000",NL);
	SASFIT_CHECK_COND1((S_RC < 0.0), param, "sigma_Rc(%lg) < 0",S_RC);
	SASFIT_CHECK_COND1((S_TSOL < 0.0), param, "sigma_tsol(%lg) < 0",S_TSOL);

	N = (int) NL;
	nr = mlv_gauss_nodes(R_C, S_RC, xr, wr);
	nt = mlv_gauss_nodes(T_SOL, S_TSOL, xt, wt);
	s = 0.0; sw = 0.0;
	for (i = 0; i < nr; i++) {
		for (j = 0; j < nt; j++) {
			R = xr[i]; t = xt[j];
			if (R < 0.0 || t < 0.0) continue;
			s  += wr[i]*wt[j]*mlv1_sum(q, R, T_SH, t, DT_SOL*t, N, ETA_SH-ETA_SOL);
			sw += wr[i]*wt[j];
		}
	}
	return (sw > 0.0) ? s/sw : 0.0;
}

scalar sasfit_ff_rnd_multilamellar_vesicle_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no amplitude (incoherent average over the displacements)
	return 0.0;
}

scalar sasfit_ff_rnd_multilamellar_vesicle_v(scalar q, sasfit_param * param, int dist)
{
	scalar p[MAXPAR], r;
	int i;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	for (i = 0; i < MAXPAR; i++) p[i] = param->p[i];
	if (dist >= 0 && dist < MAXPAR) p[dist] = q;
	// sphere of the outermost shell
	r = p[0] + ((int) p[6])*p[1] + (((int) p[6])-1)*p[2];
	return 4.0/3.0*M_PI*r*r*r;
}

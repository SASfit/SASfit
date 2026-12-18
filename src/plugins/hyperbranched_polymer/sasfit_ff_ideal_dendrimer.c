/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

// doi: 10.1063/5.0160446.
// M. Jura and M. Bishop,
// “The scattering functions of ideal tri-functional comb and dendrimer polymers,”
// The Journal of Chemical Physics,
// vol. 159, no. 3, Jul. 2023,

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <math.h>


// define shortcuts for local parameters/variables
#define RG	    param->p[0]
#define DUMMY	param->p[1]
#define G       param->p[2]
#define I0	    param->p[3]


/*
 * Ideal tri-functional dendrimer with GEN branching shells (Burchard, Kajiwara & Nerger 1982): n = 3(2^GEN - 1)
 * Gaussian segments of equal length, u = (q a)^2 with a the radius of gyration of the linear chain made of all n
 * segments, v = u/n the Debye variable of one segment. Summed over all pairs of segments,
 *     I/I0 = [2 n g(v) + h(v)^2 sum_d N_d exp(-d v)] / n^2,
 * N_d = number of ordered pairs of different segments with d segments between them (the path counts of Jura &
 * Bishop 2023, J. Chem. Phys. 159, 034906, Table I). All terms are positive (no cancellation).
 * 2026-12-18: replaces the tables of 2026-11-24 (closed forms of generations 1-9), which skipped the dendrimer
 * with 45 segments: g = 4 ... 9 were the dendrimers with 5 ... 10 shells. GEN = 0 is the linear chain (Debye).
 */
#define DENDRIMER_GMAX 10

static scalar dendrimer_gen(scalar u, int gen)
{
	scalar n, v, hv, s;
	int li, lj, m;
	if (gen == 0) return 2.0*hbp_g(u);
	n = 3.0*(ldexp(1.0, gen) - 1.0);
	v = u/n;
	hv = hbp_h(v);
	s = 0.0;
	for (li = 1; li <= gen; li++) {
		for (lj = 1; lj <= gen; lj++) {
			// j in the subtree below segment i (both orders)
			if (lj > li) s += 6.0*ldexp(1.0, lj-1)*exp(-(lj-li-1)*v);
			// i and j on different branches of the core
			s += 6.0*ldexp(1.0, li+lj-2)*exp(-(li+lj-2)*v);
			// i and j below different children of a branch point in shell m
			for (m = 1; m < GSL_MIN(li, lj); m++) s += 3.0*ldexp(1.0, li+lj-m-2)*exp(-(li+lj-2*m-2)*v);
		}
	}
	return (2.0*n*hbp_g(v) + hv*hv*s)/(n*n);
}

scalar sasfit_ff_ideal_dendrimer(scalar q, sasfit_param * param)
{
    scalar X,u,w,res;
    int gl;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((RG <= 0.0), param, "Rg(%lg) <= 0",RG); // modify condition to your needs
	SASFIT_CHECK_COND1((G < 0.0), param, "g(%lg) < 0",G); // modify condition to your needs
	SASFIT_CHECK_COND1((G > 10.0), param, "g(%lg) > 10",G); // modify condition to your needs

    X= q*RG;
    u=X*X;
    gl = (int) floor(G);
    if (gl > DENDRIMER_GMAX) gl = DENDRIMER_GMAX;
    w = G-gl;
    res = dendrimer_gen(u, gl);
    if (w > 0.0) res = (1-w)*res + w*dendrimer_gen(u, gl+1);
    return I0*res;
}

scalar sasfit_ff_ideal_dendrimer_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_ideal_dendrimer_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


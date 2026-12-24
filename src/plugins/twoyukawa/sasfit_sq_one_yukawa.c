/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define R	param->p[0]
#define K1	param->p[1]
#define LAMBDA1	param->p[2]


#define PHI	param->p[5]
#define MOLARITY	param->p[6]

#define MAXSTORE 12

// 2026-12-13: all parameters are read into local variables. The old code wrote phi, the molarity and the clipped K
// back into param->p (after the first call phi followed R^3 through the stored molarity) and kept its cache and
// the solution index in shared static variables; the cache is now per thread.
typedef struct { double Z, K, phi, a, b, c, d; } oneyukawa_cache_entry;

scalar sasfit_sq_one_yukawa(scalar q, sasfit_param * param)
{
    static SASFIT_THREAD_LOCAL oneyukawa_cache_entry cache[MAXSTORE];
    static SASFIT_THREAD_LOCAL int ncache = 0, next = 0;
    scalar phi, Z, K;
    double a, b, c, d;
    int i, ok;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "R(%lg) < 0",R);
	SASFIT_CHECK_COND1((LAMBDA1 <= 0.0), param, "lambda(%lg) <= 0",LAMBDA1);
	SASFIT_CHECK_COND1((MOLARITY < 0.0), param, "molarity(%lg) < 0",MOLARITY);

	if (MOLARITY > 0) {
        phi = 4./3.*M_PI*gsl_pow_3(R)*GSL_CONST_NUM_AVOGADRO*MOLARITY*1e-24;
	} else {
	    phi = fabs(PHI);
	}
	if (phi==0) return 1;
	Z = 1./LAMBDA1;
	K = K1;
    if (fabs(Z) < 0.001) Z = 0.001;			// values near zero are very bad for the calculation
	if (fabs(K) < 1e-4) K = (K < 0) ? -1e-4 : 1e-4;	// keeps the sign (was +0.001 for any small K); 2026-12-23: 1e-4 (was 1e-3)

    for (i=0;i<ncache;i++) {
        if (cache[i].K == K && cache[i].Z == Z && cache[i].phi == phi) {
            return SqOneYukawa(q*R*2.0, Z, K, phi, cache[i].a, cache[i].b, cache[i].c, cache[i].d);
        }
    }
    ok = Y_SolveEquations( Z, K, phi, &a, &b, &c, &d, 0 );
	SASFIT_CHECK_COND1((ok==0), param, "Could not solve the equations for this set of parameters, ok(%d)\n",ok);
    cache[next].Z = Z; cache[next].K = K; cache[next].phi = phi;
    cache[next].a = a; cache[next].b = b; cache[next].c = c; cache[next].d = d;
    next = (next+1) % MAXSTORE;
    if (ncache < MAXSTORE) ncache++;
	return SqOneYukawa(q*R*2.0, Z, K, phi, a, b, c, d);
}

scalar sasfit_sq_one_yukawa_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_one_yukawa_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


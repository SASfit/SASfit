/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define R	param->p[0]
#define PK1	param->p[1]
#define LAMBDA1	param->p[2]
#define PK2	param->p[3]
#define LAMBDA2	param->p[4]
#define PHI	param->p[5]
#define MOLARITY	param->p[6]

#define MAXSTORE 16

// 2026-12-13: all parameters are read into local variables. The old code swapped K1 and K2 inside param->p when
// lambda1 > lambda2 (so every second call with the same parameter block paired K and Z wrongly and failed), wrote
// phi and the molarity back (phi then followed R^3), and kept its cache in shared static variables; the cache
// is now per thread.
typedef struct { double Z1, Z2, K1, K2, phi, a, b, c1, c2, d1, d2; } twoyukawa_cache_entry;

/* Z, K from lambda, K with the clipping and ordering of the solver (Z1 > Z2); shared with sq_two_yukawa_gr */
int twoyukawa_reduced_params(sasfit_param * param, scalar *phi, scalar *Z1, scalar *Z2, scalar *K1, scalar *K2)
{
    scalar tmp;
	if (MOLARITY > 0) {
        *phi = 4./3.*M_PI*gsl_pow_3(R)*GSL_CONST_NUM_AVOGADRO*MOLARITY*1e-24;
	} else {
	    *phi = fabs(PHI);
	}
	*Z1 = 1./LAMBDA1;
	*Z2 = 1./LAMBDA2;
	*K1 = PK1;
	*K2 = PK2;
    if (fabs(*Z1) < 0.001) *Z1 = 0.001;			// values near zero are very bad for the calculation
	if (fabs(*Z2) < 0.001) *Z2 = 0.001;
	// keeps the sign (was +0.001 for any small K); 2026-12-23: |K| >= 1e-4 (was 1e-3: two Yukawa with K2 -> 0 then
	// differed from one Yukawa by 2 %, now 0.2 %; sasmodels uses 1e-4 too)
	if (fabs(*K1) < 1e-4) *K1 = (*K1 < 0) ? -1e-4 : 1e-4;
	if (fabs(*K2) < 1e-4) *K2 = (*K2 < 0) ? -1e-4 : 1e-4;
	if (*Z2 > *Z1) {
        tmp=*Z1; *Z1=*Z2; *Z2=tmp;
        tmp=*K1; *K1=*K2; *K2=tmp;
	}
	if (fabs(*Z1-*Z2) < 0.001) {
        *K2=*K1+*K2;
        *K1=0.001*(*K2);
        *Z1=2*(*Z2);
	}
	return 0;
}

scalar sasfit_sq_two_yukawa(scalar q, sasfit_param * param)
{
    static SASFIT_THREAD_LOCAL twoyukawa_cache_entry cache[MAXSTORE];
    static SASFIT_THREAD_LOCAL int ncache = 0, next = 0;
    scalar phi, Z1, Z2, K1, K2;
    double a, b, c1, c2, d1, d2;
    int i, ok;
    twoyukawa_cache_entry *e;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R < 0.0), param, "R(%lg) < 0",R);
	SASFIT_CHECK_COND1((LAMBDA1 <= 0.0), param, "lambda1(%lg) <= 0",LAMBDA1);
	SASFIT_CHECK_COND1((LAMBDA2 <= 0.0), param, "lambda2(%lg) <= 0",LAMBDA2);
	SASFIT_CHECK_COND1((MOLARITY < 0.0), param, "molarity(%lg) < 0",MOLARITY);

	twoyukawa_reduced_params(param, &phi, &Z1, &Z2, &K1, &K2);
	if (phi==0) return 1;

    for (i=0;i<ncache;i++) {
        e = &cache[i];
        if (e->K1 == K1 && e->Z1 == Z1 && e->K2 == K2 && e->Z2 == Z2 && e->phi == phi) {
            return SqTwoYukawa(q*R*2.0, Z1, Z2, K1, K2, phi, e->a, e->b, e->c1, e->c2, e->d1, e->d2);
        }
    }
    ok = TY_SolveEquations( Z1, Z2, K1, K2, phi, &a, &b, &c1, &c2, &d1, &d2, 0 );
	SASFIT_CHECK_COND1((ok==0), param, "Could not solve the equations for this set of parameters, ok(%d)\n",ok);
    e = &cache[next];
    e->Z1 = Z1; e->Z2 = Z2; e->K1 = K1; e->K2 = K2; e->phi = phi;
    e->a = a; e->b = b; e->c1 = c1; e->c2 = c2; e->d1 = d1; e->d2 = d2;
    next = (next+1) % MAXSTORE;
    if (ncache < MAXSTORE) ncache++;
	return SqTwoYukawa(q*R*2.0, Z1, Z2, K1, K2, phi, a, b, c1, c2, d1, d2);
}

scalar sasfit_sq_two_yukawa_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_two_yukawa_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


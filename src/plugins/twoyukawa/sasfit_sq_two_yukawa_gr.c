/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include <stdlib.h>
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

// 2026-12-13: parameters are read into local variables (the old code wrote Z1, Z2 into param->p[MAXPAR-1/-2],
// phi and the molarity into p[5]/p[6] and swapped K1/K2 in place when lambda1 > lambda2); cache and spline are per
// thread; the three work arrays of 65536 doubles (1.5 MB) are on the heap instead of the stack.
scalar sasfit_sq_two_yukawa_gr(scalar r, sasfit_param * param)
{
    static SASFIT_THREAD_LOCAL scalar R_old=-1.23456789, Z1_old=-1.23456789, Z2_old=-1.23456789,
                  K1_old=-1.23456789, K2_old=-1.23456789, phi_old=-1.23456789, dr_old=0.0;
    static SASFIT_THREAD_LOCAL int ok=0, grok=0;
    scalar phi, Z1, Z2, K1, K2, dr, dq;
    double a, b, c1, c2, d1, d2;
    double *SqV, *grV, *rV;
    int i;

	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((R <= 0.0), param, "R(%lg) <= 0",R);
	SASFIT_CHECK_COND1((LAMBDA1 <= 0.0), param, "lambda1(%lg) <= 0",LAMBDA1);
	SASFIT_CHECK_COND1((LAMBDA2 <= 0.0), param, "lambda2(%lg) <= 0",LAMBDA2);
	SASFIT_CHECK_COND1((MOLARITY < 0.0), param, "molarity(%lg) < 0",MOLARITY);

	twoyukawa_reduced_params(param, &phi, &Z1, &Z2, &K1, &K2);
	SASFIT_CHECK_COND1((phi <= 0.0), param, "phi(%lg) <= 0",phi);

	if (K1_old!=K1 || K2_old!=K2 || Z1_old != Z1 || Z2_old != Z2 || phi_old!= phi || R!=R_old) {
        K1_old = K1;
        K2_old = K2;
        Z1_old = Z1;
        Z2_old = Z2;
        phi_old = phi;
        R_old = R; // 2026-11-27: R_old was never updated (g(r) recomputed at every call)
        grok = 0;
        ok = TY_SolveEquations( Z1, Z2, K1, K2, phi, &a, &b, &c1, &c2, &d1, &d2, 0 );
        if( ok ) {
            SqV = (double *) malloc(3*NR*sizeof(double));
            if (SqV == NULL) { ok = 0; R_old = -1.23456789; }
        }
        if( ok ) {
            grV = SqV + NR;
            rV = SqV + 2*NR;
            dq=2e-3/R;
            // 2026-11-27: S(q) on q_i = i dq and the transform in reduced units (sigma = 2R = 1, as PairCorrelation
            // assumes rho = 6 phi/pi); was (i+1) dq and the dimensional dq, which gave g(r) ~ 1 inside the core
            for (i=0;i<NR;i++) SqV[i]=SqTwoYukawa(i*dq*R*2.0, Z1, Z2, K1, K2, phi, a, b, c1, c2, d1, d2);
            grok=PairCorrelation( phi, dq*R*2.0, SqV, &dr, grV, NR );
            dr = dr*R*2.0; // back to the length unit of R
            for (i=0;i<NR;i++) rV[i]=i*dr; // 2026-11-27: g[k] belongs to r = k dr (was (k+1) dr)
            if (grok) {
                if (acc_spline==NULL) acc_spline = gsl_interp_accel_alloc ();
                if (grsteffen_T==NULL) grsteffen_T = gsl_spline_alloc (gsl_interp_steffen , NR);
                gsl_spline_init(grsteffen_T, rV, grV, NR);
                dr_old = dr;
            }
            free(SqV);
        }
	}
    SASFIT_CHECK_COND1((ok==0), param, "Could not solve the equations for this set of parameters, ok(%d)\n",ok);
	SASFIT_CHECK_COND1((!grok), param, "Could not calculate g(r), grok(%d)\n",grok);
    dr = dr_old;
    if (fabs(r)<dr) return 0;
    if (fabs(r)>NR*dr) return 1;
    return gsl_spline_eval (grsteffen_T, fabs(r), acc_spline);
}

scalar sasfit_sq_two_yukawa_gr_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_two_yukawa_gr_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// define shortcuts for local parameters/variables
#define R0	param->p[0]
#define D	param->p[1]
#define I0	param->p[2]

/*
 * M(a, -1/2, -z) = 1F1(a; -1/2; -z) for z = q^2 R0^2/6 >= 0. For large z the asymptotic series
 * Gamma(b)/Gamma(b-a) z^-a sum_n (a)_n (a-b+1)_n/n! z^-n (b = -1/2; the second, exponentially small term is
 * negligible for z > 40): gsl_sf_hyperg_1F1 fails there for a = D/2 - 2 >= 0 (I(q) = -inf for D >= 4 and
 * q R0 >~ 100 before 2026-12-12).
 */
static scalar pc_M(scalar a, scalar z) {
	const scalar b = -0.5;
	scalar sum, term, prev;
	int n;
	if (z < 40) return gsl_sf_hyperg_1F1(a, b, -z);
	sum = term = 1;
	prev = GSL_POSINF;
	for (n = 0; n < 200; n++) {
		term *= (a+n)*(a-b+1+n)/((n+1.0)*z);
		if (fabs(term) >= prev) break;      // asymptotic series: stop at the smallest term
		prev = fabs(term);
		sum += term;
		if (fabs(term) < 1e-17*fabs(sum)) break;
	}
	return gsl_sf_gamma(b)*gsl_sf_gammainv(b-a)*pow(z, -a)*sum;
}

scalar sasfit_ff_polymer_confined(scalar q, sasfit_param * param)
{
    scalar Q2R2, Im, Ip, Dm, Dp, w, z,hD;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((R0 < 0.0), param, "R0(%lg) < 0",R0); // modify condition to your needs
	SASFIT_CHECK_COND1((D < 0.0), param, "D(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((I0 < 0.0), param, "I0(%lg) < 0",I0); // modify condition to your needs

	// insert your code here

/*
    doublereal Res2F2;
	doublecomplex A[2], B[2], zz, ret_val;
	integer ln_pFq, nsigfig, ip, iq, ix;

	SASFIT_ASSERT_PTR(param);

	ln_pFq = 0;
	ix = 1;
	nsigfig = 4;
	ip = 2;
	iq = 2;

	A[0].i = 0;
	A[0].r = .5*D;
	A[1].i = 0;
	A[1].r = 1;
	B[0].i = 0;
	B[0].r = 1.5;
	B[1].i = 0;
	B[1].r = 3;

	zz.i = 0;
	zz.r =  -gsl_pow_2(q*R0)/6.;

	sasfit_pfq( &A[0].r,&A[0].i, &B[0].r, &B[0].i, ip, iq, zz.r, zz.i, ln_pFq,ix,&ret_val.r, &ret_val.i, nsigfig, param);
	Res2F2 = ret_val.r;
	if (ln_pFq==1) {
        return I0*exp(Res2F2);
	} else {
	    return I0*Res2F2;
	}

*/
	Q2R2 = gsl_pow_2(q*R0);
	if (Q2R2 < 1.0) {
        // 2026-11-27: power series of 2F2(D/2,1;3/2,3;-Q2R2/6) up to Q2R2 = 1 (was 4 terms up to 1e-6: the closed
        // forms below cancel like 1/Q2R2^2, rel. errors up to 1e-6 for Q2R2 < 1e-4)
        int k;
        scalar term = 1.0, sum = 1.0, x = -Q2R2/6.0;
        for (k = 0; k < 40; k++) {
            term *= (0.5*D+k)*(1.0+k)/((1.5+k)*(3.0+k)*(k+1.0))*x;
            sum += term;
        }
        return I0*sum;
	}
	if (D==1) {
        z = Q2R2/6;
        return I0/(3*z*z)*(4*sqrt(M_PI*z)*z*gsl_sf_erf(sqrt(z))
                           -6*z+2
                           -2*exp(-z)*(1-2*z));
	} else if (D==3) {
        z = Q2R2/6;
	    return I0*(2*(-1 + exp(-z) + z))/(z*z);
	}
	hD=1e-6;
	// 2026-11-27: D = 2 and D = 4 are 0/0 in the closed form: mean of D -/+ hD (the old weights w = 2 hD (D-2)
	// used practically only D+hD; D = 4 returned inf/nan)
	if (fabs(D-2)<=hD || fabs(D-4)<=hD) {
        Dm = (fabs(D-2)<=hD ? 2 : 4)-hD;
        Dp = (fabs(D-2)<=hD ? 2 : 4)+hD;
        Im = I0* (12 * (6 - 4 *Q2R2 + Dm* Q2R2 -
            6 * pc_M(-2 + Dm/2, Q2R2/6.)
            ))/((-4 + Dm)* (-2 + Dm) * gsl_pow_2(Q2R2));
        Ip = I0* (12 * (6 - 4 *Q2R2 + Dp* Q2R2 -
            6 * pc_M(-2 + Dp/2, Q2R2/6.)
            ))/((-4 + Dp)* (-2 + Dp) * gsl_pow_2(Q2R2));
        return 0.5*(Im+Ip);
	}
	return I0* (12 * (6 - 4 *Q2R2 + D* Q2R2 -
     6 * pc_M(-2 + D/2, Q2R2/6.)
        ))/((-4 + D)* (-2 + D) * gsl_pow_2(Q2R2));
}

scalar sasfit_ff_polymer_confined_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_polymer_confined_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


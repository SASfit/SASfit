/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

 // doi: 10.1021/ma049950l
 // Burchard, Walther
 // Angular Dependence of Scattered Light from Hyperbranched Structures in a Good Solvent. A Fractal Approach
 // 2004-04
 // Macromolecules , Vol. 37, No. 10
 // American Chemical Society (ACS)
 // p. 3841-3849

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <math.h>
#include <string.h>


// define shortcuts for local parameters/variables
#define SIGMA	param->p[0]
#define F	    param->p[1]
#define ALPHA   param->p[2]
#define I0	    param->p[3]
#define APPROX  param->p[4]
#define Q       param->p[MAXPAR-1]

// types 2 and 3: q is passed to the integrands in p[MAXPAR-1] of a local copy of the parameters
scalar Paf_Gauss(scalar x, sasfit_param * param) {
    scalar alphas;
    alphas = ALPHA*(1-F);
    return (1-alphas)*exp(-((1-alphas)*x+gsl_pow_2(SIGMA*Q)*pow(pow(x,0.588),2)/6));
}

scalar Paf_exact(scalar x, sasfit_param * param) {
    scalar alphas;
    alphas = ALPHA*(1-F);
    return (1-alphas)*exp(-((1-alphas)*x+gsl_pow_2(SIGMA*Q)*pow(pow(x,0.588),2.18)/6.2));
}

/*
 * Randomly branched f-functional polycondensate below the gel point, extent of reaction alpha, bond length sigma
 * (Burchard 1983, Adv. Polym. Sci. 48, eqs. C.28-C.30; Kajiwara, Burchard & Gordon 1970):
 *   <S^2>_z = sigma^2 f alpha / (2 (1+alpha) (1-alpha(f-1)))
 *   type 0: I0/(1 + q^2 <S^2>_z/3)                                        (Zimm form, linear Zimm plot)
 *   type 1: I0 (1 + alpha phi) (1 - alpha(f-1)) / ((1+alpha) (1 - alpha(f-1) phi)),   phi = exp(-q^2 sigma^2/6)
 *   types 2, 3: SASfit's excluded-volume variants (integrals over the path length)
 * 2026-12-18: types 0 and 1 used <S^2> = sigma^2/(2(1-alpha(f-1))), type 1 lacked the self term of the units
 * (alpha f phi' instead of 1 + alpha phi', phi' = exp(-q^2 <S^2>/6)); q was written into the caller's p[MAXPAR-1].
 */
scalar sasfit_ff_f_funct_homo_polym(scalar q, sasfit_param * param)
{
    scalar S2z, phi, A, res;
    sasfit_param sub;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((SIGMA <= 0), param, "sigma(%lg) <= 0",SIGMA);
	SASFIT_CHECK_COND1((F <= 1.0), param, "f(%lg) <= 1",F);
	SASFIT_CHECK_COND1((ALPHA < 0.0), param, "alpha(%lg) < 0",ALPHA);
	SASFIT_CHECK_COND1((ALPHA > 1.0), param, "alpha(%lg) > 1",ALPHA);
	SASFIT_CHECK_COND2((ALPHA*(F-1) >= 1.0), param, "alpha(%lg)*(f(%lg)-1) >= 1 (gel point)",ALPHA,F);

    A = ALPHA*(F-1);
    switch (lround(APPROX)) {
        case 0:
            S2z = SIGMA*SIGMA*F*ALPHA/(2*(1+ALPHA)*(1-A));
            return I0/(1+q*q*S2z/3);
        case 1:
            phi = exp(-gsl_pow_2(q*SIGMA)/6.);
            return I0*(1+ALPHA*phi)*(1-A)/((1+ALPHA)*(1-A*phi));
        case 2:
        case 3:
            sasfit_init_param(&sub);
            memcpy(sub.p, param->p, sizeof(sub.p));
            sub.p[MAXPAR-1] = q;
            if (lround(APPROX) == 2) res = sasfit_integrate(0,GSL_POSINF,&Paf_Gauss,&sub);
            else res = sasfit_integrate(0,GSL_POSINF,&Paf_exact,&sub);
            if (sub.errStatus) {
                sasfit_param_set_err(param, "%s", sub.errStr);
                return 0.0;
            }
            return I0*res; // I0 missing before 2026-11-24
        default: sasfit_err("approximation: %d unknown!\n",lround(APPROX));
    }
    return 0.0;
}

scalar sasfit_ff_f_funct_homo_polym_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_f_funct_homo_polym_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


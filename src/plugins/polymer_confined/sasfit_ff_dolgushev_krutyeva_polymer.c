/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>
#include <math.h>
#include <string.h>


// define shortcuts for local parameters/variables
#define R0	param->p[0]
#define D	param->p[1]
#define L	param->p[2]
#define NL	param->p[3]
#define I0	param->p[4]
#define Q   param->p[MAXPAR-1]
#define SA   param->p[MAXPAR-2]

/*
 * Continuous chain (contour positions mu, nu in [0,1]) of the Dolgushev-Krutyeva model: Gaussian chain of N
 * segments with <b^2> = l^2, harmonic confinement in the two transverse directions (the continuum limit of the
 * discrete modes X21p, X23p below). Per transverse component the mean-square distance of the two monomers is
 * 2A, along the free axis 2B:
 *   B = N l^2 |nu-mu| / 6,
 *   A = N l^2 / (12 a sinh a) [2 cosh a - 2 cosh(a(1-nu-mu)) - 2 cosh(a(1-nu+mu)) + cosh(a(1-2nu)) + cosh(a(1-2mu))]
 * (mu <= nu) with a = sqrt(8/3) N l / d (16 N/d^2 confinement term of X21p). SA = a/pi. For a -> 0 (no
 * confinement) A -> B.
 * 2026-12-12: the coefficient of cosh(a) was 1 (A strongly negative, I(q) growing with q) and a was
 * sqrt(2N/3) l/d, smaller by 2 sqrt(N) than the continuum limit of X21p.
 */
/*
 * [2 cosh a - 2 cosh(a(1-nu-mu)) - 2 cosh(a(1-nu+mu)) + cosh(a(1-2nu)) + cosh(a(1-2mu))] / sinh a without
 * cancellation or overflow: power series of the cosh terms for a <= 1 (the constant terms cancel exactly),
 * cosh(at)/sinh(a) = (exp(a(t-1)) + exp(-a(t+1)))/(1 - exp(-2a)) for a > 1.
 */
static scalar dk_ratio(scalar a, scalar mu, scalar nu) {
	const scalar c[5] = {2, -2, -2, 1, 1};
	scalar t[5], sum = 0, term, a2, tk[5];
	int i, k;
	t[0] = 1; t[1] = 1-nu-mu; t[2] = 1-nu+mu; t[3] = 1-2*nu; t[4] = 1-2*mu;
	if (a <= 1) {
		if (a == 0) return 0;
		a2 = a*a;
		term = 1;
		for (i = 0; i < 5; i++) tk[i] = 1;
		for (k = 1; k <= 14; k++) {
			scalar ps = 0;
			term *= a2/((2.0*k-1)*(2.0*k));
			for (i = 0; i < 5; i++) {
				tk[i] *= t[i]*t[i];
				ps += c[i]*tk[i];
			}
			sum += term*ps;
		}
		return sum/sinh(a);
	}
	for (i = 0; i < 5; i++) sum += c[i]*(exp(a*(t[i]-1)) + exp(-a*(t[i]+1)));
	return sum/(-expm1(-2*a));
}

/*
 * Integrand on the triangle mu <= nu in the variables (x0, x1) in [0,1]^2: t = nu - mu = x0^4, mu = (1-t) x1,
 * Jacobian 4 x0^3 (1-t). At large q the integrand is concentrated in a layer t <~ 6/(q^2 N l^2) along the diagonal;
 * the substitution resolves it and removes the kink of the former formulation on the full square (integrand 0
 * for mu > nu; 2026-12-18).
 */
scalar DKp_cubature(const scalar *x, size_t ndim, void *pam) {
	sasfit_param *param;
	scalar A, B, mu, nu, R2, a, xx, t, jac;
	param = (sasfit_param *) pam;

	t = gsl_pow_4(x[0]);
	jac = 4*gsl_pow_3(x[0])*(1-t);
	if (jac == 0) return 0;
	mu = (1-t)*x[1];
	nu = mu+t;
	R2=NL*L*L;
	a = SA*M_PI;

	B = R2/6.*(nu-mu);
	A = (a > 0) ? R2/(12*a)*dk_ratio(a, mu, nu) : B;
	if ( (B-A)<0) A = B;   // rounding for nu -> mu
	xx = Q*sqrt(B-A);
	if (xx<1e-4) {
        return  jac*(2/sqrt(M_PI)-2/(3.*sqrt(M_PI))*xx*xx) * exp(-A*Q*Q);
	} else {
        return jac*gsl_sf_erf(xx)/xx *exp(-A*Q*Q);
	}
}

scalar X21p(int N, int p, sasfit_param * param) {
    return 1./(24*N/(L*L)*gsl_pow_2(sin(M_PI*p/(2*N))) + 16*N/(D*D));
}

scalar X23p(int N, int p, sasfit_param * param) {
    return 1./(24*N/(L*L)*gsl_pow_2(sin(M_PI*p/(2*N))));
}

scalar sasfit_ff_dolgushev_krutyeva_polymer(scalar q, sasfit_param * param)
{
    scalar xmin[2], xmax[2], res,err;
    int status,m,n,N,p;
    scalar A, B;
    sasfit_param sub, *caller;
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((D <= 0.0), param, "d(%lg) <= 0",D);
	SASFIT_CHECK_COND1((L < 0.0), param, "l(%lg) < 0",L); // modify condition to your needs
	SASFIT_CHECK_COND1((NL <= 0.0), param, "Nl(%lg) <= 0",NL);

	// scratch values Q and SA live in a local copy of the parameters (before 2026-12-18 they were written into
	// p[MAXPAR-2..MAXPAR-1] of the caller: not reentrant)
	sasfit_init_param(&sub);
	memcpy(sub.p, param->p, sizeof(sub.p));
	caller = param;
	param = &sub;

	SA = sqrt(8./3.)*NL*L/D/M_PI;   // a/pi, a = sqrt(8/3) N l/d (2026-12-12, was sqrt(2N/3) l/d/pi)
	Q=q;
	A = 0;
	B = 0;
	N=lround(NL);
	res = 0;
	if (I0<0) {
        // discrete Rouse chain of N beads; eigenvectors cos(p pi (n-1/2)/N) (2026-12-12, was cos(p pi n/N):
        // the free-chain distances were then off by up to 1e-4)
        for (m=1;m<=N;m++) {
            for (n=1;n<=N;n++) {
                A=0;B=0;
                for (p=1;p<=N-1;p++) {
                    A = A + 2*X21p(N, p, param)*gsl_pow_2(cos(p*M_PI*(n-0.5)/N) - cos(p*M_PI*(m-0.5)/N));
                    B = B + 2*X23p(N, p, param)*gsl_pow_2(cos(p*M_PI*(n-0.5)/N) - cos(p*M_PI*(m-0.5)/N));
                }
                if (B<A) A = B;
                if (fabs(Q*sqrt(B-A))<1e-4) {
                    res = res + (2/sqrt(M_PI)-2/(3.*sqrt(M_PI))*gsl_pow_2(Q*sqrt(B-A))) * exp(-A*Q*Q);
                } else {
                    res = res + gsl_sf_erf(Q*sqrt(B-A))/(Q*sqrt(B-A)) *exp(-A*Q*Q);
                }
            }
        }
        res = -I0*res*sqrt(M_PI)/(2*N*N);
        return res;
	}
	xmin[0]=0;
	xmin[1]=0;
	xmax[0]=1;
	xmax[1]=1;
	status = sasfit_cubature(2,xmin,xmax,DKp_cubature,param,sasfit_eps_get_nriq(),&res,&err);
	if (sub.errStatus) {
		sasfit_param_set_err(caller, "%s", sub.errStr);
		return 0.0;
	}
	// integral over the triangle mu < nu = half of the symmetric double integral; I(0) = I0 (2026-11-27: was I0/2)
	return I0*sqrt(M_PI) * res;
}



scalar sasfit_ff_dolgushev_krutyeva_polymer_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_ff_dolgushev_krutyeva_polymer_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_sq.h>

// define shortcuts for local parameters/variables
#define N	param->p[0]
#define D	param->p[1]
#define ETA	param->p[2]
#define NU	param->p[3]
#define Q   param->p[MAXPAR-1]
#define SIGMA_SD    param->p[MAXPAR-2]
#define NMEAN    param->p[MAXPAR-3]

scalar sasfit_sq_modifiedcaille_sum(scalar q, sasfit_param * param)
{
    scalar SQ1, SQ2,SQ1sum,SQ2sum,qd,qD2,w,tmp;
    long NN,j,k,n;
    scalar SIGMA, g, gsum; // 2026-12-13: local width (was written to p[MAXPAR-2]), weight sum
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
//	SASFIT_CHECK_COND1((N < 0.0), param, "N(%lg) < 0",N); // 2026-12-13: |N| is used, as in the other lamellar models
	SASFIT_CHECK_COND1((D < 0.0), param, "d(%lg) < 0",D); // modify condition to your needs
	SASFIT_CHECK_COND1((ETA < 0.0), param, "eta(%lg) < 0",ETA); // modify condition to your needs
	SASFIT_CHECK_COND1((NU < 0.0), param, "Nu(%lg) < 0",NU); // modify condition to your needs
	SASFIT_CHECK_COND1((fabs(N) <= 1.0), param, "|N|(%lg) <= 1",N); // 2026-11-27: sigma = 0.5 (|N|-1) must be > 0

	// insert your code here
    qd=q*D;
    NN = lround(floor(abs(N)));
	w = fabs(N)-floor(fabs(N)); // 2026-11-27: fractional part of |N| (N < 0 selects the algorithm only)

    if (fabs(N)>=5) {
        SIGMA = sqrt(fabs(N));
    } else {
        SIGMA = 0.5*(fabs(N)-1);
    }
    SQ1sum=0;SQ2sum=0;gsum=0;
    for (n=lround(NN-2*SIGMA);n<=lround(NN+2*SIGMA);n++) {
        SQ1=n;SQ2=n+1;
        for (k=1;k<n;k++) {
            tmp=cos(k*qd)*exp(-pow(qd*0.5/M_PI,2.0)*ETA*(M_EULER+log(M_PI*k)));
            SQ1 = SQ1+2*(n  -k)*tmp;
            SQ2 = SQ2+2*(n+1-k)*tmp;
        }
        if (n>0) SQ2 = SQ2+2*cos(n*qd)*exp(-pow(qd*0.5/M_PI,2.0)*ETA*(M_EULER+log(M_PI*n))); // 2026-11-27: k = n term exists for n >= 1 only (S_1 = 1)
        g = exp(-gsl_pow_2((n-NN)/SIGMA)/2.);
        SQ1sum=SQ1sum + g*SQ1;
        SQ2sum=SQ2sum + g*SQ2;
        gsum += g;
    }

    // 2026-12-13: normalised by the sum of the weights (the continuous 1/(sigma sqrt(2 pi)) gave a total weight of
    // 0.96 for |N| >= 5 and up to 8 for |N| -> 1, where only n = 1 is summed)
    return NU+((1-w)*SQ1sum+w*SQ2sum)/gsum;
}

scalar sasfit_sq_modifiedcaille_sum_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}

scalar sasfit_sq_modifiedcaille_sum_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// insert your code here
	return 0.0;
}


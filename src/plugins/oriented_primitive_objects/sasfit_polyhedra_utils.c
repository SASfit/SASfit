/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

scalar OH_A(scalar Q1, scalar Q2) {
    scalar Q12, Q22, Q23,Q24;
    Q12=Q1*Q1;
    Q22=Q2*Q2;
    Q23=Q2*Q22;
    Q24=Q22*Q22;
    if        (fabs(Q1-Q2) <= EPS_OH && fabs(Q1+Q2)>EPS_OH && fabs(Q2)>EPS_OH) {
        return (Q2*(3*Q22 - 2*Q24 + 4*Q1*Q2*(3 + Q22) - Q12*(3 + 2*Q22))*cos(Q2) +
                3*(Q12 - 4*Q1*Q2 - (-7 + Q12)*Q22 + Q24)*sin(Q2))/(3.*Q23);
    } else if (fabs(Q1-Q2) > EPS_OH && fabs(Q1+Q2)<=EPS_OH && fabs(Q2)>EPS_OH) {
        return (-(Q2*(4*Q1*Q2*(3 + Q22) + Q22*(-3 + 2*Q22) + Q12*(3 + 2*Q22))*cos(Q2)) +
                3*(Q12 + 4*Q1*Q2 - (-7 + Q12)*Q22 + Q24)*sin(Q2))/(3.*Q23);
    } else if (fabs(Q1-Q2) <= EPS_OH && fabs(Q1+Q2)<= EPS_OH) {
        return 4*(6 - Q12)/3. + (-20 + 7*Q12)*Q22/15.;
    } else {
        return 8*(Q1*sin(Q1)-Q2*sin(Q2))/(Q12-Q22);
    }
}

scalar opo_FOH(opo_data *opod) {
    scalar Q1,Q12, Q2,Q22,Q23,Q24,Q26,Q28, Q3,Q32,Q33,Q34,Q35,Q36,Q37;
    Q1 = opod->Qhat[0];
    Q2 = opod->Qhat[1];
    Q3 = opod->Qhat[2];
    Q12=Q1*Q1;
    Q22=Q2*Q2;
    Q23=Q2*Q22;
    Q24=Q22*Q22;
    Q26=Q22*Q24;
    Q28=Q24*Q24;
    Q32=Q3*Q3;
    Q33=Q32*Q3;
    Q34=Q32*Q32;
    Q35=Q34*Q3;
    Q36=Q32*Q34;
    Q37=Q32*Q35;
//    if (fabs(Q12-Q22)<EPS_OH || fabs(Q22-Q32)<EPS_OH|| fabs(Q12-Q22)<EPS_OH) {
//        sasfit_out("q:%lf Q1:%lf Q2:%lf Q3:%lf\n",opod->Qmod,Q1,Q2,Q3);
//    }
goto label10;
label101:
    if (fabs(Q1)<=EPS_OH&&fabs(Q2)<=EPS_OH&&fabs(Q3)>EPS_OH) {
        return (120*Q22*Q33 - 20*(-6 + Q22)*Q35 +
                Q12*Q3*(120*Q22 - 20*(-6 + Q22)*Q32 + (-20 + Q22)*Q34) -
                120*(Q12 + Q32)*(Q22 + Q32)*sin(Q3))/(15.*Q37);
    } else if (fabs(Q12-Q22)<=EPS_OH && fabs(Q2)>EPS_OH && fabs(Q32-Q22)>EPS_OH) {
        return (2*(Q2*(Q2 - Q3)*(Q2 + Q3)*((3*Q1 - 5*Q2)*Q22 + (Q1 + Q2)*Q32)*cos(Q2) +
                (Q24*(5*Q2 - Q23 + Q1*(-3 + Q22)) - 2*(Q1 - Q2)*Q22*(3 + Q22)*Q32 +
                (Q1*(1 + Q22) - Q2*(3 + Q22))*Q34)*sin(Q2) +
                4*Q22*Q3*(2*Q1*Q2 - 3*Q22 + Q32)*sin(Q3)))/(Q22*gsl_pow_3(Q22 - Q32));
    } else if (fabs(Q12-Q22)<=EPS_OH && fabs(Q32-Q22)<=EPS_OH && fabs(Q3)>EPS_OH) {
        return  -(Q3*(33*Q1*Q2 + 45*(Q1 + Q2)*Q3 + (69 + 2*Q1*Q2)*Q32 + 6*(Q1 + Q2)*Q33 + 10*Q34)*cos(Q3) +
                3*(-11*Q1*Q2 - 15*(Q1 + Q2)*Q3 + (-23 + 3*Q1*Q2)*Q32 + 3*(Q1 + Q2)*Q33 + (-1 + Q1*Q2)*Q34 +
                (Q1 + Q2)*Q35 + Q36)*sin(Q3))/(12.*Q35);
    } else if (fabs(Q1)<=EPS_OH && fabs(Q2)<=EPS_OH && fabs(Q3)<=EPS_OH) {
        return 4./3. - Q12/15. + ((-42 + Q12)*Q32)/630. -
                    (Q22*(Q12*(-72 + Q32) - 72*(-42 + Q32)))/45360.;
    } else  {
        return (OH_A(Q2,Q3)-OH_A(Q1,Q3))/(Q12-Q22);
    }

label10:
    if (fabs(Q1)<=EPS_OH&&fabs(Q2)<=EPS_OH&&fabs(Q3)>EPS_OH) {
        return (120*Q22*Q33 - 20*(-6 + Q22)*Q35 +
                Q12*Q3*(120*Q22 - 20*(-6 + Q22)*Q32 + (-20 + Q22)*Q34) -
                120*(Q12 + Q32)*(Q22 + Q32)*sin(Q3))/(15.*Q37);
    } else if (fabs(Q1-Q2)<=EPS_OH && fabs(Q1+Q2)>EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)>EPS_OH&& fabs(Q2+Q3)>EPS_OH) {
        return (2*(Q2*(Q2 - Q3)*(Q2 + Q3)*((3*Q1 - 5*Q2)*Q22 + (Q1 + Q2)*Q32)*cos(Q2) +
                (Q24*(5*Q2 - Q23 + Q1*(-3 + Q22)) - 2*(Q1 - Q2)*Q22*(3 + Q22)*Q32 +
                (Q1*(1 + Q22) - Q2*(3 + Q22))*Q34)*sin(Q2) +
                4*Q22*Q3*(2*Q1*Q2 - 3*Q22 + Q32)*sin(Q3)))/(Q22*gsl_pow_3(Q22 - Q32));
    } else if (fabs(Q1-Q2)>EPS_OH && fabs(Q1+Q2)<=EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)>EPS_OH&& fabs(Q2+Q3)>EPS_OH) {
        return (-2*Q2*(Q2 - Q3)*(Q2 + Q3)*(Q22*(3*Q1 + 5*Q2) + (Q1 - Q2)*Q32)*cos(Q2) -
                2*(Q24*(-5*Q2 + Q23 + Q1*(-3 + Q22)) - 2*Q22*(Q1 + Q2)*(3 + Q22)*Q32 +
                (Q1 + 3*Q2 + Q1*Q22 + Q23)*Q34)*sin(Q2) +
                8*Q22*Q3*(-2*Q1*Q2 - 3*Q22 + Q32)*sin(Q3))/(Q22*gsl_pow_3(Q22 - Q32));
    } else if (fabs(Q1-Q2)<=EPS_OH && fabs(Q1+Q2)>EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)>EPS_OH&& fabs(Q2+Q3)<=EPS_OH && fabs(Q3)>EPS_OH) {
        return  -(Q3*(33*Q1*Q2 + 45*(Q1 + Q2)*Q3 + (69 + 2*Q1*Q2)*Q32 + 6*(Q1 + Q2)*Q33 + 10*Q34)*cos(Q3) +
                3*(-11*Q1*Q2 - 15*(Q1 + Q2)*Q3 + (-23 + 3*Q1*Q2)*Q32 + 3*(Q1 + Q2)*Q33 + (-1 + Q1*Q2)*Q34 +
                (Q1 + Q2)*Q35 + Q36)*sin(Q3))/(12.*Q35);
    } else if (fabs(Q1-Q2)<=EPS_OH && fabs(Q1+Q2)>EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)<=EPS_OH&& fabs(Q2+Q3)>EPS_OH && fabs(Q3)>EPS_OH) {
        return (Q3*(-33*Q1*Q2 + 45*(Q1 + Q2)*Q3 - (69 + 2*Q1*Q2)*Q32 + 6*(Q1 + Q2)*Q33 - 10*Q34)*cos(Q3) +
                3*(11*Q1*Q2 - 15*(Q1 + Q2)*Q3 + (23 - 3*Q1*Q2)*Q32 + 3*(Q1 + Q2)*Q33 + (1 - Q1*Q2)*Q34 +
                (Q1 + Q2)*Q35 - Q36)*sin(Q3))/(12.*Q35);
    } else if (fabs(Q1-Q2)>EPS_OH && fabs(Q1+Q2)<=EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)>EPS_OH&& fabs(Q2+Q3)<=EPS_OH && fabs(Q3)>EPS_OH) {
        return (Q3*(33*Q1*Q2 + 45*(Q1 - Q2)*Q3 + (-69 + 2*Q1*Q2)*Q32 + 6*(Q1 - Q2)*Q33 - 10*Q34)*cos(Q3) +
                3*(23*Q32 + Q34 - Q36 + Q1*Q3*(-15 + 3*Q32 + Q34) -
                Q2*Q3*(-15 + 3*Q32 + Q34) + Q1*Q2*(-11 + 3*Q32 + Q34))*sin(Q3))/(12.*Q35);
    } else if (fabs(Q1-Q2)>EPS_OH && fabs(Q1+Q2)<=EPS_OH && fabs(Q2)>EPS_OH && fabs(Q3-Q2)<=EPS_OH&& fabs(Q2+Q3)>EPS_OH && fabs(Q3)>EPS_OH) {
        return (Q3*(33*Q1*Q2 + 45*(-Q1 + Q2)*Q3 + (-69 + 2*Q1*Q2)*Q32 + 6*(-Q1 + Q2)*Q33 - 10*Q34)*cos(Q3) +
                3*(Q3*(23*Q3 + Q33 - Q35 + Q2*(-15 + 3*Q32 + Q34)) +
                Q1*(15*Q3 - Q33*(3 + Q32) + Q2*(-11 + 3*Q32 + Q34)))*sin(Q3))/(12.*Q35);
    } else if (fabs(Q1)<=EPS_OH && fabs(Q2)<=EPS_OH && fabs(Q3)<=EPS_OH) {
        return 4./3. - Q12/15. + ((-42 + Q12)*Q32)/630. -
                    (Q22*(Q12*(-72 + Q32) - 72*(-42 + Q32)))/45360.;
    } else  {
        return (OH_A(Q2,Q3)-OH_A(Q1,Q3))/(Q12-Q22);
    }
label1011:
    if (fabs(Q12-Q22) < EPS_OH && fabs(Q22) >= EPS_OH && fabs(Q32) >= EPS_OH) {
        return -(12*gsl_pow_2(Q23 - Q2*Q32)*(Q2*(Q22 - Q32)*cos(Q2) - (Q22 + Q32)*sin(Q2) +
                2*Q2*Q3*sin(Q3)) - 6*(Q1 - Q2)*Q2*(Q2 - Q3)*(Q2 + Q3)*
                (Q2*(Q2 - Q3)*(Q2 + Q3)*(3*Q22 + Q32)*cos(Q2) +
                (Q26 + Q34 + Q22*Q32*(-6 + Q32) - Q24*(3 + 2*Q32))*sin(Q2) +
                8*Q23*Q3*sin(Q3)) + gsl_pow_2(Q1 - Q2)*(-(Q2*(Q2 - Q3)*(Q2 + Q3)*
                (2*Q26 + 3*Q34 + 2*Q22*Q32*(-15 + Q32) - Q24*(21 + 4*Q32))*cos(Q2))\
                + 3*(3*Q28 - Q36 + Q24*Q32*(-27 + Q32) + Q22*Q34*(3 + Q32) -
                Q26*(7 + 5*Q32))*sin(Q2) + 24*Q23*Q3*(3*Q22 + Q32)*sin(Q3)))/
                (3.*Q23*gsl_pow_4(Q2 - Q3)*gsl_pow_4(Q2 + Q3));
    } else if (fabs(Q12-Q22) < EPS_OH && fabs(Q22) < EPS_OH && fabs(Q32) >= EPS_OH) {
        return (120*Q22*Q33 - 20*(-6 + Q22)*Q35 +
                Q12*(-20*Q33*(-6 + Q32) + 7*Q22*Q3*(120 - 20*Q33 + Q34)) -
                120*(7*Q12*Q22 + (Q12 + Q22)*Q32 + Q34)*sin(Q3))/(15.*Q37);
    } else if (fabs(Q12-Q22) < EPS_OH && fabs(Q22) < EPS_OH && fabs(Q32) < EPS_OH) {
        return (-6*(-20 + Q22) + Q12*(-6 + Q22))/90. +
                ((Q12*(72 - 7*Q22) + 72*(-42 + Q22))*Q32)/45360.;
    } else {
        return (OH_A(Q2,Q3)-OH_A(Q1,Q3))/(Q12-Q22);
    }
}


/*
 * Regular icosahedron (2026-12-11): vertices (0, +-1, +-phi) and cyclic permutations (edge length 2, volume
 * 10 (3+sqrt 5)/3), amplitude as sum over the 20 tetrahedra (centre, face): int_T exp(i Q.r) dV = 6 V_T
 * i f[0, Q.v1, Q.v2, Q.v3] (Hermite-Genocchi) with the third divided difference of f(z) = exp(iz), computed as the element (0,3) of
 * exp(i J), J upper bidiagonal with the nodes on the diagonal (Opitz), by scaling and squaring (stable for
 * coinciding and distant nodes alike).
 */
#define PHI_ICO 1.6180339887498948482
static const scalar ICO_V[12][3] = {
    {0, 1, PHI_ICO},
    {1, PHI_ICO, 0},
    {PHI_ICO, 0, 1},
    {0, 1, -PHI_ICO},
    {1, -PHI_ICO, 0},
    {-PHI_ICO, 0, 1},
    {0, -1, PHI_ICO},
    {-1, PHI_ICO, 0},
    {PHI_ICO, 0, -1},
    {0, -1, -PHI_ICO},
    {-1, -PHI_ICO, 0},
    {-PHI_ICO, 0, -1} };
static const int ICO_F[20][3] = { {6,4,2}, {7,1,3}, {8,1,2}, {8,2,4}, {8,3,1}, {8,9,3}, {8,4,9}, {10,6,5}, {10,9,4}, {10,4,6}, {0,2,1}, {0,5,6}, {0,6,2}, {0,1,7}, {0,7,5}, {11,3,9}, {11,7,3}, {11,5,7}, {11,9,10}, {11,10,5} };

// third divided difference of exp(iz) at x[0..3]: real and imaginary part
static void opo_dd3_expi(const scalar x[4], scalar *re, scalar *im)
{
    scalar mr[4][4], mi[4][4], tr[4][4], ti[4][4], pr[4][4], pi_[4][4], amax = 0.0, sc, nr, ni;
    int i, j, k, n, s = 0;
    for (i = 0; i < 4; i++) if (fabs(x[i]) > amax) amax = fabs(x[i]);
    while (amax/pow(2.0, s) > 0.25 && s < 60) s++;
    sc = 1.0/pow(2.0, s);
    // A = i J sc (upper bidiagonal): exp(A) by Taylor series, terms T_k = T_(k-1) A / k
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) { mr[i][j] = (i == j); mi[i][j] = 0.0; tr[i][j] = mr[i][j]; ti[i][j] = 0.0; }
    for (n = 1; n <= 24; n++) {
        for (i = 0; i < 4; i++) for (j = i; j < 4; j++) {
            // (T A)_ij = T_ij A_jj + T_i(j-1) A_(j-1)j, A_jj = i x_j sc, A_(j-1)j = i sc
            nr = -ti[i][j]*x[j]*sc;  ni = tr[i][j]*x[j]*sc;
            if (j > i) { nr += -ti[i][j-1]*sc; ni += tr[i][j-1]*sc; }
            pr[i][j] = nr/n; pi_[i][j] = ni/n;
        }
        for (i = 0; i < 4; i++) for (j = i; j < 4; j++) { tr[i][j] = pr[i][j]; ti[i][j] = pi_[i][j]; mr[i][j] += tr[i][j]; mi[i][j] += ti[i][j]; }
    }
    for (k = 0; k < s; k++) {	// square
        for (i = 0; i < 4; i++) for (j = i; j < 4; j++) {
            nr = 0.0; ni = 0.0;
            for (n = i; n <= j; n++) { nr += mr[i][n]*mr[n][j] - mi[i][n]*mi[n][j]; ni += mr[i][n]*mi[n][j] + mi[i][n]*mr[n][j]; }
            pr[i][j] = nr; pi_[i][j] = ni;
        }
        for (i = 0; i < 4; i++) for (j = i; j < 4; j++) { mr[i][j] = pr[i][j]; mi[i][j] = pi_[i][j]; }
    }
    *re = mr[0][3]; *im = mi[0][3];
}

// amplitude of the unit icosahedron (edge 2) at Qhat (centrosymmetric: real)
scalar opo_FIco_unit(const scalar Qh[3])
{
    scalar x[4], re, im, sum = 0.0, vt, *a, *b, *c;
    int f;
    for (f = 0; f < 20; f++) {
        a = (scalar *) ICO_V[ICO_F[f][0]]; b = (scalar *) ICO_V[ICO_F[f][1]]; c = (scalar *) ICO_V[ICO_F[f][2]];
        vt = fabs(a[0]*(b[1]*c[2]-b[2]*c[1]) - a[1]*(b[0]*c[2]-b[2]*c[0]) + a[2]*(b[0]*c[1]-b[1]*c[0]))/6.0;
        x[0] = 0.0;
        x[1] = Qh[0]*a[0]+Qh[1]*a[1]+Qh[2]*a[2];
        x[2] = Qh[0]*b[0]+Qh[1]*b[1]+Qh[2]*b[2];
        x[3] = Qh[0]*c[0]+Qh[1]*c[1]+Qh[2]*c[2];
        opo_dd3_expi(x, &re, &im);
        sum -= 6.0*vt*im;	// int_T = 6 V_T i f[...]: real part -6 V_T Im f[...]
    }
    return sum;
}

// amplitude of the unit cube [-1,1]^3 (hexahedron, edge 2) at Qhat
scalar opo_FHex_unit(const scalar Qh[3])
{
    return 8.0*opo_sinc(Qh[0])*opo_sinc(Qh[1])*opo_sinc(Qh[2]);
}

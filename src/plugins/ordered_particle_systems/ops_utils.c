/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include <gsl/gsl_integration.h>  // before private.h (its macros D, L, Q, ... clash with GSL names)
#include "include/private.h"
#include <sasfit_error_sq.h>


void set_ki(ordered_particles_param *ospparam, sasfit_param *param)
{
    scalar k;

    k=2.0*M_PI/LAMBDA;

    KI[0]= 0.0;
    KI[1]= 0.0;
    KI[2]=-k;
}

void set_ks(ordered_particles_param *ospparam, sasfit_param *param)
{
    scalar k;

    k=2.0*M_PI/LAMBDA;

    KS[0]=k*cos(VARPHI)*sin(VARTHETA);
    KS[1]=k*sin(VARPHI)*sin(VARTHETA);
    KS[2]=-k*cos(VARTHETA);
}

void set_q(ordered_particles_param *ospparam, sasfit_param *param)
{
    scalar k;

    k=2.0*M_PI/LAMBDA;

    Q[0]=k*cos(VARPHI)*sin(VARTHETA);
    Q[1]=k*sin(VARPHI)*sin(VARTHETA);
    Q[2]=k*(1-cos(VARTHETA));   // 1-cos(theta) = 2 sin^2(theta/2)

    if (fabs(QMOD - 2.0*k*sin(VARTHETA/2.0)) > 1e-8) sasfit_out("Qmod might by not precise enough\n");;

 //   QMOD = 2.0*k*sin(VARTHETA/2.0);

}

void set_l(ordered_particles_param *ospparam, sasfit_param *param)
{
    L[0]=D*cos(VARPHI)*tan(VARTHETA);
    L[1]=D*sin(VARPHI)*tan(VARTHETA);
    L[2]=0;
    LMOD = D*tan(VARTHETA);
}

void set_q_via_l(ordered_particles_param *ospparam, sasfit_param *param)
{
    scalar k;

    k=2.0*M_PI/LAMBDA;

    Q[0]=k*L[0]/D*cos(VARTHETA);
    Q[1]=k*L[1]/D*cos(VARTHETA);
    Q[2]=k*(1-cos(VARTHETA));
    if (fabs(QMOD - 2.0*k*sin(VARTHETA/2.0)) > 1e-8) sasfit_out("Qmod might by not precise enough\n");;
}

void ops_setConvention (ordered_particles_param *opsparam, ops_Euler_convention_t convention)
{
    ops_rot *opsd;
    opsd= &opsparam->EulerR;
    opsd->convention = convention;
}

void ops_setEulerAngles(ordered_particles_param *opsparam, double alpha, double beta,double gamma)
{
    ops_rot *opsd;
    opsd= &opsparam->EulerR;
    opsd->EulerAngles[2] = alpha;  // [0, 2 pi]
    opsd->EulerAngles[1] = beta;   // [0, pi]
    opsd->EulerAngles[0] = gamma;  // [0, 2 pi]
}

void ops_setRotationMatrix(ordered_particles_param *opsparam) {
    double s[3], c[3];
    int i,j;
    ops_rot *opsd;
    opsd= &opsparam->EulerR;

    for (i=0;i<3;i++) {
        s[i] = sin(opsd->EulerAngles[i]);
        c[i] = cos(opsd->EulerAngles[i]);
    }
    switch (opsd->convention) {
// proper Euler Angles:
        case X1_Z2_X3 : {
                        opsd->RotationMatrix[0][0] = c[1];
                        opsd->RotationMatrix[1][0] = c[0]*s[1];
                        opsd->RotationMatrix[2][0] = s[0]*s[1];

                        opsd->RotationMatrix[0][1] = -c[2]*s[1];
                        opsd->RotationMatrix[1][1] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        opsd->RotationMatrix[2][1] =  c[0]*s[2]     +c[1]*c[2]*s[0];

                        opsd->RotationMatrix[0][2] =  s[1]*s[2];
                        opsd->RotationMatrix[1][2] = -c[2]*s[0]-c[0]*c[1]*s[2];
                        opsd->RotationMatrix[2][2] =  c[0]*c[2]-c[1]*s[0]*s[2];
                        break;
                        }
        case X1_Y2_X3 : {
                        opsd->RotationMatrix[0][0] =  c[1];
                        opsd->RotationMatrix[1][0] =  s[0]*s[1];
                        opsd->RotationMatrix[2][0] = -c[0]*s[1];

                        opsd->RotationMatrix[0][1] =  s[1]*s[2];
                        opsd->RotationMatrix[1][1] =  c[0]*c[2]-c[1]*s[0]*s[2];
                        opsd->RotationMatrix[2][1] =  c[2]*s[0]+c[0]*c[1]*s[2];

                        opsd->RotationMatrix[0][2] =  c[2]*s[1];
                        opsd->RotationMatrix[1][2] = -c[0]*s[2]     -c[1]*c[2]*s[0];
                        opsd->RotationMatrix[2][2] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        break;
                        }
        case Y1_X2_Y3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[2]-c[1]*s[0]*s[2];
                        opsd->RotationMatrix[1][0] =  s[1]*s[2];
                        opsd->RotationMatrix[2][0] = -c[2]*s[0]-c[0]*c[1]*s[2];

                        opsd->RotationMatrix[0][1] =  s[0]*s[1];
                        opsd->RotationMatrix[1][1] =  c[1];
                        opsd->RotationMatrix[2][1] =  c[0]*s[1];

                        opsd->RotationMatrix[0][2] =  c[0]*s[2]+c[1]*c[2]*s[0];
                        opsd->RotationMatrix[1][2] = -c[2]*s[1];
                        opsd->RotationMatrix[2][2] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        break;
                        }
        case Y1_Z2_Y3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        opsd->RotationMatrix[1][0] =  c[2]*s[1];
                        opsd->RotationMatrix[2][0] = -c[0]*s[2]-c[1]*c[2]*s[0];

                        opsd->RotationMatrix[0][1] = -c[0]*s[1];
                        opsd->RotationMatrix[1][1] =  c[1];
                        opsd->RotationMatrix[2][1] =  s[0]*s[1];

                        opsd->RotationMatrix[0][2] =  c[2]*s[0]+c[0]*c[1]*s[2];
                        opsd->RotationMatrix[1][2] =  s[1]*s[2];
                        opsd->RotationMatrix[2][2] =  c[0]*c[2]-c[1]*s[0]*s[2];
                        break;
                        }
        case Z1_X2_Z3 : { // x-convention
                        opsd->RotationMatrix[0][0] = c[0]*c[2]-c[1]*s[0]*s[2];
                        opsd->RotationMatrix[1][0] = c[2]*s[0]+c[0]*c[1]*s[2];
                        opsd->RotationMatrix[2][0] = s[1]*s[2];

                        opsd->RotationMatrix[0][1] = -c[0]*s[2]     -c[1]*c[2]*s[0];
                        opsd->RotationMatrix[1][1] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        opsd->RotationMatrix[2][1] =  c[2]*s[1];

                        opsd->RotationMatrix[0][2] =  s[0]*s[1];
                        opsd->RotationMatrix[1][2] = -c[0]*s[1];
                        opsd->RotationMatrix[2][2] =  c[2];
                        break;
                        }
        case Z1_Y2_Z3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        opsd->RotationMatrix[1][0] =  c[0]*s[2]     +c[1]*c[2]*s[0];
                        opsd->RotationMatrix[2][0] = -c[2]*s[1];

                        opsd->RotationMatrix[0][1] = -c[2]*s[0]-c[0]*c[1]*s[2];
                        opsd->RotationMatrix[1][1] =  c[0]*c[2]-c[1]*s[0]*s[2];
                        opsd->RotationMatrix[2][1] =  s[1]*s[2];

                        opsd->RotationMatrix[0][2] = c[0]*s[1];
                        opsd->RotationMatrix[1][2] = s[0]*s[1];
                        opsd->RotationMatrix[2][2] = c[1];
                        break;
                        }
// Tait-Bryan angles:
        case X1_Z2_Y3 : {
                        opsd->RotationMatrix[0][0] =  c[1]*c[2];
                        opsd->RotationMatrix[1][0] =  s[0]*s[2]     +c[0]*c[2]*s[1];
                        opsd->RotationMatrix[2][0] =  c[2]*s[0]*s[1]-c[0]*s[2];

                        opsd->RotationMatrix[0][1] = -s[1];
                        opsd->RotationMatrix[1][1] =  c[0]*c[1];
                        opsd->RotationMatrix[2][1] =  c[1]*s[0];

                        opsd->RotationMatrix[0][2] = c[1]*s[2];
                        opsd->RotationMatrix[1][2] = c[0]*s[1]*s[2]-c[2]*s[0];
                        opsd->RotationMatrix[2][2] = c[0]*c[2]     +s[0]*s[1]*s[2];
                        break;
                        }
        case X1_Y2_Z3 : {
                        opsd->RotationMatrix[0][0] =  c[1]*c[2];
                        opsd->RotationMatrix[1][0] =  c[0]*s[2]+c[2]*s[0]*s[1];
                        opsd->RotationMatrix[2][0] =  s[0]*s[2]-c[0]*c[2]*s[1];

                        opsd->RotationMatrix[0][1] = -c[1]*s[2];
                        opsd->RotationMatrix[1][1] =  c[0]*c[2]-s[0]*s[1]*s[2];
                        opsd->RotationMatrix[2][1] =  c[2]*s[0]+c[0]*s[1]*s[2];

                        opsd->RotationMatrix[0][2] =  s[1];
                        opsd->RotationMatrix[1][2] = -c[1]*s[0];
                        opsd->RotationMatrix[2][2] =  c[0]*c[1];
                        break;
                        }
        case Y1_X2_Z3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[2]     +s[0]*s[1]*s[2];
                        opsd->RotationMatrix[1][0] =  c[1]*s[2];
                        opsd->RotationMatrix[2][0] =  c[0]*s[1]*s[2]-c[2]*s[1];

                        opsd->RotationMatrix[0][1] =  c[2]*s[0]*s[1]-c[0]*s[2];
                        opsd->RotationMatrix[1][1] =  c[1]*c[2];
                        opsd->RotationMatrix[2][1] =  c[0]*c[2]*s[1]+s[0]*s[2];

                        opsd->RotationMatrix[0][2] =  c[1]*s[0];
                        opsd->RotationMatrix[1][2] = -s[1];
                        opsd->RotationMatrix[2][2] =  c[0]*c[1];
                        break;
                        }
        case Y1_Z2_X3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[1];
                        opsd->RotationMatrix[1][0] =  s[1];
                        opsd->RotationMatrix[2][0] = -c[1]*s[0];

                        opsd->RotationMatrix[0][1] = s[0]*s[2]-c[0]*c[2]*s[1];
                        opsd->RotationMatrix[1][1] = c[1]*c[2];
                        opsd->RotationMatrix[2][1] = c[0]*s[2]+c[2]*s[0]*s[1];

                        opsd->RotationMatrix[0][2] =  c[2]*s[0]+c[0]*s[1]*s[2];
                        opsd->RotationMatrix[1][2] = -c[1]*s[2];
                        opsd->RotationMatrix[2][2] =  c[0]*c[2]-s[0]*s[1]*s[2];
                        break;
                        }
        case Z1_Y2_X3 : {
                        opsd->RotationMatrix[0][0] = c[0]*c[1];
                        opsd->RotationMatrix[1][0] = c[1]*s[0];
                        opsd->RotationMatrix[2][0] = -s[1];

                        opsd->RotationMatrix[0][1] = c[0]*s[1]*s[2]-c[2]*s[0];
                        opsd->RotationMatrix[1][1] = c[0]*c[2]     +s[0]*s[1]*s[2];
                        opsd->RotationMatrix[2][1] = c[1]*s[2];

                        opsd->RotationMatrix[0][2] = s[0]*s[2]     +c[0]*c[2]*s[1];
                        opsd->RotationMatrix[1][2] = c[2]*s[0]*s[1]-c[0]*s[2];
                        opsd->RotationMatrix[2][2] = c[1]*c[2];
                        break;
                        }
        case Z1_X2_Y3 : {
                        opsd->RotationMatrix[0][0] =  c[0]*c[2]-s[0]*s[1]*s[2];
                        opsd->RotationMatrix[1][0] =  c[2]*s[0]+c[0]*s[1]*s[2];
                        opsd->RotationMatrix[2][0] = -c[1]*s[2];

                        opsd->RotationMatrix[0][1] = -c[1]*s[0];
                        opsd->RotationMatrix[1][1] =  c[0]*c[1];
                        opsd->RotationMatrix[2][1] =  s[1];

                        opsd->RotationMatrix[0][2] = c[0]*s[2]+c[2]*s[0]*s[1];
                        opsd->RotationMatrix[1][2] = s[0]*s[2]-c[0]*c[2]*s[1];
                        opsd->RotationMatrix[2][2] = c[1]*c[2];
                        break;
                        }
        default:        {// x-convention
                        opsd->RotationMatrix[0][0] = c[0]*c[2]-c[1]*s[0]*s[2];
                        opsd->RotationMatrix[1][0] = c[2]*s[0]+c[0]*c[1]*s[2];
                        opsd->RotationMatrix[2][0] = s[1]*s[2];

                        opsd->RotationMatrix[0][1] = -c[0]*s[2]     -c[1]*c[2]*s[0];
                        opsd->RotationMatrix[1][1] =  c[0]*c[1]*c[2]-s[0]*s[2];
                        opsd->RotationMatrix[2][1] =  c[2]*s[1];

                        opsd->RotationMatrix[0][2] =  s[0]*s[1];
                        opsd->RotationMatrix[1][2] = -c[0]*s[1];
                        opsd->RotationMatrix[2][2] =  c[2];
                        }
    }
    for (i=0;i<3;i++) {
        for (j=0;j<3;j++) {
            opsd->RotationMatrixT[i][j] = opsd->RotationMatrix[j][i];
        }
    }
}

scalar CalcModFhkl(int h, int k, int l, ordered_particles_param *opsparam, sasfit_param *param)
{
    scalar A, B, tmp;
    int i;
    A=0;
    B=0;
    for (i=0;i<opsparam->n;i++) {
        tmp = 2*M_PI*(h*opsparam->positions[i][0]+k*opsparam->positions[i][1]+l*opsparam->positions[i][2]);
        A=A+cos(tmp);
        B=B+sin(tmp);
    }
    return sqrt(A*A+B*B);
}

void set_f_hkl(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param)
{
    switch (ospparam->order_type_Selector) {
        case SC  :
        case BCT :
        case BCC :
        case FCC :
        case HCP :
        case HEX :
        case SQ  :
        case CREC :
        case LAM :
                ospparam->f_hkl=CalcModFhkl(h, k, l, ospparam,param);
                break;
        case la3d:  switch (100*abs(h)+10*abs(k)+abs(l)) {
                        case 211:
                        case 220:
                        case 321:
                        case 332:
                        case 400:
                        case 420:
                        case 422:
                        case 431:
                        case 440:
                        case 444:
                        case 521:
                        case 532:
                        case 541:
                        case 543:
                        case 552:   ospparam->f_hkl = 1;
                                    break;
                        default:    ospparam->f_hkl = 0;
                                    break;
                    }
                    break;
        case lm3m:  switch (100*abs(h)+10*abs(k)+abs(l)) {
                        case 110:
                        case 200:
                        case 211:
                        case 220:
                        case 222:
                        case 310:
                        case 321:
                        case 330:
                        case 332:
                        case 400:
                        case 411:
                        case 420:
                        case 422:
                        case 431:
                        case 433:   ospparam->f_hkl = 1;
                                    break;
                        default:    ospparam->f_hkl = 0;
                                    break;
                    }
                    break;
        case Pn3m:  switch (100*abs(h)+10*abs(k)+abs(l)) {
                        case 110:
                        case 111:
                        case 200:
                        case 211:
                        case 220:
                        case 221:
                        case 222:
                        case 310:
                        case 311:
                        case 321:
                        case 322:
                        case 330:
                        case 331:
                        case 332:
                        case 333:   ospparam->f_hkl = 1;
                                    break;
                        default:    ospparam->f_hkl = 0;
                                    break;
        }
        default:
                    sasfit_err("Unknown type of ordered mesoscopic structure\n");
                    ospparam->f_hkl = 0;
                    break;
    }
}

void set_g_hkl(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param) {
    int i;
    ospparam->ghklmod = 0;
    for (i=0;i<3;i++) {
        ospparam->ghkl[i]=h*ospparam->ast[i]+k*ospparam->bst[i]+l*ospparam->cst[i];
        ospparam->ghklmod=ospparam->ghklmod+gsl_pow_2(ospparam->ghkl[i]);
    }
    ospparam->ghklmod = sqrt(ospparam->ghklmod);
    return;
}

void set_psi_hkl(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param)
{
    scalar tmp;
    int i;
    tmp = 0;
    for (i=0;i<3;i++) {
        tmp = tmp+ospparam->q[i]*ospparam->ghkl[i];
    }
    ospparam->psi_hkl=acos(tmp/fabs(ospparam->Qmod*ospparam->ghklmod));
    return;
}

void CrossProduct( scalar *x, scalar *y, scalar *res) {
    res[0] = (-x[2]*y[1] + x[1]*y[2]);
    res[1] = ( x[2]*y[0] - x[0]*y[2]);
    res[2] = (-x[1]*y[0] + x[0]*y[1]);
}

scalar DotProduct(scalar *x, scalar *y) {
    return x[0]*y[0] + x[1]*y[1] + x[2]*y[2];
}

scalar SpatProduct(scalar *a, scalar *b, scalar *c) {
    scalar CP[3];
    CrossProduct(b,c,CP);
    return DotProduct(a,CP);
}

scalar CalcReciprocalLatticeVectors(scalar *av, scalar *bv, scalar *cv, scalar *astar, scalar *bstar, scalar *cstar) {
        scalar Volume;
        scalar tv[3];
        int i;
        Volume = SpatProduct(av,bv,cv);
        CrossProduct(bv,cv,tv);
        for (i=0;i<3;i++) astar[i]=2*M_PI/Volume * tv[i];
        CrossProduct(cv,av,tv);
        for (i=0;i<3;i++) bstar[i]=2*M_PI/Volume * tv[i];
        CrossProduct(av,bv,tv);
        for (i=0;i<3;i++) cstar[i]=2*M_PI/Volume * tv[i];
        return Volume;
}

scalar CalcDirectReciprocalLatticeVectors(ordered_particles_param *opsparam) {
        scalar Volume;
        scalar tv[3];
        int i;
        switch (opsparam->dim) {
            case 3:
                opsparam->a[0] = opsparam->ad;
                opsparam->a[1] = 0;
                opsparam->a[2] = 0;
                opsparam->b[0] = opsparam->bd*cos(opsparam->lgamma);
                opsparam->b[1] = opsparam->bd*sin(opsparam->lgamma);
                opsparam->b[2] = 0;
                opsparam->c[0] = cos(opsparam->lbeta);
                opsparam->c[1] = (cos(opsparam->lalpha)-cos(opsparam->lbeta)*cos(opsparam->lgamma))/sin(opsparam->lgamma);
                opsparam->c[2] = sqrt(1-gsl_pow_2(opsparam->c[0])-gsl_pow_2(opsparam->c[1]));
                for (i=0;i<3;i++) opsparam->c[i]=opsparam->cd*opsparam->c[i];
                Volume = SpatProduct(opsparam->a,opsparam->b,opsparam->c);
                CrossProduct(opsparam->b,opsparam->c,tv);
                for (i=0;i<3;i++) opsparam->ast[i]=2*M_PI/Volume * tv[i];
                CrossProduct(opsparam->c,opsparam->a,tv);
                for (i=0;i<3;i++) opsparam->bst[i]=2*M_PI/Volume * tv[i];
                CrossProduct(opsparam->a,opsparam->b,tv);
                for (i=0;i<3;i++) opsparam->cst[i]=2*M_PI/Volume * tv[i];
                break;
            case 2:
                opsparam->a[0] = opsparam->ad;
                opsparam->a[1] = 0;
                opsparam->a[2] = 0;
                opsparam->b[0] = opsparam->bd*cos(opsparam->lgamma);
                opsparam->b[1] = opsparam->bd*sin(opsparam->lgamma);
                opsparam->b[2] = 0;
                opsparam->c[0] = 0;
                opsparam->c[1] = 0;
                opsparam->c[2] = 0;

                opsparam->ast[0] = 2*M_PI/opsparam->ad;
                opsparam->ast[1] = -2*M_PI/opsparam->ad*cos(opsparam->lgamma)/sin(opsparam->lgamma);
                opsparam->ast[2] = 0;
                opsparam->bst[0] = 0;
                opsparam->bst[1] = 2*M_PI/opsparam->bd/sin(opsparam->lgamma);
                opsparam->bst[2] = 0;
                opsparam->cst[0] = 0;
                opsparam->cst[1] = 0;
                opsparam->cst[2] = 0;
                Volume=opsparam->ad*opsparam->bd*sin(opsparam->lgamma);
                break;
            case 1:
                opsparam->a[0] = opsparam->ad;
                opsparam->a[1] = 0;
                opsparam->a[2] = 0;
                opsparam->b[0] = 0;
                opsparam->b[1] = 0;
                opsparam->b[2] = 0;
                opsparam->c[0] = 0;
                opsparam->c[1] = 0;
                opsparam->c[2] = 0;

                opsparam->ast[0] = 2*M_PI/opsparam->ad;
                opsparam->ast[1] = 0;
                opsparam->ast[2] = 0;
                opsparam->bst[0] = 0;
                opsparam->bst[1] = 0;
                opsparam->bst[2] = 0;
                opsparam->cst[0] = 0;
                opsparam->cst[1] = 0;
                opsparam->cst[2] = 0;
                Volume=opsparam->ad;
                break;
            default:
                sasfit_out("Can't handle such a dimensionality\n");
                Volume = 0;
                break;
        }
        return Volume;
}

void R_mult_r(scalar R[3][3],scalar r[3]) {
    scalar t[3];
    t[0]=r[0];
    t[1]=r[1];
    t[2]=r[2];
    r[0] = R[0][0]*t[0]+R[0][1]*t[1]+R[0][2]*t[2];
    r[1] = R[1][0]*t[0]+R[1][1]*t[1]+R[1][2]*t[2];
    r[2] = R[2][0]*t[0]+R[2][1]*t[1]+R[2][2]*t[2];
}

void init_osp(ordered_particles_param *ospparam, sasfit_param *param)
{
    ops_setRotationMatrix(ospparam);
    ospparam->ex[0] = 1.0;
    ospparam->ex[1] = 0.0;
    ospparam->ex[2] = 0.0;

    ospparam->ey[0] = 0.0;
    ospparam->ey[1] = 1.0;
    ospparam->ey[2] = 0.0;

    ospparam->ez[0] = 0.0;
    ospparam->ez[1] = 0.0;
    ospparam->ez[2] = 1.0;

    switch (ospparam->order_type_Selector) {
// SC simple cubic
        case Pm3m:
        case SC  :
                ospparam->bd=ospparam->ad;
                ospparam->cd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 1;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 4*M_PI;
                ospparam->fphimax = M_PI/6.0;
                break;
// BCC Body-centered cubic
        case BCC :
                ospparam->bd=ospparam->ad;
                ospparam->cd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 2;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.5;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.5;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad*sqrt(3)*0.5;
                ospparam->Omega = 4*M_PI;
                break;
// BCCTWIN: twinned Body-centered cubic
        case BCCTWIN :
                ospparam->bd=ospparam->ad;
                ospparam->cd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 2;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.5;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.5;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad*sqrt(3)*0.5;
                ospparam->Omega = 4.0*M_PI;
                ospparam->fphimax = M_PI*sqrt(3)/8.0;
                break;
// FCC Face-centered cubic (also called cubic close packed)
        case Fm3m:
        case FCC :
                ospparam->bd=ospparam->ad;
                ospparam->cd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 4;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.0;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.5;
                ospparam->positions[2][0]=0.5;
                ospparam->positions[2][1]=0.0;
                ospparam->positions[2][2]=0.5;
                ospparam->positions[3][0]=0.5;
                ospparam->positions[3][1]=0.5;
                ospparam->positions[3][2]=0.0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad*sqrt(2)*0.5;
                ospparam->Omega = 4*M_PI;
                ospparam->fphimax = M_PI*sqrt(2)/6.0;
                break;
// FCCTWIN twinned Face-centered cubic (also called cubic close packed)
        case FCCTWIN :
                ospparam->bd=ospparam->ad;
                ospparam->cd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 4;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.0;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.5;
                ospparam->positions[2][0]=0.5;
                ospparam->positions[2][1]=0.0;
                ospparam->positions[2][2]=0.5;
                ospparam->positions[3][0]=0.5;
                ospparam->positions[3][1]=0.5;
                ospparam->positions[3][2]=0.0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad*sqrt(2)*0.5;
                ospparam->Omega = 4*M_PI;
                ospparam->fphimax = M_PI*sqrt(2)/6.0;
                break;
// HCP Hexagonal close-packed
        case P6_mmc:
        case HCP :
                ospparam->bd=ospparam->ad;
                ospparam->cd=sqrt(8./3.)*ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 120*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 2;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=2./3.;
                ospparam->positions[1][1]=1./3.;
                ospparam->positions[1][2]=0.5;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 4*M_PI;
                ospparam->fphimax = M_PI/(3*sqrt(2));
                break;
// HCPTWIN twinned Hexagonal close-packed
        case HCPTWIN :
                ospparam->bd=ospparam->ad;
                ospparam->cd=sqrt(8./3.)*ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 120*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 2;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=2./3.;
                ospparam->positions[1][1]=1./3.;
                ospparam->positions[1][2]=0.5;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 4*M_PI;
                ospparam->fphimax = M_PI/(3*sqrt(2));
                break;
// BCT: body centered tetragonal
        case  I4_mm:
        case BCT :
                ospparam->bd=ospparam->ad;
                ospparam->lalpha = 90*M_PI/180.;
                ospparam->lbeta = 90*M_PI/180.;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 3;
                ospparam->n = 2;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.5;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.5;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad*sqrt(3)*0.5;
                ospparam->Omega = 4*M_PI;
                break;
        case P6_mm:
        case HEX :
                ospparam->bd=ospparam->ad;
                ospparam->cd=0.0;
                ospparam->lalpha = 0;
                ospparam->lbeta = 0;
                ospparam->lgamma = 120*M_PI/180.;
                ospparam->dim = 2;
                ospparam->n = 1;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 2*M_PI;
                break;
        case P4_mm:
        case SQ  :
                ospparam->bd=ospparam->ad;
                ospparam->cd=0.0;
                ospparam->lalpha = 0;
                ospparam->lbeta = 0;
                ospparam->lgamma = 90*M_PI/180.;
                ospparam->dim = 2;
                ospparam->n = 1;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 2*M_PI;
                break;
        case cmm2:
        case CREC:
                ospparam->cd=0.0;
                ospparam->lalpha = 0;
                ospparam->lbeta = 0;
                ospparam->lgamma = 90.0*M_PI/180.;
                ospparam->dim = 2;
                ospparam->n = 2;
/*
                ospparam->lgamma = atan(PBD/PAD);
                ospparam->n = 1;
                ospparam->bd=sqrt(gsl_pow_2(PAD)+gsl_pow_2(PBD));
*/
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->positions[1][0]=0.5;
                ospparam->positions[1][1]=0.5;
                ospparam->positions[1][2]=0.0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = sqrt(gsl_pow_2(ospparam->ad)+gsl_pow_2(ospparam->bd))/2.0;
                ospparam->abar=PBD;
                if (ospparam->abar > ospparam->ad) ospparam->abar=ospparam->ad;
                if (ospparam->abar > ospparam->bd) ospparam->abar=ospparam->bd;
                ospparam->Omega = 2*M_PI;
                break;
        case LAM :
                ospparam->bd=0.0;
                ospparam->cd=0.0;
                ospparam->lalpha = 0;
                ospparam->lbeta = 0;
                ospparam->lgamma = 0;
                ospparam->dim = 1;
                ospparam->n = 1;
                ospparam->positions[0][0]=0;
                ospparam->positions[0][1]=0;
                ospparam->positions[0][2]=0;
                ospparam->Vd = CalcDirectReciprocalLatticeVectors(ospparam);
                ospparam->vd = ospparam->Vd;
                ospparam->abar = ospparam->ad;
                ospparam->Omega = 1;
                ospparam->fphimax = 1;
                break;
        default:    sasfit_err("Unknown type of ordered mesoscopic structure");
    }

    R_mult_r(MR,ospparam->a);
    R_mult_r(MR,ospparam->b);
    R_mult_r(MR,ospparam->c);
    R_mult_r(MR,ospparam->ast);
    R_mult_r(MR,ospparam->bst);
    R_mult_r(MR,ospparam->cst);

}

// 2026-12-23: K(a, b) = int_0^pi (1 + a psi^2)^-b sin psi dpsi of the Lorentzian (b = 1) and Pearson VII (b = nu)
// azimuthal peaks by 64-point Gauss-Legendre quadrature: for a pi^2 <= 1 directly on [0, pi]; otherwise the peak
// psi <= 1/sqrt(a) with psi = tan(theta)/sqrt(a) and the tail 1/sqrt(a) <= psi <= pi in ln psi. Relative accuracy
// <= 4e-13 for 1e-10 <= a <= 1e10, 1 <= b <= 100 against the closed form of the Python port (ops_core.k_power,
// checked with mpmath). Before: truncated Maple series, deviations up to 1e-10 (Lorentzian) and 5e-6 (Pearson nu = 1).
static scalar K_power(scalar a, scalar b)
{
	gsl_integration_glfixed_table *t;
	scalar s = 0, x, w, ra, e, u0, u1;
	size_t i;

	if (a <= 0) return 2.0;
	t = gsl_integration_glfixed_table_alloc(64);
	if (a*M_PI*M_PI <= 1.0) {
		for (i = 0; i < t->n; i++) {
			gsl_integration_glfixed_point(0.0, M_PI, i, &x, &w, t);
			s += w*pow(1.0 + a*x*x, -b)*sin(x);
		}
	} else {
		ra = sqrt(a);
		for (i = 0; i < t->n; i++) {	// peak: psi = tan(theta)/sqrt(a), 0 <= theta <= pi/4
			gsl_integration_glfixed_point(0.0, M_PI_4, i, &x, &w, t);
			s += w*pow(cos(x), 2.0*b - 2.0)*sin(tan(x)/ra)/ra;
		}
		u0 = -log(ra);
		u1 = log(M_PI);
		for (i = 0; i < t->n; i++) {	// tail: psi = exp(u)
			gsl_integration_glfixed_point(u0, u1, i, &x, &w, t);
			e = exp(x);
			s += w*pow(1.0 + a*e*e, -b)*sin(e)*e;
		}
	}
	gsl_integration_glfixed_table_free(t);
	return s;
}

scalar K(scalar x,ordered_particles_param *ospparam, sasfit_param *param) {
    scalar Kval, t1, t2 ,t3 ,t4, t5, t10, t12, t14, t16, t18, t22, t26;
    scalar t8, t9, t11, t13, t15, t17, t19, t24, t25, t35, t38, t39, t42, t43, t56, t58, t61, t65, t71, t73, t81, t83, t84,t89, t102, t104, t112, t136, t139, t150;
    scalar t28,t46, t54, t55,t57, t64, t70, t78, t94,t95,t100,t27,t31,t32,t47,t62;
    scalar t23, t29, t30,t36,t37,t40,t41,t66,t67,t107,t108,t111,t113,t114,t119,t124,t129,t140,t141,t152,t168,t169,t170,t171,t172,t173,t174,t176,t177,t178,t180,t183,t184,t193,t195,t197;
    scalar t206,t224,t213,t267,t274,t288,t291,t239,t277,t286,t328,t359,t378;
    scalar t6,t34,t48,t68,t7,t51,t20,t49,t53,t75,t98;
    scalar t33,t59,t69,t103,t106;
    scalar t88,t45,t116,t63,t21,t52,t76,t87,t85,t121,t60;
    scalar c, m;
    switch (ospparam->peak_shape_type_Selector) {
    case GAUSSIANPEAK   :   if (x > 0.1 ) {
                                Kval = 2*re_cerfi_z(1.0/(2.0*sqrt(x)),0);
                                Kval = Kval-re_cerfi_z(1.0/(2.0*sqrt(x)),M_PI*sqrt(x));
                                Kval = Kval+re_cerfi_z(-1.0/(2.0*sqrt(x)),M_PI*sqrt(x));
                                Kval = Kval*sqrt(M_PI/(16.0*x))*exp(-1.0/(4.0*x));
                                return Kval;
                            } else {
                                t1 = sqrt(M_PI);
                                t2 = sqrt(x);
                                t3 = 0.1e1 / t2;
                                t4 = t3 / 0.2e1;
                                t5 = im_w_of_z(-t4,0);
                                t10 = t2 * M_PI;
                                t12 = im_w_of_z(-t4,-t10);
                                t14 = M_PI * M_PI;
                                t16 = exp(x * t14);
                                t18 = t3 / t16;
                                t22 = im_w_of_z(-t4,t10);
                                t26 = -t1 * t5 * t3 / 0.2e1 - t1 * t12 * t18 / 0.4e1 - t1 * t22 * t18 / 0.4e1;
                                return t26;
                                Kval = 2-(M_PI*M_PI-4)*x+(48-12*M_PI+gsl_pow_4(M_PI))*x*x/2.0-(-1440+360*M_PI*M_PI-30*gsl_pow_4(M_PI)+gsl_pow_6(M_PI))*x*x*x/6.;
                            }
                            break;
    case LORENTZIANPEAK :   return K_power(x, 1.0);  // 2026-12-23: quadrature (was a truncated series, rel. error <= 1e-10)
    case PEARSON :          return K_power(x, ospparam->nu);  // 2026-12-23: quadrature (was truncated series, up to 5e-6 for nu = 1)
    default :               sasfit_err("UNKNOWN peak shape\nInform author if this happens!\n");
                            return 0.0;
    }
    return Kval;
}

scalar G(ordered_particles_param *ospparam, sasfit_param *param) {
    return exp(-gsl_pow_2(SIGMA_A*ABAR*QMOD));
}

scalar Lq_hkl(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param) {
    scalar x2,delta, gamma_nu, lnGnu_2, y, nu,x;
    int i;
    gsl_sf_result lnr, arg;

    gsl_set_error_handler_off();

    x2 = 0.0;
// doi: 10.1016.j.cis.2010.12.003
// S. Foerster et al./ Calculation of scattering-patterns of ordered nano- and mesoscale materials
// Advances in Colloid and Interface Science 163 (2011) 53-83
//
//    for (i=0;i<3;i++) {
//        x2 = x2+gsl_pow_2(ospparam->q[i]-ospparam->ghkl[i]);
//    }
// even though  the paper shows in eq. 82 the square of the vector difference I assume
// the sqare of the difference of the moduli of the two vectors needs to be used. here.
    x = ospparam->Qmod-ospparam->ghklmod;
    x2 = x*x;
    delta = ospparam->delta_q;
    nu = ospparam->nu;
    switch (ospparam->peak_shape_type_Selector) {
    case GAUSSIANPEAK   :   return 2.0/(M_PI*delta) * exp(-4.0*x2/(gsl_pow_2(delta)*M_PI));
                            break;
    case LORENTZIANPEAK :   return 2.0/(M_PI*delta) /(1.0+4.0*x2/gsl_pow_2(delta));
                            break;
    case BURGERMICHA    :   lnGnu_2 = gsl_sf_lngamma(0.5*nu);
                            gamma_nu = sqrt(M_PI)*exp(gsl_sf_lngamma((nu+1)/2.0)-lnGnu_2);
                            y = x2*gsl_pow_2(2.0/(M_PI*delta));
                            gsl_sf_lngamma_complex_e(0.5*nu,gamma_nu*y,&lnr,&arg);
                            return 2.0/(M_PI*delta)*gsl_pow_2(exp(lnr.val-lnGnu_2));
                            break;
    case PSEUDOVOIGT    :
    case PEARSON             :
                            return pow(1+gsl_pow_2(gsl_sf_beta(nu-0.5,0.5)*x/delta),-nu)/delta;
                            break;
    default :               sasfit_err("UNKNOWN peak shape\nInform author if this happens!\n");
                            return 0.0;
    }
}

scalar Lpsi_hkl(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param) {
    scalar cG, cL,cP, x, bhkl, ahkl, chkl, deltapsi, mq,nu;
    int i;
    cG=1.0;
    cL=1.0;
    cP = 1.0;
    deltapsi = ospparam->delta_psi;
    nu = ospparam->nu;
    x = ospparam->Qmod*ospparam->psi_hkl;
    switch (ospparam->peak_shape_type_Selector) {
    case GAUSSIANPEAK   :
                            ahkl = 4*gsl_pow_2(ospparam->ghklmod/deltapsi)/M_PI;
                            cG = 1.0/(2.0*M_PI*gsl_pow_2(ospparam->ghklmod)*K(ahkl,ospparam,param));
                            return cG * exp(-gsl_pow_2(2*x/deltapsi)/M_PI);
                            break;
    case LORENTZIANPEAK :
                            bhkl = 4*gsl_pow_2(ospparam->ghklmod/deltapsi);
                            cL = 1.0/(2.0*M_PI*gsl_pow_2(ospparam->ghklmod)*K(bhkl,ospparam,param));
                            return cL / (1.0+gsl_pow_2(2.0*x/deltapsi));
                            break;
    case PEARSON:
                            chkl = gsl_pow_2(gsl_sf_beta(nu-0.5,0.5)*ospparam->ghklmod/deltapsi); // 2026-11-28: (B g/delta_psi)^2 as in the peak shape (was (B/delta_psi)^2 (g/delta_psi)^2)
                            cP = 1.0/(2.0*M_PI*gsl_pow_2(ospparam->ghklmod)*K(chkl,ospparam,param));
                            return cP*pow(1+gsl_pow_2(gsl_sf_beta(nu-0.5,0.5)*x/deltapsi),-nu);
                            break;

    default :               sasfit_err("UNKNOWN peak shape\nInform author if this happens!\n");
                            return 0.0;
    }
}

scalar L_hkl_aniso(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param) {
    return  Lq_hkl(h,k,l,ospparam,param)*Lpsi_hkl(h,k,l,ospparam,param);
}

scalar L_hkl_iso(int h, int k, int l, ordered_particles_param *ospparam, sasfit_param *param) {
    scalar x, delta, gamma_nu, lnGnu_2, y, nu;
    gsl_sf_result lnr, arg;

    gsl_set_error_handler_off();

    x = ospparam->Qmod-ospparam->ghklmod;
    delta = ospparam->delta;
    nu = ospparam->nu;
    switch (ospparam->peak_shape_type_Selector) {
    case GAUSSIANPEAK   :   return 2/(M_PI*delta) * exp(-4.*x*x/(gsl_pow_2(delta)*M_PI));
                            break;
    case LORENTZIANPEAK :   return delta/(2*M_PI) / (x*x+gsl_pow_2(0.5*delta));
                            break;
    case BURGERMICHA    :   lnGnu_2 = gsl_sf_lngamma(0.5*nu);
                            gamma_nu = sqrt(M_PI)*exp(gsl_sf_lngamma((nu+1)/2.0)-lnGnu_2);
                            y = gsl_pow_2(2*x/(M_PI*delta));
                            gsl_sf_lngamma_complex_e(0.5*nu,gamma_nu*y,&lnr,&arg);
                            return 2.0/(M_PI*delta)*gsl_pow_2(exp(lnr.val-lnGnu_2));
                            break;
    case PEARSON:
                            return pow(1+gsl_pow_2(gsl_sf_beta(nu-0.5,0.5)*x/delta),-nu)/delta;
                            break;
    default :               sasfit_err("UNKNOWN peak shape\nInform author if this happens!\n");
                            return 0.0;
    }
}

scalar Lattice_Factor_aniso(ordered_particles_param *ospparam, sasfit_param *param)
{
    int h,k,l;
    scalar Z,prefactorZ;
    Z = 0.0;
    h=0;
    k=0;
    l=0;
    prefactorZ = gsl_pow_3(2*M_PI)/(ospparam->n*ospparam->vd);
// init_osp(ospparam,param);
    switch (ospparam->order_type_Selector) {
        case SC  :
        case BCC :
        case FCC :
        case HCP :
        case BCT :  for (h=-MAXHKL;h<=MAXHKL;h++) {
                        for (k=-MAXHKL;k<=MAXHKL;k++) {
                            for (l=-MAXHKL;l<=MAXHKL;l++) {
                                set_f_hkl(h,k,l,ospparam,param);
                                set_g_hkl(h,k,l,ospparam,param);
                                set_psi_hkl(h,k,l,ospparam,param);
                                if (h!=0 || k!=0 || l!=0) {
                                    Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_aniso(h,k,l,ospparam,param);
                                }
 //                               sasfit_out("%d %d %d %d %lf\n",h,k,l,ospparam->f_hkl,Z);
                            }
                        }
                    }
                    Z=Z*prefactorZ;
                    break;
        case HEX :
        case SQ  :
        case CREC:  l = 0;
                    for (h=-MAXHKL;h<=MAXHKL;h++) {
                        for (k=-MAXHKL;k<=MAXHKL;k++) {
                                set_f_hkl(h,k,l,ospparam,param);
                                set_g_hkl(h,k,l,ospparam,param);
                                set_psi_hkl(h,k,l,ospparam,param);
                                if (h!=0 || k!=0 || l!=0) {
                                    Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_aniso(h,k,l,ospparam,param);
                                }
                        }
                    }
                    Z=Z*prefactorZ;
                    break;
        case LAM :  k = 0;
                    l = 0;
                    for (h=-MAXHKL;h<=MAXHKL;h++) {
                                set_f_hkl(h,k,l,ospparam,param);
                                set_g_hkl(h,k,l,ospparam,param);
                                set_psi_hkl(h,k,l,ospparam,param);
                                if (h!=0 || k!=0 || l!=0) {
                                    Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_aniso(h,k,l,ospparam,param);
                                }
                    }
                    Z=Z*prefactorZ;
                    break;
        default:    sasfit_err("Unknown type of ordered mesoscopic structure");
    }
    return Z;
}

scalar Lattice_Factor_iso(ordered_particles_param *ospparam, sasfit_param *param)
{
    int h,k,l;
    scalar Z,prefactorZ;
    Z = 0.0;
    h=0;
    k=0;
    l=0;
    init_osp(ospparam,param);
    prefactorZ = pow(2*M_PI/ospparam->Qmod,ospparam->dim-1)*ospparam->cL/ (ospparam->n*ospparam->vd*ospparam->Omega);
    switch (ospparam->order_type_Selector) {
        case SC  :
        case BCC :
        case FCC :
        case HCP :
        case BCT :
                for (h=-MAXHKL;h<=MAXHKL;h++) {
                        for (k=-MAXHKL;k<=MAXHKL;k++) {
                            for (l=-MAXHKL;l<=MAXHKL;l++) {
                                set_f_hkl(h,k,l,ospparam,param);
                                set_g_hkl(h,k,l,ospparam,param);
                                if (h!=0 || k!=0 || l!=0) {
                                    Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_iso(h,k,l,ospparam,param);
                                }
                            }
                        }
                    }
                    Z=Z*prefactorZ;
                    break;
        case HEX :
        case SQ  :
        case CREC:
                for (h=-MAXHKL;h<=MAXHKL;h++) {
                        for (k=-MAXHKL;k<=MAXHKL;k++) {
                             set_f_hkl(h,k,l,ospparam,param);
                             set_g_hkl(h,k,l,ospparam,param);
                             if (h!=0 || k!=0 || l!=0) {
                                Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_iso(h,k,l,ospparam,param);
                             }
                        }
                    }
                    Z=Z*prefactorZ;
                    break;
        case LAM :
                    for (h=1;h<=MAXHKL;h++) {
                        set_f_hkl(h,k,l,ospparam,param);
                        set_g_hkl(h,k,l,ospparam,param);
                        if (h!=0 || k!=0 || l!=0) {
                            Z = Z+gsl_pow_2(ospparam->f_hkl)*L_hkl_iso(h,k,l,ospparam,param);
                        }
                    }
                    Z=Z*prefactorZ;
                    break;
        default:    sasfit_err("Unknown type of ordered mesoscopic structure");
    }
    return Z;
}

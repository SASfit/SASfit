/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef HARD_SPHERES_PRIVATE_H
#define HARD_SPHERES_PRIVATE_H

/*
 * Header file for the implementation of the form factor itself.
 */

// optional, depends on form factor implementation
#include <gsl/gsl_math.h>
#include <gsl/gsl_sf.h>

// mandatory, no adjustments necessary
#include <sasfit_common.h>

// mandatory, no adjustments necessary
#ifdef MAKE_SASFIT_PLUGIN
  // mandatory, no adjustments necessary
  #include <sasfit_plugin.h>

  SASFIT_PLUGIN_INFO_DECL;

#else


#endif

// adjust according to the plugins name
#include "sasfit_hard_spheres.h"
#include <gsl/gsl_math.h>
#include <gsl/gsl_deriv.h>

//
// add local defines here:
// #define P0 param->p[0]
//

#define R	param->p[0]
#define ETA	param->p[1]

// Rational-function approximation (RFA) of Yuste & Santos: coefficients of Phi(t) = (1+S1 t+S2 t^2+S3 t^3+S4 t^4)/
// (1+L1 t+L2 t^2). 2026-12-13: kept in a local struct (before: param->p[MAXPAR-1..MAXPAR-10], not reentrant).
typedef struct {
    double eta, S1, S2, S3, S4, L1, L2;
} hs_rfa_coef;
void hs_rfa_set(hs_rfa_coef *c, double eta, double zhs, double chi);
scalar hs_rfa_regfunc(scalar q, scalar r_hs, const hs_rfa_coef *c);
scalar hs_rfa_sq(scalar q, scalar r_hs, scalar eta, double (*Z)(double, void *), void *pam);
#endif // end of file


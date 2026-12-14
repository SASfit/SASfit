/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef LOCAL_PLANAR_MICELLES_PRIVATE_H
#define LOCAL_PLANAR_MICELLES_PRIVATE_H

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
#include "sasfit_local_planar_micelles.h"

//
// local defines and helpers of the local planar micelles (2026-12-10)
//
// common parameters: p[0], p[1] variant dependent (see below), then
#define LPM_V_BRUSH    param->p[2]
#define LPM_ETA_CORE   param->p[3]
#define LPM_ETA_BRUSH  param->p[4]
#define LPM_ETA_SOLV   param->p[5]
#define LPM_XSOLV_CORE param->p[6]
#define LPM_RG         param->p[7]
#define LPM_D          param->p[8]
#define LPM_SHAPE1     param->p[9]
#define LPM_SHAPE2     param->p[10]

// shape of the (thin) object the planar bilayer is folded into
#define LPM_DISC 0
#define LPM_SPH  1
#define LPM_ELL  2
#define LPM_CYL  3
// parametrisation of the core: plain (L_core, nagg), _lc / _tc (L_core, V_core), _nagg (nagg, V_core)
#define LPM_PLAIN 0
#define LPM_LC    1
#define LPM_NAGG  2

scalar lpm_planar_gauss_chains(scalar q, scalar Lc, scalar Rg, scalar d, scalar Nagg, scalar rc, scalar rs, scalar Pprime);
scalar lpm_surface(int shape, scalar a, scalar b);
scalar lpm_pprime(scalar q, int shape, scalar a, scalar b, sasfit_param * param);
scalar lpm_local_planar(scalar q, sasfit_param * param, int shape, int variant);
scalar lpm_local_planar_v(scalar q, sasfit_param * param, int dist, int shape, int variant);

#endif // end of file


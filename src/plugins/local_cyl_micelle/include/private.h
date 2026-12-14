/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef LOCAL_CYL_MICELLE_PRIVATE_H
#define LOCAL_CYL_MICELLE_PRIVATE_H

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
#include "sasfit_local_cyl_micelle.h"

//
// add local defines here:
// #define P0 param->p[0]
//
#define PARAM0 param->p[0]
#define PARAM1 param->p[1]
#define V_BRUSH param->p[2]
#define ETA_CORE param->p[3]
#define ETA_BRUSH param->p[4]
#define ETA_SOLV param->p[5]
#define XSOLV_CORE param->p[6]
#define RG param->p[7]
#define D param->p[8]
#define H  param->p[9]
#define NAGG param->p[MAXPAR-5]
#define N_AGG param->p[MAXPAR-4]
#define V_CORE param->p[MAXPAR-3]
#define R param->p[MAXPAR-2]
#define Q param->p[MAXPAR-1]

//
// local defines and helpers (implemented 2026-12-11 from the libsasfit functions CYL/WORM/ROD+Chains(RW),
// ROD+R^-a, ROD+Gauss and ROD+Exp, see lcm_utils in utils_loc_cyl.c)
//
#define LCM_PLAIN 0
#define LCM_RC    1
#define LCM_NAGG  2

#define LCM_CHAINS 0
#define LCM_RMA    1
#define LCM_GAUSS  2
#define LCM_EXP    3

scalar lcm_rod_pp(scalar q, scalar len);
scalar lcm_kholodenko(scalar q, scalar l, scalar L, sasfit_param * param);
scalar lcm_cyl_chains(scalar q, sasfit_param * param, int variant);
scalar lcm_worm_chains(scalar q, sasfit_param * param, int variant);
scalar lcm_rod_profile(scalar q, sasfit_param * param, int profile, int variant);
scalar lcm_volume(scalar x, sasfit_param * param, int dist, int shape, int variant);

#endif // end of file


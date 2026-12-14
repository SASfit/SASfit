/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef TWOYUKAWA_PRIVATE_H
#define TWOYUKAWA_PRIVATE_H

/*
 * Header file for the implementation of the form factor itself.
 */

// optional, depends on form factor implementation
#include <gsl/gsl_math.h>
#include <gsl/gsl_sf.h>
#include <gsl/gsl_const_num.h>
#include "2Y_TwoYukawa.h"
#include "2Y_PairCorrelation.h"
#include "2Y_OneYukawa.h"
#include <gsl/gsl_spline.h>

#define NR 65536

#ifndef SASFIT_THREAD_LOCAL
#if defined(_MSC_VER)
#define SASFIT_THREAD_LOCAL __declspec(thread)
#else
#define SASFIT_THREAD_LOCAL __thread
#endif
#endif
//#define NR 16384

// 2026-12-13: g(r) spline of sq_two_yukawa_gr per thread (was shared between threads)
static SASFIT_THREAD_LOCAL gsl_interp_accel * acc_spline=NULL;
static SASFIT_THREAD_LOCAL gsl_spline * grsteffen_T=NULL;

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
#include "sasfit_twoyukawa.h"

// sasfit_sq_two_yukawa.c: phi, Z1 > Z2 and K1, K2 from the parameters, without changing them (2026-12-13)
int twoyukawa_reduced_params(sasfit_param * param, scalar *phi, scalar *Z1, scalar *Z2, scalar *K1, scalar *K2);

//
// add local defines here:
// #define P0 param->p[0]
//

#endif // end of file


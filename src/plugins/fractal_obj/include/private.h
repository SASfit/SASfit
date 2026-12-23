/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef FRACTAL_OBJ_PRIVATE_H
#define FRACTAL_OBJ_PRIVATE_H

/*
 * Header file for the implementation of the form factor itself.
 */

// optional, depends on form factor implementation
#include <gsl/gsl_math.h>
#include <gsl/gsl_sf.h>

// mandatory, no adjustments necessary
#include <sasfit_common.h>

// 2026-12-23: panel quadrature of int_0^xmax x^beta f(x) sin(qx)/(qx) dx (sasfit_fractal_utils.c); f(x, c) is smooth
typedef scalar (*sasfit_fractal_fun)(scalar x, const scalar *c);
scalar sasfit_fractal_oscillatory(scalar q, sasfit_fractal_fun f, const scalar *c, scalar xmax, scalar beta,
                                  scalar hmax, int grade);

// mandatory, no adjustments necessary
#ifdef MAKE_SASFIT_PLUGIN
  // mandatory, no adjustments necessary
  #include <sasfit_plugin.h>

  SASFIT_PLUGIN_INFO_DECL;
scalar sphere_f(scalar, scalar, scalar);

#else


#endif

// adjust according to the plugins name
#include "sasfit_fractal_obj.h"

//
// add local defines here:
// #define P0 param->p[0]
//

#endif // end of file


/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef HYPERBRANCHED_POLYMER_PRIVATE_H
#define HYPERBRANCHED_POLYMER_PRIVATE_H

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
#include "sasfit_hyperbranched_polymer.h"

/*
 * Positive auxiliary functions of the comb and dendrimer form factors (2026-11-24): with them the closed forms
 * need no subtraction of O(x^2) terms to get O(x^4) results (the direct forms lost digits for small q R).
 *   hbp_g(z)  = (exp(-z) - 1 + z)/z^2     (1/2 at 0)
 *   hbp_h(z)  = (1 - exp(-z))/z           (1 at 0)
 *   hbp_gplus(c, &r1, &r2, &inv): r1 = G+(c)/H+(c), r2 = G+(c)/H+(c)^2, inv = 1/H+(c) with
 *   G+(c) = (exp(c) - 1 - c)/c^2, H+(c) = (exp(c) - 1)/c, without overflow for large c
 */
static scalar hbp_g(scalar z)
{
	scalar s, t;
	int n;
	if (fabs(z) < 0.1) {
		s = 0.0; t = 0.5;
		for (n = 1; n < 14; n++) { s += t; t = -t*z/(n+2); }
		return s;
	}
	return (expm1(-z) + z)/(z*z);
}
static scalar hbp_h(scalar z)
{
	if (z == 0.0) return 1.0;
	return -expm1(-z)/z;
}
static void hbp_gplus(scalar c, scalar *r1, scalar *r2, scalar *inv)
{
	scalar s, t, hp, em;
	int n;
	if (c < 0.1) {
		s = 0.0; t = 0.5;
		for (n = 1; n < 14; n++) { s += t; t = t*c/(n+2); }
		hp = (c == 0.0) ? 1.0 : expm1(c)/c;
		*r1 = s/hp; *r2 = s/(hp*hp); *inv = 1.0/hp;
		return;
	}
	em = exp(-c);
	*r1 = (1.0 - (1.0 + c)*em)/(c*(-expm1(-c)));
	*r2 = (em - (1.0 + c)*em*em)/gsl_pow_2(expm1(-c));
	*inv = c*em/(-expm1(-c));
}


//
// add local defines here:
// #define P0 param->p[0]
//

#endif // end of file


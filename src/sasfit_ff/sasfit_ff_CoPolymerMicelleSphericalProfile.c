/*
 * src/sasfit_ff/sasfit_ff_CoPolymerMicelleSphericalProfile.c
 *
 * Copyright (c) 2008-2009, Paul Scherrer Institute (PSI)
 *
 * This file is part of SASfit.
 *
 * SASfit is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * SASfit is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with SASfit.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 *   Ingo Bressler (ingo.bressler@bam.de)
 */


#include <gsl/gsl_math.h>
#include <gsl/gsl_sf.h>
#include "include/sasfit_ff_utils.h"

/*
 * CopolymerMicelleR^-a: spherical block copolymer micelle, core radius Rc made of Nagg = 4/3 pi Rc^3 / Vc
 * core blocks, corona between Rc and Rc+t with a density profile r^-alpha, chain self term = worm-like chain with
 * excluded volume (sasfit_ff_WormLikeChainEXV, contour length L, Kuhn length b).
 * Parameters: Rc, Vc, Vsh, rho_c, rho_sh, rho_solv, alpha, t, L, b
 *
 * The corona must be able to take up the Nagg chains (volume Nagg*Vsh) at a polymer volume fraction <= 1 at Rc:
 * - if a compact corona needs t_min >= t, the corona is compact (alpha = 0) with thickness t_min;
 * - else, if 4 pi Rc^alpha int_Rc^Rc+t r^(2-alpha) dr < Nagg Vsh, alpha is reduced to the value that fits
 *   (root of ((Rc+t)/Rc)^x - 1 = x/c0, x = 3-alpha, c0 = 4 pi Rc^3/(Nagg Vsh), via the Lambert W function).
 *
 * Fixed 2026-12-10 (function had not been compiled since the move of the R^-a profiles into the plugin
 * spherical_ellipsoidal_micelles): the corona capacity missed the factor Rc^alpha of its first term, the corona
 * amplitude was normalised with the requested alpha instead of the reduced one (F_sh(0) != 1), the Lambert branch
 * is now the non-trivial one for any c0 ln((Rc+t)/Rc), and alpha = 3 is handled in the capacity.
 */

static scalar cpm_rma_ave_core(scalar x, sasfit_param * param)
{
	scalar Q, alpha, u;
	Q = param->p[0];
	alpha = param->p[1];
	u = Q*x;
	if (u == 0.0) return pow(x,-alpha) * 4.0*M_PI * x*x;
	return pow(x,-alpha) * 4.0*M_PI * x*x * sin(u)/u;
}

static scalar cpm_rma_norm(scalar Rc, scalar Rm, scalar alpha)
{
	if (alpha == 3.0) return 4.0*M_PI*log(Rm/Rc);
	return 4.0/(3.0-alpha)*M_PI*(pow(Rm,3.0-alpha)-pow(Rc,3.0-alpha));
}

scalar sasfit_ff_CoPolymerMicelleSphericalProfile(scalar q, sasfit_param * param)
{
	scalar Plocal, Psh, Fsh, Fc, Pc, Nagg, b_c, b_sh, tmin, alpha_eff, c0, lr, wa, wb, w, Rm;
	scalar Rc, Vc, Vsh, rho_c, rho_sh, rho_solv, alpha, t, L, b;
	gsl_sf_result r0, rm1;
	int s0, sm1;
	sasfit_param subParam;

	SASFIT_ASSERT_PTR(param);

	sasfit_get_param(param, 10, &Rc, &Vc, &Vsh, &rho_c, &rho_sh, &rho_solv, &alpha, &t, &L, &b);

	SASFIT_CHECK_COND1((q < 0.0), param, "q(%lg) < 0",q);
	SASFIT_CHECK_COND1((Rc <= 0.0), param, "Rc(%lg) <= 0",Rc);
	SASFIT_CHECK_COND1((Vc <= 0.0), param, "Vc(%lg) <= 0",Vc);
	SASFIT_CHECK_COND1((Vsh < 0.0), param, "Vsh(%lg) < 0",Vsh);
	SASFIT_CHECK_COND1((t < 0.0), param, "t(%lg) < 0",t);
	SASFIT_CHECK_COND1((alpha < 0.0), param, "alpha(%lg) < 0",alpha);

	Nagg = 4./3. * M_PI * Rc*Rc*Rc / Vc;
	b_c  = Vc  * (rho_c  - rho_solv);
	b_sh = Vsh * (rho_sh - rho_solv);

	Fc = sasfit_sphere_fc(q, Rc);
	Pc = Fc*Fc;

	// minimum thickness of a compact corona
	tmin = cbrt(Rc*Rc*Rc + 3.0/(4.0*M_PI)*Vsh*Nagg) - Rc;
	alpha_eff = alpha;
	if (tmin >= t) {
		alpha_eff = 0.0;
	} else {
		tmin = t;
		if (pow(Rc,alpha)*cpm_rma_norm(Rc, Rc+t, alpha) < Nagg*Vsh) {
			c0 = 4.0*M_PI*Rc*Rc*Rc/(Nagg*Vsh);
			lr = log((Rc+t)/Rc);
			// both branches of W(-c0 lr e^(-c0 lr)): one is the trivial root W = -c0 lr
			s0  = gsl_sf_lambert_W0_e(-c0*lr*exp(-c0*lr), &r0);
			sm1 = gsl_sf_lambert_Wm1_e(-c0*lr*exp(-c0*lr), &rm1);
			wa = (s0 == GSL_SUCCESS) ? r0.val : -c0*lr;
			wb = (sm1 == GSL_SUCCESS) ? rm1.val : -c0*lr;
			w = (fabs(wa+c0*lr) > fabs(wb+c0*lr)) ? wa : wb;
			alpha_eff = 3.0 + c0 + w/lr;
			if (alpha_eff < 0.0) alpha_eff = 0.0;
		}
	}

	if ((tmin == 0.0) || (b_sh == 0.0)) {
		Fsh = Psh = 0.0;
	} else {
		Rm = Rc+tmin;
		sasfit_init_param( &subParam );
		subParam.p[0] = q;
		subParam.p[1] = alpha_eff;
		Fsh = sasfit_integrate(Rc, Rm, cpm_rma_ave_core, &subParam) / cpm_rma_norm(Rc, Rm, alpha_eff);
		SASFIT_CHECK_SUB_ERR(param, subParam);
		Psh = Fsh*Fsh;
	}

	sasfit_init_param( &subParam );
	subParam.p[0] = 1.0;
	subParam.p[1] = L;
	subParam.p[2] = b;
	subParam.p[3] = 0.0;
	Plocal = sasfit_ff_WormLikeChainEXV(q, &subParam);
	SASFIT_CHECK_SUB_ERR(param, subParam);

	return  Nagg*Nagg       * b_c  * b_c  * Pc +
		Nagg*(Nagg-1.0) * b_sh * b_sh * Psh * ((Nagg < 1) ?  0 : 1) +
		2.0*Nagg*Nagg   * b_c  * b_sh * Fc * Fsh +
		Nagg            * b_sh * b_sh * Plocal;
}

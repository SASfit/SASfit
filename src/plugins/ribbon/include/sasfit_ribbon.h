/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_RIBBON_H
#define SASFIT_PLUGIN_RIBBON_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_ribbon.h
 * Public available functions and descriptions of the ribbon plugin.
 */

/**
 * \def sasfit_ribbon_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_ribbon_EXPORTS)
	#ifdef sasfit_ribbon_DLLEXP
	#undef sasfit_ribbon_DLLEXP
	#endif
	#define sasfit_ribbon_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_ribbon_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_ribbon_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_ribbon_w_sd ################ */
/** 
 * \defgroup ff_ribbon_w_sd ribbon_w_sd
 * \ingroup ff_plugins_polyhedra
 *
 * \brief ribbon (thin rod of length C, rectangular cross section A x B, A << B) with Schulz distributions of A and B
 *
 * \f[I(q) = \eta^2 C^2 P_\mathrm{rod}(qC)\,\langle a^2 j_0^2(qa/2)\rangle\,\langle b^2 F(qb/2)\rangle,\quad
 *   F(x) = {}_1F_2(\tfrac12;\tfrac32,2;-x^2)\f]
 * (F = in-plane orientation average of the width factor). Schulz averages: closed form for A;
 * \f$\langle b^2 F\rangle = 2\int_0^1 K(w)\,\mathrm{Re}[k(k+1)\theta^2(1-iq\theta w)^{-(k+2)}]\,dw\f$,
 * \f$K(w)=\frac{2}{\pi}[\ln\frac{1+\sqrt{1-w^2}}{w}-\sqrt{1-w^2}]\f$, \f$k=B^2/\sigma_B^2\f$, \f$\theta=\sigma_B^2/B\f$
 * (exact; until 2026-11-18 the 3F2 was evaluated with sasfit_pfq and replaced by the asymptote 2B/q at large q).
 * \f$I(0) = \eta^2 C^2 (A^2+\sigma_A^2)(B^2+\sigma_B^2)\f$.
 *
 * Called peaks_ribbon_w_sd until 2026-12-24 (the prefix filed this form factor among the peaks).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>thickness of the ribbon (mean for ribbon_w_sd)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>standard deviation of A (Schulz)</td>
 *       <td>(default=0.5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b B</td>
 *       <td>width of the ribbon (mean for ribbon_w_sd)</td>
 *       <td>(default=20)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_B</td>
 *       <td>standard deviation of B (Schulz)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>length of the ribbon (thin rod)</td>
 *       <td>(default=200)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>scattering length density contrast</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ribbon_w_sd
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_w_sd(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ribbon_w_sd
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_w_sd_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ribbon_w_sd
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_w_sd_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ribbon_w_sd ################ */

/* ################ start ff_ribbon_mono ################ */
/** 
 * \defgroup ff_ribbon_mono ribbon_mono
 * \ingroup ff_plugins_polyhedra
 *
 * \brief ribbon (thin rod of length C, rectangular cross section A x B, A << B)
 *
 * \f[I(q) = \eta^2 C^2 P_\mathrm{rod}(qC)\,(AB)^2 j_0^2(qA/2)\,F(qB/2),\quad
 *   F(x) = {}_1F_2(\tfrac12;\tfrac32,2;-x^2) = \frac{1}{x}\Big[J_1(2x)+2\sum_{k\ge1}J_{2k+1}(2x)\Big]\f]
 * (Miller recurrence, exact; until 2026-11-18 sasfit_pfq for qB/2 <= 3 and the asymptote 2/(qB) above,
 * errors up to 2.3 %). \f$I(0) = (\eta ABC)^2\f$, volume ABC.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b A</td>
 *       <td>thickness of the ribbon (mean for ribbon_w_sd)</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b B</td>
 *       <td>width of the ribbon (mean for ribbon_w_sd)</td>
 *       <td>(default=20)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>length of the ribbon (thin rod)</td>
 *       <td>(default=200)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>scattering length density contrast</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ribbon_mono
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_mono(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ribbon_mono
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_mono_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ribbon_mono
 *
 * \sa sasfit_ribbon.h, ff_plugins_polyhedra
 */
sasfit_ribbon_DLLEXP scalar sasfit_ff_ribbon_mono_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ribbon_mono ################ */


#endif // this file


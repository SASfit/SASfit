/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_HS_PLUS_SHOULDER_OR_WELL_H
#define SASFIT_PLUGIN_HS_PLUS_SHOULDER_OR_WELL_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_hs_plus_shoulder_or_well.h
 * Public available functions and descriptions of the hs_plus_shoulder_or_well plugin.
 */

/**
 * \def sasfit_hs_plus_shoulder_or_well_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_hs_plus_shoulder_or_well_EXPORTS)
	#ifdef sasfit_hs_plus_shoulder_or_well_DLLEXP
	#undef sasfit_hs_plus_shoulder_or_well_DLLEXP
	#endif
	#define sasfit_hs_plus_shoulder_or_well_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_hs_plus_shoulder_or_well_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_hs_plus_shoulder_or_well_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_sticky_hard_sphere ################ */
/**
 * \defgroup sq_sticky_hard_sphere Sticky Hard Sphere
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Sticky hard spheres: Baxter adhesive spheres in the Percus-Yevick approximation
 *
 * Hard spheres of diameter 2 RHS with an infinitely narrow adhesive well of stickiness tau
 * [Baxter, J. Chem. Phys. 49, 2770 (1968); Menon et al., J. Chem. Phys. 95, 9186 (1991)].
 * Small tau = strong adhesion; a solution exists only for tau >= tau_min(fp) (about 0.09 at fp = 0.2).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance 2 RHS</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b tau</td>
 *       <td>stickiness parameter (Baxter), tau >= tau_min(fp)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sticky_hard_sphere
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sticky_hard_sphere
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sticky_hard_sphere
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sticky_hard_sphere ################ */

/* ################ start sq_sticky_hard_sphere_2 ################ */
/**
 * \defgroup sq_sticky_hard_sphere_2 Sticky Hard Sphere 2
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Sticky hard spheres with an adhesive layer of width Delta (Baxter, Percus-Yevick)
 *
 * Baxter's solution for the contact distance sigma = 2 RHS + Delta and the volume fraction fp (sigma/2 RHS)^3;
 * the adhesion is the limit of a square well on 2 RHS < r < sigma.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard core radius</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard cores</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b tau</td>
 *       <td>stickiness parameter (Baxter), tau >= tau_min</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>width of the adhesive layer, contact distance 2 RHS + Delta</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sticky_hard_sphere_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere_2(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sticky_hard_sphere_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere_2_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sticky_hard_sphere_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_sticky_hard_sphere_2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sticky_hard_sphere_2 ################ */

/* ################ start sq_square_well_potential ################ */
/**
 * \defgroup sq_square_well_potential Square Well Potential
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Square well, Sharma-Sharma: square-well tail on a Carnahan-Starling hard-sphere c(r)
 *
 * c(r) = epsi/kT for 2 RHS < r < lambda 2 RHS (mean spherical approximation for the well)
 * [Sharma & Sharma, Physica A 89, 213 (1977)]; epsi/kT > 0 attractive well, < 0 repulsive shoulder.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance 2 RHS</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b epsi/kT</td>
 *       <td>well depth in units of kT (> 0 attractive)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>relative square well width, lambda >1\ntotal width Delta=2 RHS (lambda-1)</td>
 *       <td>(default=1.5)</td>
 *       <td>(1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_square_well_potential ################ */

/* ################ start sq_square_well_potential_2 ################ */
/**
 * \defgroup sq_square_well_potential_2 Square Well Potential 2
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Narrow square well, first order in the density (dilute systems only)
 *
 * S(q) = 1 + n f(q) with the Mayer function f of a hard core of diameter 2 RHS and a thin well of
 * width Delta at contact; second-virial level, valid for fp <~ 0.05 (S(0) < 0 for large fp).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance 2 RHS</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres (dilute, fp <~ 0.05)</td>
 *       <td>(default=0.02)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b epsi/kT</td>
 *       <td>well depth in units of kT (attractive)</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Delta</td>
 *       <td>well width (absolute, Delta << 2 RHS)</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_square_well_potential_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential_2(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_potential_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential_2_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_potential_2
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_potential_2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_square_well_potential_2 ################ */

/* ################ start sq_thin_square_well_potential ################ */
/**
 * \defgroup sq_thin_square_well_potential Thin Square Well Potential
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Thin square well (Menon, Manohar & Rao), Baxter-type Percus-Yevick solution
 *
 * Well of depth U/kT on 2 RHS < r < 2 RHS/(1-epsilon), mapped on the stickiness
 * tau = exp(-U/kT)/(12 epsilon) [Menon, Manohar & Rao, J. Chem. Phys. 95, 9186 (1991)].
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b U/kT</td>
 *       <td>well depth in units of kT (> 0 attractive)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>relative well width, epsilon = Delta/(2 RHS + Delta), up to about 0.05</td>
 *       <td>(default=0.05)</td>
 *       <td>(0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_thin_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_thin_square_well_potential(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thin_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_thin_square_well_potential_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_thin_square_well_potential
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_thin_square_well_potential_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_thin_square_well_potential ################ */


/* ################ start sq_two_piecewise_constant ################ */
/**
 * \defgroup sq_two_piecewise_constant two piecewise constant
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Hard spheres with two square steps (shoulders or wells), rational-function approximation
 *
 * [Santos, Yuste & Lopez de Haro, Condens. Matter Phys. 15, 23602 (2012); Santos et al., J. Chem. Phys.
 * 139, 074505 (2013)]; the variant RFA1, RFA2 or their mean is selected by robertus_p (1, 2, other).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance sigma = 2 RHS</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>(0;1]</td>
 *      </tr><tr>
 *       <td>\b delta1</td>
 *       <td>width of the first step, sigma < r < sigma + delta1</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b E1/kBT</td>
 *       <td>height of the first step in units of kBT (> 0 shoulder, < 0 well)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta2</td>
 *       <td>width of the second step, sigma + delta1 < r < sigma + delta1 + delta2</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b E2/kBT</td>
 *       <td>height of the second step in units of kBT (> 0 shoulder, < 0 well)</td>
 *       <td>(default=-0.3)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_two_piecewise_constant
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_two_piecewise_constant(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_piecewise_constant
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_two_piecewise_constant_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_two_piecewise_constant
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_two_piecewise_constant_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_two_piecewise_constant ################ */

/* ################ start sq_square_well_zepeda_lopez ################ */
/**
 * \defgroup sq_square_well_zepeda_lopez Square Well (Zepeda-Lopez)
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Square well, Zepeda-Lopez et al.: Verlet-Weis Percus-Yevick core plus the Mayer function of the well
 *
 * [Zepeda-Lopez, Torres-Carbajal, Ramirez-Gonzalez & Medina-Noyola, arXiv:1906.09894 (2019)];
 * its linearisation exp(epsi/kT) - 1 -> epsi/kT is a Sharma-Sharma-type result.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance 2 RHS</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b epsi/kT</td>
 *       <td>well depth in units of kT (> 0 attractive)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>relative square well width, lambda >1\ntotal width Delta=2 RHS (lambda-1)</td>
 *       <td>(default=1.5)</td>
 *       <td>(1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_square_well_zepeda_lopez
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_zepeda_lopez(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_zepeda_lopez
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_zepeda_lopez_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_zepeda_lopez
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_zepeda_lopez_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_square_well_zepeda_lopez ################ */


/* ################ start sq_square_well_zepeda_lopez ################ */
/**
 * \defgroup sq_square_well_nonlin_orpa Square Well (nonlin. ORPA)
 * \ingroup sq_plugins_sticky_hard_sphere
 *
 * \brief Square well, nonlinear optimized random phase approximation (ORPA, Pini-Parola-Reatto)
 *
 * [Pini, Parola & Reatto, Mol. Phys. 100, 1507 (2002), arXiv:cond-mat/0109311]: core condition imposed
 * by a cubic polynomial in c(r), solved numerically; no solution inside the liquid-vapour coexistence region.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b RHS</td>
 *       <td>hard sphere radius, contact distance 2 RHS</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b fp</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b epsi/kT</td>
 *       <td>well depth in units of kT (> 0 attractive)</td>
 *       <td>(default=0.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>relative square well width, lambda >1\ntotal width Delta=2 RHS (lambda-1)</td>
 *       <td>(default=1.5)</td>
 *       <td>(1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_square_well_nonlin_orpa
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_nonlin_orpa(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_nonlin_orpa
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_nonlin_orpa_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_square_well_nonlin_orpa
 *
 * \sa sasfit_hs_plus_shoulder_or_well.h, sq_plugins_sticky_hard_sphere
 */
sasfit_hs_plus_shoulder_or_well_DLLEXP scalar sasfit_sq_square_well_nonlin_orpa_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_square_well_nonlin_orpa ################ */

#endif // this file


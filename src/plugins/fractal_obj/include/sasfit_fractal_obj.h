/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_FRACTAL_OBJ_H
#define SASFIT_PLUGIN_FRACTAL_OBJ_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_fractal_obj.h
 * Public available functions and descriptions of the fractal_obj plugin.
 */

/**
 * \def sasfit_fractal_obj_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_fractal_obj_EXPORTS)
	#ifdef sasfit_fractal_obj_DLLEXP
	#undef sasfit_fractal_obj_DLLEXP
	#endif
	#define sasfit_fractal_obj_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_fractal_obj_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_fractal_obj_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_mass_fractal__exp__x_a__cut_off_ ################ */
/** 
 * \defgroup sq_mass_fractal__exp__x_a__cut_off_ Mass Fractal (Exp(-x^a) Cut-Off)
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Mass fractal with stretched-exponential cut-off exp(-(r/xi)^alpha), by numerical integration
 *
 * S = 1 + D/r0^D int_0^inf r^(D-1) exp(-(r/xi)^alpha) j0(q r) dr; alpha = 1 is the Teixeira and alpha = 2 the
 * Gaussian cut-off. For q xi > 100 the power law matched at q xi = 100 is used.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b r0</td>
 *       <td>radius r0 of the building blocks (monomers)</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>cut-off length xi of the fractal correlations</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;3]</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>exponent alpha of the cut-off function exp(-(r/xi)^alpha)</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_mass_fractal__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp__x_a__cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp__x_a__cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_mass_fractal__exp__x_a__cut_off_ ################ */

/* ################ start sq_mass_fractal__overapsph_cut_off_ ################ */
/** 
 * \defgroup sq_mass_fractal__overapsph_cut_off_ Mass Fractal (OverapSph Cut-Off)
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Mass fractal with overlap-sphere cut-off (1 + r/(4 xi))(1 - r/(2 xi))^2 for r below 2 xi
 *
 * [Sorensen, Aerosol Sci. Technol. 35, 648 (2001)]: cut-off = overlap volume of two spheres of radius xi.
 * Numerical integration; for q xi > 50 the power law matched at q xi = 50.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b r0</td>
 *       <td>radius r0 of the building blocks (monomers)</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>radius xi of the cluster (the correlations end at 2 xi)</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;3]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_mass_fractal__overapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__overapsph_cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__overapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__overapsph_cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__overapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__overapsph_cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_mass_fractal__overapsph_cut_off_ ################ */

/* ################ start sq_mass_fractal__gaussian_cut_off_ ################ */
/** 
 * \defgroup sq_mass_fractal__gaussian_cut_off_ Mass Fractal (Gaussian Cut-Off)
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Mass fractal with Gaussian cut-off: S = 1 + (D/2) Gamma(D/2) (xi/r0)^D 1F1(D/2; 3/2; -(q xi)^2/4)
 *
 * [Sorensen, Aerosol Sci. Technol. 35, 648 (2001)]: cut-off function exp(-(r/xi)^2);
 * S(0) = 1 + Gamma(D/2+1) (xi/r0)^D.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b r0</td>
 *       <td>radius r0 of the building blocks (monomers)</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>cut-off length xi of the fractal correlations (at least r0)</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_mass_fractal__gaussian_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__gaussian_cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__gaussian_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__gaussian_cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__gaussian_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__gaussian_cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_mass_fractal__gaussian_cut_off_ ################ */

/* ################ start sq_mass_fractal__exp_cut_off_ ################ */
/** 
 * \defgroup sq_mass_fractal__exp_cut_off_ Mass Fractal (Exp Cut-Off)
 * \ingroup sq_plugins_fractal_objects
 *
 * \brief Mass fractal with exponential cut-off (Teixeira): S = 1 + D Gamma(D-1) sin((D-1) atan(q xi)) / ((q r0)^D (1+1/(q xi)^2)^((D-1)/2))
 *
 * [Teixeira, J. Appl. Cryst. 21, 781 (1988)]: pair correlation n g(r) = D/(4 pi r0^D) r^(D-3) exp(-r/xi);
 * S(0) = 1 + Gamma(D+1) (xi/r0)^D.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b r0</td>
 *       <td>radius r0 of the building blocks (monomers)</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b xi</td>
 *       <td>cut-off length xi of the fractal correlations (at least r0)</td>
 *       <td>(default=100)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>mass fractal dimension D</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_mass_fractal__exp_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp_cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__exp_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp_cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_mass_fractal__exp_cut_off_
 *
 * \sa sasfit_fractal_obj.h, sq_plugins_fractal_objects
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_sq_mass_fractal__exp_cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_mass_fractal__exp_cut_off_ ################ */

/* ################ start ff_fisher_burford ################ */
/** 
 * \defgroup ff_fisher_burford Fisher-Burford
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of Fisher-Burford function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration (xi^2=Rg^2/3)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_fisher_burford
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_fisher_burford(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fisher_burford
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_fisher_burford_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fisher_burford
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_fisher_burford_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_fisher_burford ################ */

/* ################ start ff_massfractexp ################ */
/** 
 * \defgroup ff_massfractexp MassFractExp
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of MassFractExp function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration (xi^2=2Rg^2/(D(D+1)))</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_massfractexp
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractexp(scalar q, sasfit_param * p);

/**
 * \ingroup ff_massfractexp
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractexp_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_massfractexp
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractexp_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_massfractexp ################ */

/* ################ start ff_massfractgauss ################ */
/** 
 * \defgroup ff_massfractgauss MassFractGauss
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of MassFractGauss function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration (xi^2=4Rg^2/D)</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_massfractgauss
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractgauss(scalar q, sasfit_param * p);

/**
 * \ingroup ff_massfractgauss
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractgauss_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_massfractgauss
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_massfractgauss_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_massfractgauss ################ */

/* ################ start ff_aggregate__exp__x_a__cut_off_ ################ */
/** 
 * \defgroup ff_aggregate__exp__x_a__cut_off_ Aggregate (Exp(-x^a) Cut-Off)
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of Aggregate (Exp(-x^a) Cut-Off) function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b xi</td>
 *       <td>xi: size of fractal aggregate</td>
 *       <td>(default=10)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(1;3)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>alpha: exponent in cutoff function\nalpha=1 -> MassFractExp; alpa=2 -> MassFractGauss"</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_aggregate__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__exp__x_a__cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_aggregate__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__exp__x_a__cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_aggregate__exp__x_a__cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__exp__x_a__cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_aggregate__exp__x_a__cut_off_ ################ */

/* ################ start ff_aggregate__overlapsph_cut_off_ ################ */
/** 
 * \defgroup ff_aggregate__overlapsph_cut_off_ Aggregate (OverlapSph Cut-Off)
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of Aggregate (OverlapSph Cut-Off) function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration (xi^2=Rg^2(D+2)(D+5)/(2D(D+1))</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_aggregate__overlapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__overlapsph_cut_off_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_aggregate__overlapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__overlapsph_cut_off__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_aggregate__overlapsph_cut_off_
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_aggregate__overlapsph_cut_off__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_aggregate__overlapsph_cut_off_ ################ */

/* ################ start ff_dlcaggregation ################ */
/** 
 * \defgroup ff_dlcaggregation DLCAggregation
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of DLCAggregation function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_dlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dlcaggregation(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dlcaggregation_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dlcaggregation_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_dlcaggregation ################ */

/* ################ start ff_rlcaggregation ################ */
/** 
 * \defgroup ff_rlcaggregation RLCAggregation
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of RLCAggregation function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: radius of gyration</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: fractal dimension</td>
 *       <td>(default=2)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>I0: forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_rlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_rlcaggregation(scalar q, sasfit_param * p);

/**
 * \ingroup ff_rlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_rlcaggregation_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_rlcaggregation
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_rlcaggregation_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_rlcaggregation ################ */

/* ################ start ff_stackdiscs ################ */
/** 
 * \defgroup ff_stackdiscs StackDiscs
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of StackDiscs function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>R: radius of discs</td>
 *       <td>(default=20)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b t</td>
 *       <td>t: core thickness</td>
 *       <td>(default=2)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b h</td>
 *       <td>h: layer thickness</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>n: number of stacking</td>
 *       <td>(default=5)</td>
 *       <td>[1;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_c</td>
 *       <td>eta_c: scattering contrast of core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_l</td>
 *       <td>eta_l: scattering contrast of layer</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma</td>
 *       <td>sigma: Gaussian standard deviation of stacking parameter D</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: (2h+d) next neighbour center-to-center distance</td>
 *       <td>(default=8)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_stackdiscs
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_stackdiscs(scalar q, sasfit_param * p);

/**
 * \ingroup ff_stackdiscs
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_stackdiscs_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_stackdiscs
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_stackdiscs_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_stackdiscs ################ */

/* ################ start ff_dumbbellshell ################ */
/** 
 * \defgroup ff_dumbbellshell DumbbellShell
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of DumbbellShell function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>R: core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dR</td>
 *       <td>dR: shell thickness</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: surface to surface distance\n2(R+dR)+L: center to center distance</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_c</td>
 *       <td>eta_c: scattering length density of core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_sh</td>
 *       <td>eta_sh: scattering length density of shell</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_dumbbellshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dumbbellshell(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dumbbellshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dumbbellshell_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_dumbbellshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_dumbbellshell_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_dumbbellshell ################ */

/* ################ start ff_two_attached_spheres ################ */
/** 
 * \defgroup ff_two_attached_spheres two_attached_spheres
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of two_attached_spheres function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R1</td>
 *       <td>R1: radius of first sphere</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td></td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b R2</td>
 *       <td>R2: radius of second sphere</td>
 *       <td>(default=3)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td></td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_0</td>
 *       <td>eta0: SLD of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_1</td>
 *       <td>eta1: SLD of first sphere</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_2</td>
 *       <td>eta2: SLD of second sphere</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_two_attached_spheres
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres(scalar q, sasfit_param * p);

/**
 * \ingroup ff_two_attached_spheres
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_two_attached_spheres
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_two_attached_spheres ################ */


/* ################ start ff_two_attached_spheres_w_distr ################ */
/** 
 * \defgroup ff_two_attached_spheres_w_distr two_attached_spheres(distr)
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of two_attached_spheres(distr) function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R1</td>
 *       <td>R1: radius of first sphere</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma1</td>
 *       <td>width of lognormal distribution for R1</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b R2</td>
 *       <td>R2: radius of second sphere</td>
 *       <td>(default=3)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma2</td>
 *       <td>width of lognormal distribution for R2</td>
 *       <td>(default=0.1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_0</td>
 *       <td>eta0: SLD of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_1</td>
 *       <td>eta1: SLD of first sphere</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_2</td>
 *       <td>eta2: SLD of second sphere</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_two_attached_spheres_w_distr
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres_w_distr(scalar q, sasfit_param * p);

/**
 * \ingroup ff_two_attached_spheres_w_distr
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres_w_distr_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_two_attached_spheres_w_distr
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_two_attached_spheres_w_distr_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_two_attached_spheres_w_distr ################ */


/* ################ start ff_doubleshellchain ################ */
/** 
 * \defgroup ff_doubleshellchain DoubleShellChain
 * \ingroup ff_clusters
 *
 * \brief \<some brief description of DoubleShellChain function\>
 *
 * <more detailed documentation, see 'doxygen' docs>
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_c</td>
 *       <td>R_c: core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b DR1</td>
 *       <td>DR1: thickness of inner shell</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b DR2</td>
 *       <td>DR2: thickness of outer shell</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: surface to surface distance\n2(R_c+DR1+DR2)+L: center to center distance</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_c</td>
 *       <td>eta_c: scattering length density core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_1</td>
 *       <td>eta_1: scattering length density of innet shell</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_2</td>
 *       <td>eta_2: scattering length density of outer shell</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_sol_sh2</td>
 *       <td>x_sol_sh2: amount of solvent in shell 2</td>
 *       <td>(default=0)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>n: number of double shell spheres in the chain\nn>0</td>
 *       <td>(default=3)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_doubleshellchain
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_doubleshellchain(scalar q, sasfit_param * p);

/**
 * \ingroup ff_doubleshellchain
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_doubleshellchain_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_doubleshellchain
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_doubleshellchain_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_doubleshellchain ################ */

/* ################ start ff_tetrahedrondoubleshell ################ */
/** 
 * \defgroup ff_tetrahedrondoubleshell TetrahedronDoubleShell
 * \ingroup ff_clusters
 *
 * \brief cluster of up to 5 identical double-shell spheres
 *
 * Centre distance R12 = 2(R_c+DR1+DR2)+L. Spheres 1-4 form a regular tetrahedron; sphere 5 sits on the face
 * (1,2,3) opposite to sphere 4 (two face-sharing tetrahedra), so the pair (4,5) is sqrt(8/3) R12 apart
 * (sqrt(6/3) before 2026-11-18, which is not realisable in 3D).
 * \f$I(0) = n^2 (\sum \Delta\eta_i V_i)^2\f$; non-integer n interpolates linearly between floor(n) and floor(n)+1.
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R_c</td>
 *       <td>R_c: core radius</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b DR1</td>
 *       <td>DR1: thickness of inner shell</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b DR2</td>
 *       <td>DR2: thickness of outer shell</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: surface to surface distance\n2(R_c+DR1+DR2)+L: center to center distance</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_c</td>
 *       <td>eta_c: scattering length density core</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_1</td>
 *       <td>eta_1: scattering length density of innet shell</td>
 *       <td>(default=2)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_2</td>
 *       <td>eta_2: scattering length density of outer shell</td>
 *       <td>(default=1.5)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b x_sol_sh2</td>
 *       <td>x_sol_sh2: amount of solvent in shell 2</td>
 *       <td>(default=0)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b n</td>
 *       <td>n: number of double shell spheres in the chain\n 1<=n<=5</td>
 *       <td>(default=4)</td>
 *       <td>(0;5]</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_tetrahedrondoubleshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_tetrahedrondoubleshell(scalar q, sasfit_param * p);

/**
 * \ingroup ff_tetrahedrondoubleshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_tetrahedrondoubleshell_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_tetrahedrondoubleshell
 *
 * \sa sasfit_fractal_obj.h, ff_clusters
 */
sasfit_fractal_obj_DLLEXP scalar sasfit_ff_tetrahedrondoubleshell_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_tetrahedrondoubleshell ################ */


#endif // this file


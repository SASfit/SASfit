/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_HYPERBRANCHED_POLYMER_H
#define SASFIT_PLUGIN_HYPERBRANCHED_POLYMER_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_hyperbranched_polymer.h
 * Public available functions and descriptions of the hyperbranched_polymer plugin.
 */

/**
 * \def sasfit_hyperbranched_polymer_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_hyperbranched_polymer_EXPORTS)
	#ifdef sasfit_hyperbranched_polymer_DLLEXP
	#undef sasfit_hyperbranched_polymer_DLLEXP
	#endif
	#define sasfit_hyperbranched_polymer_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_hyperbranched_polymer_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_hyperbranched_polymer_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_fract_hyperbranched_polym ################ */
/**
 * \defgroup ff_fract_hyperbranched_polym fract hyperbranched polym
 * \ingroup ff_polymer_branched
 *
 * \brief hyperbranched polymer with excluded volume (fractal approach of Burchard 2004)
 *
 * Particle scattering factor of hyperbranched (AB2-type) macromolecules generalised to a fractal
 * dimension d (Burchard 2004, Macromolecules 37, 3841, eqs. 12-13):
 * I(q) = I0 P_DB,fract(q xi_b) / P_lin,fract(q xi_l) with
 * P_lin,fract(x) = sin[(d-1) atan x] / [(d-1) x (1+x^2)^((d-1)/2)], P_DB,fract = P_lin,fract^2,
 * xi_b^2 = (C+1) Rg^2/(d(d+1)), xi_l^2 = 2C Rg^2/(d(d+1)); Rg is the radius of gyration of the molecule.
 * d = 2: unperturbed chains (I = I0 (1 + C u^2/3)/(1 + (C+1) u^2/6)^2, u = q Rg), d = 1.7: good solvent;
 * C = 1: polydisperse linear chains, C = 0: Debye-Bueche structure.
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration of the molecule</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>fractal dimension d (2: theta solvent, 1.7: good solvent)</td>
 *       <td>(default=2)</td>
 *       <td>[1;3]</td>
 *      </tr><tr>
 *       <td>\b C</td>
 *       <td>1/C is the number of branching points per molecule</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_fract_hyperbranched_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_fract_hyperbranched_polym(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fract_hyperbranched_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_fract_hyperbranched_polym_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_fract_hyperbranched_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_fract_hyperbranched_polym_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_fract_hyperbranched_polym ################ */


/* ################ start ff_f_funct_homo_polym ################ */
/**
 * \defgroup ff_f_funct_homo_polym f-funct. homopolymer
 * \ingroup ff_polymer_branched
 *
 * \brief randomly branched f-functional polycondensate (cascade theory)
 *
 * Randomly branched polycondensate of f-functional monomers below the gel point, extent of reaction
 * alpha < 1/(f-1), Gaussian links of rms length sigma (Kajiwara, Burchard & Gordon 1970;
 * Burchard 1983, Adv. Polym. Sci. 48, eqs. C.28-C.30), z-averaged over the molecular weight distribution:
 * <S^2>_z = sigma^2 f alpha / (2 (1+alpha) (1-alpha(f-1))).
 * type 0: Zimm form I = I0/(1 + q^2 <S^2>_z/3),
 * type 1: exact cascade result I = I0 (1 + alpha phi)(1 - alpha(f-1)) / ((1+alpha)(1 - alpha(f-1) phi)),
 * phi = exp(-q^2 sigma^2/6),
 * types 2 and 3: path-length integrals with excluded-volume exponents (SASfit).
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b sigma</td>
 *       <td>rms length sigma of one link (bond between two connected units)</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b f</td>
 *       <td>functionality f of the monomers</td>
 *       <td>(default=3)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b alpha</td>
 *       <td>extent of reaction alpha (fraction of reacted groups), below 1/(f-1)</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b type</td>
 *       <td>type: 0 Zimm form, 1 cascade theory (exact), 2, 3 excluded volume</td>
 *       <td>(default=1)</td>
 *       <td>[0;3]</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_f_funct_homo_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_f_funct_homo_polym(scalar q, sasfit_param * p);

/**
 * \ingroup ff_f_funct_homo_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_f_funct_homo_polym_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_f_funct_homo_polym
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_f_funct_homo_polym_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_f_funct_homo_polym ################ */


/* ################ start ff_comb_regular ################ */
/**
 * \defgroup ff_comb_regular comb (regular)
 * \ingroup ff_polymer_branched
 *
 * \brief regular comb of Gaussian chains (Casassa & Berry 1966)
 *
 * Comb of Gaussian chains (Casassa & Berry 1966, J. Polym. Sci. A-2 4, 881): a backbone carrying
 * f side chains attached at equal distances (the backbone is divided into f+1 equal sections), all side chains of equal length. lambda is the fraction of the
 * segments in the backbone. Rg (or a) is the radius of gyration of a linear chain with the same total
 * number of segments (u = q^2 Rg^2 = q^2 N b^2/6); the radius of gyration of the comb is smaller.
 * lambda = 1 gives the Debye function of the linear chain.
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration of the linear chain with the same total number of segments</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b zeta</td>
 *       <td>number f of side chains</td>
 *       <td>(default=10)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>fraction lambda of the segments in the backbone</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_comb_regular
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_regular(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_regular
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_regular_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_regular
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_regular_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_comb_regular ################ */


/* ################ start ff_comb_random ################ */
/**
 * \defgroup ff_comb_random comb (random)
 * \ingroup ff_polymer_branched
 *
 * \brief comb with randomly placed side chains of Gaussian chains (Casassa & Berry 1966)
 *
 * Comb of Gaussian chains (Casassa & Berry 1966, J. Polym. Sci. A-2 4, 881): a backbone carrying
 * f side chains attached at random points of the backbone (average over all placements), all side chains of equal length. lambda is the fraction of the
 * segments in the backbone. Rg (or a) is the radius of gyration of a linear chain with the same total
 * number of segments (u = q^2 Rg^2 = q^2 N b^2/6); the radius of gyration of the comb is smaller.
 * lambda = 1 gives the Debye function of the linear chain.
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>radius of gyration of the linear chain with the same total number of segments</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b zeta</td>
 *       <td>number f of side chains</td>
 *       <td>(default=10)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>fraction lambda of the segments in the backbone</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_comb_random
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_random(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_random
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_random_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_random
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_random_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_comb_random ################ */


/* ################ start ff_comb_hetero ################ */
/**
 * \defgroup ff_comb_hetero comb (heterogeneous)
 * \ingroup ff_polymer_branched
 *
 * \brief heterogeneous comb of Gaussian chains (Casassa & Berry 1966)
 *
 * Comb of Gaussian chains (Casassa & Berry 1966, J. Polym. Sci. A-2 4, 881): a backbone carrying
 * random placement and a binomial distribution of the number of side chains with mean f, all side chains of equal length. lambda is the fraction of the
 * segments in the backbone. Rg (or a) is the radius of gyration of a linear chain with the same total
 * number of segments (u = q^2 Rg^2 = q^2 N b^2/6); the radius of gyration of the comb is smaller.
 * lambda = 1 gives the Debye function of the linear chain.
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>radius of gyration of the linear chain with the same total number of segments</td>
 *       <td>(default=5)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b zeta</td>
 *       <td>number f of side chains</td>
 *       <td>(default=10)</td>
 *       <td>(1;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>fraction lambda of the segments in the backbone</td>
 *       <td>(default=0.5)</td>
 *       <td>[0;1]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_comb_hetero
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_hetero(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_hetero
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_hetero_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_comb_hetero
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_comb_hetero_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_comb_hetero ################ */


/* ################ start ff_ideal_dendrimer ################ */
/**
 * \defgroup ff_ideal_dendrimer ideal dendrimer
 * \ingroup ff_polymer_branched
 *
 * \brief ideal tri-functional dendrimer with g branching shells (Gaussian segments)
 *
 * Ideal dendrimer (Burchard, Kajiwara & Nerger 1982): three branches from the core, each segment ends in a
 * tri-functional branching point, g shells of branches, n = 3 (2^g - 1) Gaussian segments of equal length.
 * With v = q^2 a^2/n (a: radius of gyration of the linear chain of all n segments)
 * I = I0 [2 n g(v) + h(v)^2 sum_d N_d exp(-d v)] / n^2, g(v) = (exp(-v)-1+v)/v^2, h(v) = (1-exp(-v))/v,
 * N_d: number of ordered segment pairs with d segments between them (path counts of Jura & Bishop 2023).
 * g = 0: linear chain, 1: star of 3 arms, 2 ... 10: 9 ... 3069 segments; non-integer g interpolates linearly.
 * \note Default (Size) Distribution: \ref delta
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>radius of gyration of the linear chain with the same total number of segments</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b g</td>
 *       <td>number of branching shells g</td>
 *       <td>(default=3)</td>
 *       <td>[0;10]</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ideal_dendrimer
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_ideal_dendrimer(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ideal_dendrimer
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_ideal_dendrimer_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ideal_dendrimer
 *
 * \sa sasfit_hyperbranched_polymer.h, ff_polymer_branched
 */
sasfit_hyperbranched_polymer_DLLEXP scalar sasfit_ff_ideal_dendrimer_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ideal_dendrimer ################ */

#endif // this file


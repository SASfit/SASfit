/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_LOCAL_PLANAR_MICELLES_H
#define SASFIT_PLUGIN_LOCAL_PLANAR_MICELLES_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_local_planar_micelles.h
 * Public available functions and descriptions of the local_planar_micelles plugin.
 */

/**
 * \def sasfit_local_planar_micelles_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_local_planar_micelles_EXPORTS)
	#ifdef sasfit_local_planar_micelles_DLLEXP
	#undef sasfit_local_planar_micelles_DLLEXP
	#endif
	#define sasfit_local_planar_micelles_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_local_planar_micelles_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_local_planar_micelles_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_disc_chain_rw__nagg ################ */
/**
 * \defgroup ff_disc_chain_rw__nagg DISC+Chain(RW)_nagg
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a disc.\nThe micelle consists of block copolymers: L_core = 2 nagg V_core/(1-xsolv_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: disc diameter\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_disc_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_disc_chain_rw__nagg ################ */

/* ################ start ff_disc_chain_rw__lc ################ */
/**
 * \defgroup ff_disc_chain_rw__lc DISC+Chain(RW)_Lc
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a disc.\nThe micelle consists of block copolymers: nagg = L_core (1-xsolv_core)/(2 V_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b L_core</td>
 *       <td>L_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: disc diameter\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_disc_chain_rw__lc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__lc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw__lc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__lc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw__lc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__lc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_disc_chain_rw__lc ################ */

/* ################ start ff_disc_chain_rw_ ################ */
/**
 * \defgroup ff_disc_chain_rw_ DISC+Chain(RW)
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a disc.\nIn contrast to *_Lc/_tc and *_nagg this one does not need to consist of copolymers; V_core = L_core (1-xsolv_core)/(2 nagg).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b L_core</td>
 *       <td>L_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b D</td>
 *       <td>D: disc diameter\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_disc_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_disc_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_disc_chain_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_disc_chain_rw_ ################ */

/* ################ start ff_sphulv_chain_rw__nagg ################ */
/**
 * \defgroup ff_sphulv_chain_rw__nagg SphULV+Chain(RW)_nagg
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spherical unilamellar vesicle.\nThe micelle consists of block copolymers: L_core = 2 nagg V_core/(1-xsolv_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the spherical unilamellar vesicle (mid surface of the bilayer)\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphulv_chain_rw__nagg ################ */

/* ################ start ff_sphulv_chain_rw__tc ################ */
/**
 * \defgroup ff_sphulv_chain_rw__tc SphULV+Chain(RW)_tc
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spherical unilamellar vesicle.\nThe micelle consists of block copolymers: nagg = L_core (1-xsolv_core)/(2 V_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the spherical unilamellar vesicle (mid surface of the bilayer)\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__tc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__tc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__tc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphulv_chain_rw__tc ################ */

/* ################ start ff_sphulv_chain_rw_ ################ */
/**
 * \defgroup ff_sphulv_chain_rw_ SphULV+Chain(RW)
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spherical unilamellar vesicle.\nIn contrast to *_Lc/_tc and *_nagg this one does not need to consist of copolymers; V_core = L_core (1-xsolv_core)/(2 nagg).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the spherical unilamellar vesicle (mid surface of the bilayer)\n</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>dummy\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_sphulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_sphulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_sphulv_chain_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_sphulv_chain_rw_ ################ */

/* ################ start ff_ellulv_chain_rw__nagg ################ */
/**
 * \defgroup ff_ellulv_chain_rw__nagg EllULV+Chain(RW)_nagg
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spheroidal (ellipsoidal) unilamellar vesicle.\nThe micelle consists of block copolymers: L_core = 2 nagg V_core/(1-xsolv_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: equatorial radius of the spheroidal unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>epsilon: axis ratio, polar semi-axis = epsilon R\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ellulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ellulv_chain_rw__nagg ################ */

/* ################ start ff_ellulv_chain_rw__tc ################ */
/**
 * \defgroup ff_ellulv_chain_rw__tc EllULV+Chain(RW)_tc
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spheroidal (ellipsoidal) unilamellar vesicle.\nThe micelle consists of block copolymers: nagg = L_core (1-xsolv_core)/(2 V_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: equatorial radius of the spheroidal unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>epsilon: axis ratio, polar semi-axis = epsilon R\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ellulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__tc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__tc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__tc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ellulv_chain_rw__tc ################ */

/* ################ start ff_ellulv_chain_rw_ ################ */
/**
 * \defgroup ff_ellulv_chain_rw_ EllULV+Chain(RW)
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a spheroidal (ellipsoidal) unilamellar vesicle.\nIn contrast to *_Lc/_tc and *_nagg this one does not need to consist of copolymers; V_core = L_core (1-xsolv_core)/(2 nagg).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: equatorial radius of the spheroidal unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b epsilon</td>
 *       <td>epsilon: axis ratio, polar semi-axis = epsilon R\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_ellulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_ellulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_ellulv_chain_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_ellulv_chain_rw_ ################ */

/* ################ start ff_cylulv_chain_rw__nagg ################ */
/**
 * \defgroup ff_cylulv_chain_rw__nagg CylULV+Chain(RW)_nagg
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a closed cylindrical unilamellar vesicle.\nThe micelle consists of block copolymers: L_core = 2 nagg V_core/(1-xsolv_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the closed cylindrical unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: length of the cylindrical vesicle\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_cylulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__nagg(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__nagg_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw__nagg
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__nagg_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_cylulv_chain_rw__nagg ################ */

/* ################ start ff_cylulv_chain_rw__tc ################ */
/**
 * \defgroup ff_cylulv_chain_rw__tc CylULV+Chain(RW)_tc
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a closed cylindrical unilamellar vesicle.\nThe micelle consists of block copolymers: nagg = L_core (1-xsolv_core)/(2 V_core).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b V_core</td>
 *       <td>V_core: molecular volume of the copolymer block unit inside core\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the closed cylindrical unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: length of the cylindrical vesicle\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_cylulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__tc(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__tc_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw__tc
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__tc_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_cylulv_chain_rw__tc ################ */

/* ################ start ff_cylulv_chain_rw_ ################ */
/**
 * \defgroup ff_cylulv_chain_rw_ CylULV+Chain(RW)
 * \ingroup ff_local_planar_micelles
 *
 * \brief Local planar bilayer (core + Gaussian chains on both faces) forming a closed cylindrical unilamellar vesicle.\nIn contrast to *_Lc/_tc and *_nagg this one does not need to consist of copolymers; V_core = L_core (1-xsolv_core)/(2 nagg).
 *
 * I(q) = Ps(q) [Nagg^2 rs^2 Fs^2 + Nagg(Nagg-1) rc^2 Scc + 2 Nagg^2 rs rc Ssc] + Nagg rc^2 Fc with the
 * planar terms of DISC+Chains(RW) and the form factor Ps(q) (Ps(0)=1) of the infinitely thin mid surface,
 * Nagg = 2 S nagg, rs = V_core (eta_core-eta_sol), rc = V_brush (eta_brush-eta_sol) (2026-12-10).
 *
 * \note Default (Size) Distribution: \ref delta
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b t_core</td>
 *       <td>t_core: thickness of the core of the bilayer</td>
 *      </tr><tr>
 *       <td>\b nagg</td>
 *       <td>nagg: specific aggregation number\nnumber of chains per surface area and face (Nagg = 2 S nagg)</td>
 *      </tr><tr>
 *       <td>\b V_brush</td>
 *       <td>V_brush: molecular volume of the copolymer block unit in corona\n in \[nm^3\] for Q in nm^-1 and in \[A^3\] for Q in A^-1</td>
 *      </tr><tr>
 *       <td>\b eta_core</td>
 *       <td>eta_core: scattering length density of the core block\n</td>
 *      </tr><tr>
 *       <td>\b eta_brush</td>
 *       <td>eta_brush: scattering length density of a Gaussian chain in corona\n</td>
 *      </tr><tr>
 *       <td>\b eta_sol</td>
 *       <td>eta_sol: scattering length density of solvent\n</td>
 *      </tr><tr>
 *       <td>\b xsolv_core</td>
 *       <td>xsolv_core: amount of solvent in core\n</td>
 *      </tr><tr>
 *       <td>\b Rg</td>
 *       <td>Rg: gyration radius of polymer chains in the corona\n</td>
 *      </tr><tr>
 *       <td>\b d</td>
 *       <td>d: value should be around 1\nnon-penetration of the chains into the core is mimicked by d~1 for L_core>>Rg</td>
 *      </tr><tr>
 *       <td>\b R</td>
 *       <td>R: radius of the closed cylindrical unilamellar vesicle (mid surface)\n</td>
 *      </tr><tr>
 *       <td>\b L</td>
 *       <td>L: length of the cylindrical vesicle\n</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_cylulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw_(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_cylulv_chain_rw_
 *
 * \sa sasfit_local_planar_micelles.h, ff_local_planar_micelles
 */
sasfit_local_planar_micelles_DLLEXP scalar sasfit_ff_cylulv_chain_rw__v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_cylulv_chain_rw_ ################ */


#endif // this file


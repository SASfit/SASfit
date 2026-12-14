/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_POLYMER_CHAINS_H
#define SASFIT_PLUGIN_POLYMER_CHAINS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_polymer_chains.h
 * Public available functions and descriptions of the polymer_chains plugin.
 */

/**
 * \def sasfit_polymer_chains_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_polymer_chains_EXPORTS)
	#ifdef sasfit_polymer_chains_DLLEXP
	#undef sasfit_polymer_chains_DLLEXP
	#endif
	#define sasfit_polymer_chains_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_polymer_chains_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_polymer_chains_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start ff_gauss ################ */
/** 
 * \defgroup ff_gauss Gauss
 * \ingroup ff_polymer_chains
 *
 * \brief Gaussian coil (Debye function), I(q) = I0 2(exp(-u)+u-1)/u^2, u = (q Rg)^2
 *
 * Gaussian (ideal, theta-solvent) polymer chain, Debye function:
 * I(q) = I0 P(u),  P(u) = 2 (exp(-u) + u - 1)/u^2,  u = q^2 Rg^2.
 * P(0) = 1, Guinier I0 (1 - q^2 Rg^2/3) at small q, I0 2/(q Rg)^2 at large q (Gaussian statistics on all scales).
 * _f returns the amplitude relative to one chain end, sqrt(I0) (1 - exp(-u))/u (used for chains grafted to a
 * surface, e.g. the corona of block copolymer micelles); _v returns the volume 4/3 pi R_h^3 of the equivalent
 * hydrodynamic sphere, R_h = (3 sqrt(pi)/8) Rg (Kirkwood, non-draining Gaussian coil).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_gauss
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_gauss ################ */

/* ################ start ff_gauss2 ################ */
/** 
 * \defgroup ff_gauss2 Gauss2
 * \ingroup ff_polymer_chains
 *
 * \brief Gaussian coil (Debye function) with I(0) = (b_p - V eta_s)^2 from the scattering length and volume of the chain
 *
 * Gaussian (ideal, theta-solvent) polymer chain, Debye function:
 * I(q) = (b_p - V eta_s)^2 P(u),  P(u) = 2 (exp(-u) + u - 1)/u^2,  u = q^2 Rg^2,
 * with the excess scattering length b_p - V eta_s of one chain (b_p: total scattering length of the chain, V: its
 * dry volume Mw/(N_A rho_p), eta_s: scattering length density of the solvent). Multiply by the number density of
 * chains (size distribution) for absolute units.
 * _f returns the amplitude relative to one chain end, sqrt(I0) (1 - exp(-u))/u (used for chains grafted to a
 * surface, e.g. the corona of block copolymer micelles); _v returns the volume 4/3 pi R_h^3 of the equivalent
 * hydrodynamic sphere, R_h = (3 sqrt(pi)/8) Rg (Kirkwood, non-draining Gaussian coil).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b b_p</td>
 *       <td>scattering length b_p of one chain in [cm]</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b V</td>
 *       <td>volume V = Mw/(N_A rho_p) of one chain in [cm^3]</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_s</td>
 *       <td>scattering length density eta_s of the solvent in [cm^-2]</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_gauss2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_gauss2 ################ */

/* ################ start ff_gauss3 ################ */
/** 
 * \defgroup ff_gauss3 Gauss3
 * \ingroup ff_polymer_chains
 *
 * \brief Gaussian coil (Debye function) with I(0) = (b_p - Mw/(N_A rho_p) eta_s)^2 from molecular weight and mass density
 *
 * Gaussian (ideal, theta-solvent) polymer chain, Debye function:
 * I(q) = (b_p - V eta_s)^2 P(u),  P(u) = 2 (exp(-u) + u - 1)/u^2,  u = q^2 Rg^2,  V = Mw/(N_A rho_p),
 * with the excess scattering length b_p - V eta_s of one chain (b_p: total scattering length of the chain, Mw: molar
 * mass, rho_p: mass density of the polymer, eta_s: scattering length density of the solvent).
 * _f returns the amplitude relative to one chain end, sqrt(I0) (1 - exp(-u))/u (used for chains grafted to a
 * surface, e.g. the corona of block copolymer micelles); _v returns the volume 4/3 pi R_h^3 of the equivalent
 * hydrodynamic sphere, R_h = (3 sqrt(pi)/8) Rg (Kirkwood, non-draining Gaussian coil).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b_p</td>
 *       <td>scattering length b_p of one chain in [cm]</td>
 *       <td>(default=1e-10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Mw</td>
 *       <td>molar mass Mw of the chain in [g/mol]</td>
 *       <td>(default=100000)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b rho_p</td>
 *       <td>mass density rho_p of the polymer in [g/cm^3]</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_s</td>
 *       <td>scattering length density eta_s of the solvent in [cm^-2]</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_gauss3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss3(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss3_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauss3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauss3_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_gauss3 ################ */

/* ################ start ff_gauspoly ################ */
/** 
 * \defgroup ff_gauspoly GausPoly
 * \ingroup ff_polymer_chains
 *
 * \brief Polydisperse Gaussian coils (Schulz-Zimm distribution of the molar mass, Zimm 1948)
 *
 * Debye function averaged over a Schulz-Zimm distribution of the chain length with polydispersity Mw/Mn:
 * I(q) = I0 2 [(1 + U x)^(-1/U) + x - 1] / ((1 + U) x^2),  U = Mw/Mn - 1,  x = q^2 Rg^2/(1 + 2U).
 * Rg is the z-average radius of gyration (I = I0 (1 - q^2 Rg^2/3) at small q); U = 0 gives the Debye function.
 * At large q, I -> I0 2 (1 + 2U)/((1 + U) q^2 Rg^2). Mw and Mn enter only as their ratio (Mw >= Mn).
 * A Taylor series is used for small x. No amplitude (_f) or volume (_v) function (both return 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>z-average radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Mw</td>
 *       <td>weight-average molar mass Mw (only Mw/Mn is used)</td>
 *       <td>(default=20000)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b Mn</td>
 *       <td>number-average molar mass Mn</td>
 *       <td>(default=10000)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0)</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_gauspoly
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauspoly(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauspoly
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauspoly_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_gauspoly
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_gauspoly_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_gauspoly ################ */

/* ################ start ff_generalized_gaussian_coil ################ */
/** 
 * \defgroup ff_generalized_gaussian_coil generalized Gaussian coil
 * \ingroup ff_polymer_chains
 *
 * \brief Generalized Gaussian coil (excluded volume, Flory exponent nu): I(q) = I0 P(q), P(q) ~ q^(-1/nu)
 *
 * Polymer chain with excluded volume: generalized Gaussian coil with Flory exponent nu (R ~ N^nu),
 * I(q) = |I0| P(u),
 * Hammouda (1993): mean square distance of two segments |i-j|^(2 nu) b^2. With a = 1/(2 nu) and
 * u = (2nu+1)(2nu+2) q^2 Rg^2/6,  P(u) = (1/nu) [u^-a gamma(a,u) - u^-2a gamma(2a,u)]  (gamma: lower
 * incomplete gamma function), P(0) = 1, Guinier 1 - q^2 Rg^2/3, P ~ Gamma(a)/(nu u^a) ~ q^(-1/nu) at large q.
 * nu = 1/2 is the Debye function; nu = 3/5 (0.588) a swollen coil in a good solvent, nu = 1/3 a collapsed coil.
 * Evaluated without approximation for all q (series for small u).
 * _f returns the amplitude relative to one chain end, u^-a gamma(a,u)/(2 nu), times sqrt(I0) resp. |b_p - V eta_s|.
 * _v returns the cube of the distributed parameter.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (1/3 collapsed, 1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b I0</td>
 *       <td>forward scattering I(q=0), |I0| is used</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_gaussian_coil
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_gaussian_coil ################ */

/* ################ start ff_generalized_gaussian_coil_2 ################ */
/** 
 * \defgroup ff_generalized_gaussian_coil_2 generalized Gaussian coil 2
 * \ingroup ff_polymer_chains
 *
 * \brief Generalized Gaussian coil (Flory exponent nu) with I(0) = (b_p - V eta_s)^2
 *
 * Polymer chain with excluded volume: generalized Gaussian coil with Flory exponent nu (R ~ N^nu),
 * I(q) = (b_p - V eta_s)^2 P(u), b_p: scattering length of one chain, V its dry volume, eta_s: solvent SLD,
 * Hammouda (1993): mean square distance of two segments |i-j|^(2 nu) b^2. With a = 1/(2 nu) and
 * u = (2nu+1)(2nu+2) q^2 Rg^2/6,  P(u) = (1/nu) [u^-a gamma(a,u) - u^-2a gamma(2a,u)]  (gamma: lower
 * incomplete gamma function), P(0) = 1, Guinier 1 - q^2 Rg^2/3, P ~ Gamma(a)/(nu u^a) ~ q^(-1/nu) at large q.
 * nu = 1/2 is the Debye function; nu = 3/5 (0.588) a swollen coil in a good solvent, nu = 1/3 a collapsed coil.
 * Evaluated without approximation for all q (series for small u).
 * _f returns the amplitude relative to one chain end, u^-a gamma(a,u)/(2 nu), times sqrt(I0) resp. |b_p - V eta_s|.
 * _v returns the cube of the distributed parameter.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (1/3 collapsed, 1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b_p</td>
 *       <td>scattering length b_p of one chain in [cm]</td>
 *       <td>(default=1)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b V</td>
 *       <td>volume V = Mw/(N_A rho_p) of one chain in [cm^3]</td>
 *       <td>(default=0)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_s</td>
 *       <td>scattering length density eta_s of the solvent in [cm^-2]</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_gaussian_coil_2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_2(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil_2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_2_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil_2
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_2_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_gaussian_coil_2 ################ */

/* ################ start ff_generalized_gaussian_coil_3 ################ */
/** 
 * \defgroup ff_generalized_gaussian_coil_3 generalized Gaussian coil 3
 * \ingroup ff_polymer_chains
 *
 * \brief Generalized Gaussian coil (Flory exponent nu) with I(0) = (b_p - Mw/(N_A rho_p) eta_s)^2
 *
 * Polymer chain with excluded volume: generalized Gaussian coil with Flory exponent nu (R ~ N^nu),
 * I(q) = (b_p - V eta_s)^2 P(u),  V = Mw/(N_A rho_p): dry volume of one chain from molar mass and density,
 * Hammouda (1993): mean square distance of two segments |i-j|^(2 nu) b^2. With a = 1/(2 nu) and
 * u = (2nu+1)(2nu+2) q^2 Rg^2/6,  P(u) = (1/nu) [u^-a gamma(a,u) - u^-2a gamma(2a,u)]  (gamma: lower
 * incomplete gamma function), P(0) = 1, Guinier 1 - q^2 Rg^2/3, P ~ Gamma(a)/(nu u^a) ~ q^(-1/nu) at large q.
 * nu = 1/2 is the Debye function; nu = 3/5 (0.588) a swollen coil in a good solvent, nu = 1/3 a collapsed coil.
 * Evaluated without approximation for all q (series for small u).
 * _f returns the amplitude relative to one chain end, u^-a gamma(a,u)/(2 nu), times sqrt(I0) resp. |b_p - V eta_s|.
 * No volume function (_v returns 0).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b Rg</td>
 *       <td>radius of gyration Rg</td>
 *       <td>(default=10)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Flory exponent nu (1/3 collapsed, 1/2 theta solvent, 0.588 good solvent)</td>
 *       <td>(default=0.588)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b_p</td>
 *       <td>scattering length b_p of one chain in [cm]</td>
 *       <td>(default=1e-10)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Mw</td>
 *       <td>molar mass Mw of the chain in [g/mol]</td>
 *       <td>(default=100000)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b rho_p</td>
 *       <td>mass density rho_p of the polymer in [g/cm^3]</td>
 *       <td>(default=1)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta_s</td>
 *       <td>scattering length density eta_s of the solvent in [cm^-2]</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup ff_generalized_gaussian_coil_3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_3(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil_3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_3_f(scalar q, sasfit_param * p);

/**
 * \ingroup ff_generalized_gaussian_coil_3
 *
 * \sa sasfit_polymer_chains.h, ff_polymer_chains
 */
sasfit_polymer_chains_DLLEXP scalar sasfit_ff_generalized_gaussian_coil_3_v(scalar q, sasfit_param * p, int dist);
/* ################ stop ff_generalized_gaussian_coil_3 ################ */


#endif // this file


/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifndef SASFIT_PLUGIN_ORDERED_PARTICLE_SYSTEMS_H
#define SASFIT_PLUGIN_ORDERED_PARTICLE_SYSTEMS_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_ordered_particle_systems.h
 * Public available functions and descriptions of the ordered_particle_systems plugin.
 */

/**
 * \def sasfit_ordered_particle_systems_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_ordered_particle_systems_EXPORTS)
	#ifdef sasfit_ordered_particle_systems_DLLEXP
	#undef sasfit_ordered_particle_systems_DLLEXP
	#endif
	#define sasfit_ordered_particle_systems_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_ordered_particle_systems_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_ordered_particle_systems_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style



/* ################ start sq_fcc_iso_lorentzian ################ */
/**
 * \defgroup sq_fcc_iso_lorentzian FCC-iso-Lorentzian
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_iso_lorentzian ################ */


/* ################ start sq_fcc_iso_gaussian ################ */
/**
 * \defgroup sq_fcc_iso_gaussian FCC-iso-Gaussian
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_iso_gaussian ################ */

/* ################ start sq_fcc_iso_pearson ################ */
/**
 * \defgroup sq_fcc_iso_pearson FCC-iso-Pearson
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_iso_pearson ################ */

/* ################ start sq_hcp_iso_lorentzian ################ */
/**
 * \defgroup sq_hcp_iso_lorentzian HCP-iso-Lorentzian
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_iso_lorentzian ################ */

/* ################ start sq_hcp_iso_gaussian ################ */
/**
 * \defgroup sq_hcp_iso_gaussian HCP-iso-Gaussian
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_iso_gaussian ################ */

/* ################ start sq_hcp_iso_pearson ################ */
/**
 * \defgroup sq_hcp_iso_pearson HCP-iso-Pearson
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_iso_pearson ################ */


/* ################ start sq_bcc_iso_lorentzian ################ */
/**
 * \defgroup sq_bcc_iso_lorentzian BCC-iso-Lorentzian
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_iso_lorentzian ################ */

/* ################ start sq_bcc_iso_gaussian ################ */
/**
 * \defgroup sq_bcc_iso_gaussian BCC-iso-Gaussian
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_iso_gaussian ################ */

/* ################ start sq_bcc_iso_pearson ################ */
/**
 * \defgroup sq_bcc_iso_pearson BCC-iso-Pearson
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_iso_pearson ################ */

/* ################ start sq_hex_iso_lorentzian ################ */
/**
 * \defgroup sq_hex_iso_lorentzian HEX-iso-Lorentzian
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_iso_lorentzian ################ */

/* ################ start sq_hex_iso_gaussian ################ */
/**
 * \defgroup sq_hex_iso_gaussian HEX-iso-Gaussian
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_iso_gaussian ################ */

/* ################ start sq_hex_iso_pearson ################ */
/**
 * \defgroup sq_hex_iso_pearson HEX-iso-Pearson
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_iso_peearson ################ */

/* ################ start sq_sc_iso_lorentzian ################ */
/**
 * \defgroup sq_sc_iso_lorentzian SC-iso-Lorentzian
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_iso_lorentzian ################ */

/* ################ start sq_sc_iso_gaussian ################ */
/**
 * \defgroup sq_sc_iso_gaussian SC-iso-Gaussian
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_iso_gaussian ################ */

/* ################ start sq_sc_iso_pearson ################ */
/**
 * \defgroup sq_sc_iso_pearson SC-iso-Pearson
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_iso_pearson ################ */


/* ################ start sq_lam_iso_lorentzian ################ */
/**
 * \defgroup sq_lam_iso_lorentzian LAM-iso-Lorentzian
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 1, Omega_d = 1 (h > 0),
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_iso_lorentzian ################ */

/* ################ start sq_lam_iso_gaussian ################ */
/**
 * \defgroup sq_lam_iso_gaussian LAM-iso-Gaussian
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 1, Omega_d = 1 (h > 0),
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_iso_gaussian ################ */

/* ################ start sq_lam_iso_pearson ################ */
/**
 * \defgroup sq_lam_iso_pearson LAM-iso-Pearson
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 1, Omega_d = 1 (h > 0),
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_iso_pearson ################ */


/* ################ start sq_crec_iso_lorentzian ################ */
/**
 * \defgroup sq_crec_iso_lorentzian CREC-iso-Lorentzian
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_iso_lorentzian ################ */

/* ################ start sq_crec_iso_gaussian ################ */
/**
 * \defgroup sq_crec_iso_gaussian CREC-iso-Gaussian
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_crec_iso_gaussian ################ */

/* ################ start sq_crec_iso_pearson ################ */
/**
 * \defgroup sq_crec_iso_pearson CREC-iso-Pearson
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b).
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_crec_iso_pearson ################ */

/* ################ start sq_sq_iso_lorentzian ################ */
/**
 * \defgroup sq_sq_iso_lorentzian SQ-iso-Lorentzian
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_iso_lorentzian ################ */


/* ################ start sq_sq_iso_gaussian ################ */
/**
 * \defgroup sq_sq_iso_gaussian SQ-iso-Gaussian
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sq_iso_gaussian ################ */

/* ################ start sq_sq_iso_pearson ################ */
/**
 * \defgroup sq_sq_iso_pearson SQ-iso-Pearson
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 2, Omega_d = 2 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sq_iso_pearson ################ */






/* ################ start sq_sc_aniso_lorentzian ################ */
/**
 * \defgroup sq_sc_aniso_lorentzian SC-aniso-Lorentzian
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_aniso_lorentzian ################ */

/* ################ start sq_sc_aniso_gaussian ################ */
/**
 * \defgroup sq_sc_aniso_gaussian SC-aniso-Gaussian
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_aniso_gaussian ################ */

/* ################ start sq_sc_aniso_pearson ################ */
/**
 * \defgroup sq_sc_aniso_pearson SC-aniso-Pearson
 * \ingroup sq_plugins_SC
 *
 * \brief SC lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: simple cubic (Pm3m): n = 1 particle per cubic cell, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sc_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sc_aniso_pearson ################ */


/* ################ start sq_sq_aniso_lorentzian ################ */
/**
 * \defgroup sq_sq_aniso_lorentzian SQ-aniso-Lorentzian
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sq_aniso_lorentzian ################ */

/* ################ start sq_sq_aniso_gaussian ################ */
/**
 * \defgroup sq_sq_aniso_gaussian SQ-aniso-Gaussian
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sq_aniso_gaussian ################ */

/* ################ start sq_sq_aniso_pearson ################ */
/**
 * \defgroup sq_sq_aniso_pearson SQ-aniso-Pearson
 * \ingroup sq_plugins_SQ
 *
 * \brief SQ lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D square lattice of rods (p4mm): a = b, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_sq_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_sq_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_SQ
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_sq_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_sq_aniso_pearson ################ */

/* ################ start sq_crec_aniso_lorentzian ################ */
/**
 * \defgroup sq_crec_aniso_lorentzian CREC-aniso-Lorentzian
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_crec_aniso_gaussian ################ */

/* ################ start sq_crec_aniso_gaussian ################ */
/**
 * \defgroup sq_crec_aniso_gaussian CREC-aniso-Gaussian
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_crec_aniso_gaussian ################ */

/* ################ start sq_crec_aniso_pearson ################ */
/**
 * \defgroup sq_crec_aniso_pearson CREC-aniso-Pearson
 * \ingroup sq_plugins_CREC
 *
 * \brief CREC lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D centred rectangular lattice of rods (cmm): a, b, n = 2 at (0,0), (1/2,1/2), abar = min(a, b); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b b</td>
 *       <td>lattice constant b</td>
 *       <td>(default=30)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_crec_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_crec_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_CREC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_crec_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_crec_aniso_pearson ################ */

/* ################ start sq_lam_aniso_lorentzian ################ */
/**
 * \defgroup sq_lam_aniso_lorentzian LAM-aniso-Lorentzian
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_aniso_lorentzian ################ */

/* ################ start sq_lam_aniso_gaussian ################ */
/**
 * \defgroup sq_lam_aniso_gaussian LAM-aniso-Gaussian
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_aniso_gaussian ################ */

/* ################ start sq_lam_aniso_pearson ################ */
/**
 * \defgroup sq_lam_aniso_pearson LAM-aniso-Pearson
 * \ingroup sq_plugins_LAM
 *
 * \brief LAM lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 1D lamellar stack: period a, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_lam_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_lam_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_LAM
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_lam_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_lam_aniso_pearson ################ */

/* ################ start sq_hex_aniso_lorentzian ################ */
/**
 * \defgroup sq_hex_aniso_lorentzian HEX-aniso-Lorentzian
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_aniso_lorentzian ################ */

/* ################ start sq_hex_aniso_gaussian ################ */
/**
 * \defgroup sq_hex_aniso_gaussian HEX-aniso-Gaussian
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_aniso_gaussian ################ */

/* ################ start sq_hex_aniso_pearson ################ */
/**
 * \defgroup sq_hex_aniso_pearson HEX-aniso-Pearson
 * \ingroup sq_plugins_HEX
 *
 * \brief HEX lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: 2D hexagonal lattice of rods (p6mm): a = b, gamma = 120 deg, n = 1, abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hex_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hex_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HEX
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hex_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hex_aniso_pearson ################ */

/* ################ start sq_hcp_aniso_lorentzian ################ */
/**
 * \defgroup sq_hcp_aniso_lorentzian HCP-aniso-Lorentzian
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_aniso_lorentzian ################ */

/* ################ start sq_hcp_aniso_gaussian ################ */
/**
 * \defgroup sq_hcp_aniso_gaussian HCP-aniso-Gaussian
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_aniso_gaussian ################ */

/* ################ start sq_hcp_aniso_pearson ################ */
/**
 * \defgroup sq_hcp_aniso_pearson HCP-aniso-Pearson
 * \ingroup sq_plugins_HCP
 *
 * \brief HCP lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: hexagonal close packed (P6_3/mmc): a = b, c = sqrt(8/3) a, gamma = 120 deg, n = 2 at (0,0,0), (2/3,1/3,1/2), abar = a; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hcp_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hcp_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_HCP
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_hcp_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hcp_aniso_pearson ################ */

/* ################ start sq_fcc_aniso_lorentzian ################ */
/**
 * \defgroup sq_fcc_aniso_lorentzian FCC-aniso-Lorentzian
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_aniso_lorentzian ################ */

/* ################ start sq_fcc_aniso_gaussian ################ */
/**
 * \defgroup sq_fcc_aniso_gaussian FCC-aniso-Gaussian
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_aniso_gaussian ################ */

/* ################ start sq_fcc_aniso_pearson ################ */
/**
 * \defgroup sq_fcc_aniso_pearson FCC-aniso-Pearson
 * \ingroup sq_plugins_FCC
 *
 * \brief FCC lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: face-centred cubic (Fm3m): n = 4 per cubic cell at (0,0,0), (0,1/2,1/2), (1/2,0,1/2), (1/2,1/2,0), abar = a/sqrt(2); rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_fcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_fcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_FCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_fcc_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_fcc_aniso_pearson ################ */


/* ################ start sq_bcc_aniso_lorentzian ################ */
/**
 * \defgroup sq_bcc_aniso_lorentzian BCC-aniso-Lorentzian
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_aniso_lorentzian ################ */

/* ################ start sq_bcc_aniso_gaussian ################ */
/**
 * \defgroup sq_bcc_aniso_gaussian BCC-aniso-Gaussian
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_aniso_gaussian ################ */

/* ################ start sq_bcc_aniso_pearson ################ */
/**
 * \defgroup sq_bcc_aniso_pearson BCC-aniso-Pearson
 * \ingroup sq_plugins_BCC
 *
 * \brief BCC lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred cubic (Im3m): n = 2 per cubic cell at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCC
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bcc_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bcc_aniso_pearson ################ */


/* ################ start sq_bct_iso_lorentzian ################ */
/**
 * \defgroup sq_bct_iso_lorentzian BCT-iso-Lorentzian
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of randomly oriented crystallites (powder), Lorentzian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) / (1 + 4 x^2/delta^2) (delta = FWHM),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bct_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_iso_lorentzian ################ */

/* ################ start sq_bct_iso_gaussian ################ */
/**
 * \defgroup sq_bct_iso_gaussian BCT-iso-Gaussian
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of randomly oriented crystallites (powder), Gaussian peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = 2/(pi delta) exp(-4 x^2/(pi delta^2)) (sigma = sqrt(pi/8) delta),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bct_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_iso_gaussian ################ */

/* ################ start sq_bct_iso_pearson ################ */
/**
 * \defgroup sq_bct_iso_pearson BCT-iso-Pearson
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of randomly oriented crystallites (powder), Pearson VII peaks: S(q) = 1 + [Z0(q) - 1] G(q)
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2.
 * Z0(q) = (2 pi/q)^(d-1) c_L/(n V_d Omega_d) sum_hkl |F_hkl|^2 L(q - g_hkl), d = 3, Omega_d = 4 pi,
 * L(x) = (1 + (B x/delta)^2)^(-nu) / delta, B = B(nu - 1/2, 1/2) (delta = integral breadth),
 * G(q) = exp(-(sigma_a abar q)^2) (Debye-Waller factor, disorder of the first kind).
 * Foerster et al., J. Phys. Chem. B 109, 1347 (2005), eqs. 23-28. c_L = 2 pi normalises the mean of Z0 to 1.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta</td>
 *       <td>peak width delta (Gaussian: FWHM/sqrt(pi ln 2), Lorentzian: FWHM, Pearson VII: integral breadth; delta = 4/D for a domain size D)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b cL</td>
 *       <td>normalisation c_L of Z0 (2 pi: mean of Z0 = 1)</td>
 *       <td>(default=1)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bct_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_iso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_iso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_iso_pearson ################ */

/* ################ start sq_bct_aniso_lorentzian ################ */
/**
 * \defgroup sq_bct_aniso_lorentzian BCT-aniso-Lorentzian
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of an oriented single crystal, Lorentzian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) / (1 + 4 x^2/delta_q^2) (delta_q = FWHM),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = 1/(1 + 4 x^2/delta_psi^2), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bct_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_lorentzian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_lorentzian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_lorentzian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_lorentzian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_aniso_lorentzian ################ */

/* ################ start sq_bct_aniso_gaussian ################ */
/**
 * \defgroup sq_bct_aniso_gaussian BCT-aniso-Gaussian
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of an oriented single crystal, Gaussian radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = 2/(pi delta_q) exp(-4 x^2/(pi delta_q^2)) (sigma = sqrt(pi/8) delta_q),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = exp(-4 x^2/(pi delta_psi^2)), K = int_0^pi f(g psi) sin(psi) dpsi (closed form with the complex error function),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bct_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_gaussian(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_gaussian_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_gaussian
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_gaussian_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_aniso_gaussian ################ */

/* ################ start sq_bct_aniso_pearson ################ */
/**
 * \defgroup sq_bct_aniso_pearson BCT-aniso-Pearson
 * \ingroup sq_plugins_BCT
 *
 * \brief BCT lattice factor of an oriented single crystal, Pearson VII radial and azimuthal peaks: S(q, Psi) = Z0 G + 1 - G
 *
 * Lattice: body-centred tetragonal (I4/mmm): cell a = b, c, n = 2 at (0,0,0), (1/2,1/2,1/2), abar = a sqrt(3)/2; rotated by Rz(yaw) Ry(pitch) Rx(roll).
 * Z0(q) = (2 pi)^3/(n V_d) sum_hkl |F_hkl|^2 L_q(|q| - g_hkl) L_psi(|q| psi_hkl), psi_hkl = angle between q and g_hkl,
 * radial peak L(x) = (1 + (B x/delta_q)^2)^(-nu) / delta_q, B = B(nu - 1/2, 1/2) (delta_q = integral breadth),
 * azimuthal peak L_psi = f/(2 pi g^2 K), f(x) = (1 + (B x/delta_psi)^2)^(-nu), K = int_0^pi f(g psi) sin(psi) dpsi (closed form (series)),
 * q = k (cos Psi sin(theta), sin Psi sin(theta), 1 - cos(theta)), k = 2 pi/lambda, theta = 2 asin(q lambda/(4 pi)) (Ewald sphere);
 * G(q) = exp(-(sigma_a abar q)^2). Foerster et al., J. Phys. Chem. B 109, 1347 (2005); Adv. Colloid Interface Sci. 163, 53 (2011).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b a</td>
 *       <td>lattice constant a</td>
 *       <td>(default=20)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b c</td>
 *       <td>lattice constant c</td>
 *       <td>(default=25)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b sigma_a</td>
 *       <td>relative rms displacement sigma_a of the particles from their lattice points (in units of abar)</td>
 *       <td>(default=0.05)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_q</td>
 *       <td>radial peak width delta_q (as delta of the powder functions)</td>
 *       <td>(default=0.01)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b delta_psi</td>
 *       <td>azimuthal peak width delta_psi (arc length on the sphere |q| = g)</td>
 *       <td>(default=0.02)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b dummy</td>
 *       <td>not used</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b yaw</td>
 *       <td>yaw angle (deg): rotation of the lattice about z</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b pitch</td>
 *       <td>pitch angle (deg): rotation about the new y axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b roll</td>
 *       <td>roll angle (deg): rotation about the new x axis</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b Psi (deg)</td>
 *       <td>detector angle Psi of q in deg (0: horizontal); Psi < 0: |q| = -Psi is fixed and the argument is Psi in deg</td>
 *       <td>(default=0)</td>
 *       <td>(-inf;+inf)</td>
 *      </tr><tr>
 *       <td>\b lambda</td>
 *       <td>wavelength lambda (reciprocal unit of q)</td>
 *       <td>(default=0.6)</td>
 *       <td>(0;+inf)</td>
 *      </tr><tr>
 *       <td>\b max(hkl)</td>
 *       <td>largest |h|, |k|, |l| of the reflections (truncated to an integer)</td>
 *       <td>(default=4)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b nu</td>
 *       <td>Pearson VII exponent nu (1: Lorentzian of FWHM 2 delta/pi, -> inf: Gaussian of integral breadth delta)</td>
 *       <td>(default=2)</td>
 *       <td>[1;100]</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_bcc_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_pearson(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_pearson_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_bct_aniso_pearson
 *
 * \sa sasfit_ordered_particle_systems.h, sq_plugins_BCT
 */
sasfit_ordered_particle_systems_DLLEXP scalar sasfit_sq_bct_aniso_pearson_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_bct_aniso_pearson ################ */



#endif // this file


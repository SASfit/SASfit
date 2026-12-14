/*
 * Author(s) of this file:
 *   <your name> (<email address>)
 */

#ifndef SASFIT_PLUGIN_HARD_SPHERES_H
#define SASFIT_PLUGIN_HARD_SPHERES_H

#include <sasfit_common_shared_exports.h>

/**
 * \file sasfit_hard_spheres.h
 * Public available functions and descriptions of the hard_spheres plugin.
 */

/**
 * \def sasfit_hard_spheres_DLLEXP
 * \copydoc sasfit_common_DLLEXP
 */

// adjust the project name below
// *_EXPORTS is set by cmake if build as shared library
#if defined(sasfit_hard_spheres_EXPORTS)
	#ifdef sasfit_hard_spheres_DLLEXP
	#undef sasfit_hard_spheres_DLLEXP
	#endif
	#define sasfit_hard_spheres_DLLEXP SASFIT_LIB_EXPORT
#elif !defined(sasfit_hard_spheres_DLLEXP)
	// is set somewhere else for export as non-plugin
	#define sasfit_hard_spheres_DLLEXP SASFIT_LIB_IMPORT
#endif

// general information about the form factor here
// & info used in the GUI:
// - group definition & uplevel group this one is in
// - brief description
// - description of parameters in HTML table-style

/* ################ start sq_hard_sphere__lhr_ ################ */
/**
 * \defgroup sq_hard_sphere__lhr_ 3D Hard Sphere (LHR)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, RFA with the Lopez de Haro-Robles equation of state
 *
 * S(q) in the rational-function approximation (RFA) of Yuste & Santos [Phys. Rev. A 43, 5418 (1991);
 * Phys. Rev. E 53, 4820 (1996)], thermodynamically consistent with the equation of state Z(eta):
 * Z_LHR of Robles & Lopez de Haro [Europhys. Lett. 62, 56 (2003)], pole at random close packing;
 * physical solution up to eta = 0.5684.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__lhr_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__lhr_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__lhr_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__lhr__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__lhr_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__lhr__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__lhr_ ################ */

/* ################ start sq_hard_sphere__mv_ ################ */
/**
 * \defgroup sq_hard_sphere__mv_ 3D Hard Sphere (MV)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, RFA with the Malijevsky-Veverka equation of state
 *
 * S(q) in the rational-function approximation (RFA) of Yuste & Santos [Phys. Rev. A 43, 5418 (1991);
 * Phys. Rev. E 53, 4820 (1996)], thermodynamically consistent with the equation of state Z(eta):
 * Z_MV of Malijevsky & Veverka [Phys. Chem. Chem. Phys. 1, 4267 (1999)].
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__mv_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__mv_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__mv_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__mv__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__mv_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__mv__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__mv_ ################ */

/* ################ start sq_hard_sphere__4_3_ ################ */
/**
 * \defgroup sq_hard_sphere__4_3_ 3D Hard Sphere (4,3)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, RFA with the Pade (4,3) equation of state
 *
 * S(q) in the rational-function approximation (RFA) of Yuste & Santos [Phys. Rev. A 43, 5418 (1991);
 * Phys. Rev. E 53, 4820 (1996)], thermodynamically consistent with the equation of state Z(eta):
 * Pade (4,3) approximant of the virial series [Sanchez, J. Chem. Phys. 101, 7003 (1994)];
 * physical solution up to eta = 0.5604.
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__4_3_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__4_3_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__4_3_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__4_3__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__4_3_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__4_3__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__4_3_ ################ */

/* ################ start sq_hard_sphere__cs_ ################ */
/**
 * \defgroup sq_hard_sphere__cs_ 3D Hard Sphere (CS)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, RFA with the Carnahan-Starling equation of state
 *
 * S(q) in the rational-function approximation (RFA) of Yuste & Santos [Phys. Rev. A 43, 5418 (1991);
 * Phys. Rev. E 53, 4820 (1996)], thermodynamically consistent with the equation of state Z(eta):
 * Z_CS of Carnahan & Starling [J. Chem. Phys. 51, 635 (1969)].
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__cs_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__cs_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__cs_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__cs__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__cs_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__cs__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__cs_ ################ */

/* ################ start sq_hard_sphere__gh_ ################ */
/**
 * \defgroup sq_hard_sphere__gh_ 3D Hard Sphere (GH)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, Verlet-Weis g(r) with the Henderson-Grundke structure factor
 *
 * Percus-Yevick at eta0 = eta(1-eta/16), sigma0 = sigma(1-eta/16)^(1/3), plus a damped oscillating tail;
 * contact value and S(0) are those of Carnahan-Starling [Verlet & Weis, Phys. Rev. A 5, 939 (1972);
 * Henderson & Grundke, J. Chem. Phys. 63, 601 (1975)].
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__gh_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__gh_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__gh_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__gh__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__gh_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__gh__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__gh_ ################ */

/* ################ start sq_hard_sphere__py_ ################ */
/**
 * \defgroup sq_hard_sphere__py_ 3D Hard Sphere (PY)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres, Percus-Yevick
 *
 * Analytic solution of the Ornstein-Zernike equation with the Percus-Yevick closure
 * [Percus & Yevick, Phys. Rev. 110, 1 (1958); Wertheim, Phys. Rev. Lett. 10, 321 (1963)].
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>hard sphere (interaction) radius, contact distance 2R</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the hard spheres</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__py_(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__py__f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere__py__v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere__py_ ################ */

/* ################ start sq_hard_sphere_hard_shell_py ################ */
/**
 * \defgroup sq_hard_sphere_hard_shell_py 3D Hard Sphere Hard Shell (PY)
 * \ingroup sq_plugins_hard_sphere
 *
 * \brief Hard spheres with a hard shell, Percus-Yevick
 *
 * Percus-Yevick for the interaction radius R+Delta R at the volume fraction eta (1+Delta R/R)^3;
 * R and eta refer to the cores (e.g. the particles of the form factor).
 *
 *
 * \par Required parameters:
 *      <table border="0"><tr>
 *       <td>\b R</td>
 *       <td>core radius</td>
 *       <td>(default=50)</td>
 *       <td>[0;+inf)</td>
 *      </tr><tr>
 *       <td>\b eta</td>
 *       <td>volume fraction of the cores</td>
 *       <td>(default=0.2)</td>
 *       <td>[0;1)</td>
 *      </tr><tr>
 *       <td>\b Delta R</td>
 *       <td>hard shell thickness, interaction radius R+Delta R</td>
 *       <td>(default=5)</td>
 *       <td>[0;+inf)</td>
 *      </tr></table>
 */

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere_hard_shell_py(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere_hard_shell_py_f(scalar q, sasfit_param * p);

/**
 * \ingroup sq_hard_sphere__py_
 *
 * \sa sasfit_hard_spheres.h, sq_plugins_hard_sphere
 */
sasfit_hard_spheres_DLLEXP scalar sasfit_sq_hard_sphere_hard_shell_py_v(scalar q, sasfit_param * p, int dist);
/* ################ stop sq_hard_sphere_hard_shell_py ################ */


#endif // this file


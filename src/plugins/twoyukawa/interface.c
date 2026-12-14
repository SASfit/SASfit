/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#ifdef MAKE_SASFIT_PLUGIN
#include "include/private.h"
#include "include/2Y_cpoly.h"
#include "include/2Y_OneYukawa.h"
#include "include/2Y_PairCorrelation.h"
#include "include/2Y_TwoYukawa.h"
#include "include/2Y_utility.h"

// functions to mark for export
SASFIT_PLUGIN_EXP_BEGIN(4)
SASFIT_PLUGIN_EXP_ADD( sq_one_yukawa )
SASFIT_PLUGIN_EXP_ADD( sq_two_yukawa )
SASFIT_PLUGIN_EXP_ADD( sq_two_yukawa_potential )
SASFIT_PLUGIN_EXP_ADD( sq_two_yukawa_gr )

SASFIT_PLUGIN_EXP_END

// import functions from other plugins
SASFIT_PLUGIN_IMP_NONE

SASFIT_PLUGIN_INTERFACE

void do_at_init(void)
{
	// insert custom init code here (optional)

	// 2026-12-13: the g(r) spline is thread-local and allocated on first use in each thread
	// (sasfit_sq_two_yukawa_gr.c); grlinear_T was never used and is removed
}

#endif


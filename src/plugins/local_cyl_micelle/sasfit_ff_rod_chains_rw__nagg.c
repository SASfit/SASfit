/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11 (plugin version of the libsasfit function), see utils_loc_cyl.c

scalar sasfit_ff_rod_chains_rw__nagg(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lcm_rod_profile(q, param, LCM_CHAINS, LCM_NAGG);
}

scalar sasfit_ff_rod_chains_rw__nagg_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no single scattering amplitude (self term of the chains)
	return 0.0;
}

scalar sasfit_ff_rod_chains_rw__nagg_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lcm_volume(q, param, dist, LCM_CHAINS, LCM_NAGG);
}

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-11 (plugin version of the libsasfit function), see utils_loc_cyl.c

scalar sasfit_ff_worm_chains_rw_(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lcm_worm_chains(q, param, LCM_PLAIN);
}

scalar sasfit_ff_worm_chains_rw__f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no single scattering amplitude (self term of the chains)
	return 0.0;
}

scalar sasfit_ff_worm_chains_rw__v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lcm_volume(q, param, dist, LCM_CHAINS, LCM_PLAIN);
}

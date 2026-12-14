/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 */

#include "include/private.h"
#include <sasfit_error_ff.h>

// implemented 2026-12-10, see sasfit_ff_local_planar_objects_utils.c

scalar sasfit_ff_cylulv_chain_rw__nagg(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lpm_local_planar(q, param, LPM_CYL, LPM_NAGG);
}

scalar sasfit_ff_cylulv_chain_rw__nagg_f(scalar q, sasfit_param * param)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	// no single scattering amplitude (self term of the chains)
	return 0.0;
}

scalar sasfit_ff_cylulv_chain_rw__nagg_v(scalar q, sasfit_param * param, int dist)
{
	SASFIT_ASSERT_PTR(param); // assert pointer param is valid

	return lpm_local_planar_v(q, param, dist, LPM_CYL, LPM_NAGG);
}

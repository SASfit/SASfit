/*
 * src/sasfit_ff/disc_rwbrush/sasfit_ff_disc_rwbrush_lc.c
 *
 * Copyright (c) 2008-2009, Paul Scherrer Institute (PSI)
 *
 * This file is part of SASfit.
 *
 * SASfit is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * SASfit is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with SASfit.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Author(s) of this file:
 *   Joachim Kohlbrecher (joachim.kohlbrecher@psi.ch)
 *   Ingo Bressler (ingo.bressler@bam.de)
 */

#include "include/private.h"

scalar sasfit_ff_disc_rwbrush_lc(scalar q, sasfit_param * param)
{
	DISC_RWBRUSH_HEADER;

	LC		= PARAM0;
	V_CORE	= PARAM1;
	SASFIT_CHECK_COND1((LC < 0.0), param, "Lc(%lg) < 0",LC);
	SASFIT_CHECK_COND1((V_CORE < 0.0), param, "V_core(%lg) < 0",V_CORE);

	// 2026-12-23: chains on both faces (Nagg = 2 S n_agg in DISC_RWBRUSH_BODY), so the core of thickness L_core
	// holds 2 n_agg core blocks per face area: L_core (1 - xsolv_core) = 2 n_agg V_core, as in DISC+Chains(RW);
	// the factor 2 was missing (_Lc: twice too many chains, I(0) 4x; _nagg: core half as thick)
	N_AGG = LC * (1.0-XSOLV_CORE)/(2.0*V_CORE);

	DISC_RWBRUSH_BODY;
}


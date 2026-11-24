# cmake_minimum_required(VERSION 3.0)

# the project name
set(PRJ_NAME sasfit_sheared_objects)

# required external libs which are installed on the system
set(LIBS_EXT
	GSL
)

# source files
set(SOURCE_${PRJ_NAME}
	sasfit_ff_sheared_cylinders__maier_saupe_.c
	sasfit_ff_sheared_cylinders__heavyside_.c
	sasfit_ff_sheared_cylinders__boltzmann_.c
	sasfit_ff_sheared_cylinders__gauss_.c
	sasfit_ff_sheared_cylinders__hayterpenfold_.c
	sasfit_ff_sheared_cylinders__onsager_.c
	sasfit_ff_sheared_cylinders__legendre_.c

	sasfit_ff_sheared_spheroids__maier_saupe_.c
	sasfit_ff_sheared_spheroids__heavyside_.c
	sasfit_ff_sheared_spheroids__boltzmann_.c
	sasfit_ff_sheared_spheroids__gauss_.c
	sasfit_ff_sheared_spheroids__hayterpenfold_.c
	sasfit_ff_sheared_spheroids__onsager_.c

	sasfit_ff_sheared_objects_utils.c
	interface.c
)

# add plugin path for finding 'Find*.cmake' files for new <LIBS_EXT>
set(REL_CMAKE_MODULE_PATH .)

#                                                       #
### no adjustments required below this line (usually) ###
#                                                       #

project(${PRJ_NAME} C)

set(LIB_IS_PLUGIN true)

set(SRC_DIR ${${PRJ_NAME}_SOURCE_DIR})
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${SRC_DIR}/${MODULE_PATH}")

include(SasfitCmakeUtils)
sasfit_cmake_plugin()

cmake_minimum_required(VERSION 3.22)
project(lbus VERSION 0.4.4 LANGUAGES CXX)

# Project options
option(LBUS_BUILD_DOC "Generate API documentation with Doxygen" OFF)

set(CMAKE_VERBOSE_MAKEFILE OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
set(CMAKE_COLOR_DIAGNOSTICS ON CACHE BOOL "Produce colored compiler output")
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

set(LBUS_CXX_FLAGS
	-Wall -Wextra
	-Wold-style-cast -Wfloat-conversion
)

# lbus
configure_file(version.h.in ${CMAKE_CURRENT_SOURCE_DIR}/lbus/version.h)
add_library(lbus SHARED
	lbus/channel_device.h
	lbus/coils.h lbus/coils.cpp
	lbus/correlator.h lbus/correlator.cpp
	lbus/counters.h lbus/counters.cpp
	lbus/dcsource.h lbus/dcsource.cpp
	lbus/device.h lbus/device.cpp
	lbus/heater.h lbus/heater.cpp
	lbus/json_fwd.h lbus/json.h
	lbus/lbus.h lbus/lbus.cpp
	lbus/magneto.h lbus/magneto.cpp
	lbus/motors.h lbus/motors.cpp
	lbus/photon_generator.h lbus/photon_generator.cpp
	lbus/pin_diode.h lbus/pin_diode.cpp
	lbus/pockels_switch.h lbus/pockels_switch.cpp
	lbus/quadrant_diode.h lbus/quadrant_diode.cpp
	lbus/regulator.h lbus/regulator.cpp
	lbus/version.h
)
target_compile_options(lbus PRIVATE ${LBUS_CXX_FLAGS})
target_include_directories(lbus PUBLIC .)
find_package(Boost REQUIRED)
target_link_libraries(lbus PUBLIC
	Boost::boost
)

# Utils
add_executable(lslbus utils/lslbus.cpp)
add_executable(motors utils/motors.cpp)
add_executable(heater-scan utils/heater_scan.cpp)
set(LBUS_UTILS lslbus motors heater-scan)
foreach(target ${LBUS_UTILS})
	target_compile_options(${target} PRIVATE ${LBUS_CXX_FLAGS})
	target_link_libraries(${target} PRIVATE lbus)
endforeach(target)

# Python bindings
set(PYBIND11_FINDPYTHON ON)
find_package(pybind11 CONFIG REQUIRED)
pybind11_add_module(pylbus MODULE
	python/array.h
	python/channel_device.h
	python/coils.cpp
	python/correlator.cpp
	python/counters.cpp
	python/dcsource.cpp
	python/device.cpp
	python/heater.cpp
	python/lbus.cpp
	python/magneto.cpp
	python/main.h python/main.cpp
	python/motors.cpp
	python/photon_generator.cpp
	python/pin_diode.cpp
	python/pockels_switch.cpp
	python/quadrant_diode.cpp
	python/regulator.cpp
)
target_compile_options(pylbus PRIVATE ${LBUS_CXX_FLAGS})
target_link_libraries(pylbus PRIVATE -llbus)
set_target_properties(pylbus PROPERTIES
	OUTPUT_NAME lbus
	EXCLUDE_FROM_ALL ON
)

# Doxygen
if(${LBUS_BUILD_DOC})
	find_package(Doxygen REQUIRED)
	set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
	set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)
	configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)
	add_custom_target(doc
		COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
		WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
		COMMENT "Building documentation with Doxygen"
		VERBATIM)
endif()

include(package)

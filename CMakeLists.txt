cmake_minimum_required(VERSION 3.28)
project(vkvgpp VERSION 0.0.1 DESCRIPTION "C++ wrapper for vkvg" LANGUAGES CXX C)

include(CheckIncludeFile)
include(GNUInstallDirs)

option(VKVGPP_FETCH_VKVG_GIT "FetchContent vkvg from Git" ON)
option(VKVGPP_BUILD_EXAMPLES "Build examples" OFF)

add_library(vkvgpp STATIC
	src/Font.cpp
	src/Text.cpp
	src/Device.cpp
	src/Pattern.cpp
	src/Surface.cpp
	src/Context.cpp
)
set_target_properties(vkvgpp PROPERTIES CMAKE_CXX_STANDARD 14)
target_include_directories(vkvgpp PUBLIC include)

install(TARGETS vkvgpp)
install(FILES include/vkvg.hpp DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(${VKVGPP_FETCH_VKVG_GIT})
	set(FETCHCONTENT_QUIET OFF)
	include(FetchContent)
	option(VKVGPP_FETCH_VKVG_GIT_TAG
		"vkvg Git Tag to fetch from"
		"61887b0627a0777058bfb72836cf3081b6db062b")

	FetchContent_Declare(
				vkvg
				GIT_REPOSITORY  https://github.com/jpbruyere/vkvg.git
				# Latest commit as of Dec 1st, 2026
				GIT_TAG         ${VKVGPP_FETCH_VKVG_GIT_TAG}
				)
	FetchContent_MakeAvailable(vkvg)
endif()

target_link_libraries(vkvgpp PUBLIC vkvg)

if(${VKVGPP_BUILD_EXAMPLES})
	add_executable(vkvgpp_example example/example.cpp)
	find_package(Vulkan REQUIRED)
	target_link_libraries(vkvgpp_example PRIVATE
		vkvgpp
		Vulkan::Vulkan ${Vulkan_LIBRARIES}
		)
	set_target_properties(
		vkvgpp_example
		PROPERTIES
		CMAKE_CXX_STANDARD 20
		CMAKE_CXX_STANDARD_REQUIRED ON
		)
endif()

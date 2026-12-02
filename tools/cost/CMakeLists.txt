# SPDX-License-Identifier: GPL-3.0-only
# The LXR cost bench: Tack's host engine library (its host/CMakeLists.txt) and tools/cost/lxr_bench.c.
#   cmake -S tools/cost -B build/cost -DTACK=/path/to/tack && cmake --build build/cost --target lxr_bench
cmake_minimum_required(VERSION 3.21)
project(LoVE_cost C CXX)
set(LXR_HOST_CLAP OFF CACHE BOOL "" FORCE)
add_subdirectory(${TACK}/host tack EXCLUDE_FROM_ALL)
add_executable(lxr_bench lxr_bench.c)
target_link_libraries(lxr_bench PRIVATE lxr_engine)
add_executable(wt_check wt_check.c)
target_link_libraries(wt_check PRIVATE lxr_engine m)

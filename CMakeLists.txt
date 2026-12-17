cmake_minimum_required(VERSION 3.20)
project(redux LANGUAGES CXX C)
include(CheckCXXSourceCompiles)

set(CMAKE_CXX_STANDARD 26)
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Boost REQUIRED COMPONENTS program_options timer json)
find_package(GTest REQUIRED)
find_package(TBB REQUIRED)

if(EXISTS "/proc/sys/abi/sve_default_vector_length")
    file(READ "/proc/sys/abi/sve_default_vector_length" SVE_DEFAULT_VECTOR_LENGTH)
    string(STRIP "${SVE_DEFAULT_VECTOR_LENGTH}" SVE_DEFAULT_VECTOR_LENGTH)
    math(EXPR SVE_VECTOR_BITS "${SVE_DEFAULT_VECTOR_LENGTH} * 8")
else()
    set(SVE_VECTOR_BITS 0)
endif()

if( $ENV{CC} MATCHES "clang" )
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
endif()

# -fvariable-expansion-in-unroller --param max-unrolled-insns=5000
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native -ffast-math -funroll-loops")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -march=native -ffast-math -funroll-loops")

set(SVE2_FLAGS "-march=armv8.5-a+sve -msve-vector-bits=${SVE_VECTOR_BITS}")
set(AVX_FLAGS "-mavx2")

set(__SAVE_C_FLAGS "${CMAKE_C_FLAGS}")
set(__SAVE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

check_cxx_source_compiles("
#if defined(__AVX512F__) || defined(__AVX__)
int main() { return 0; }
#else
#error No avx512 support
#endif
" IS_AVX)

check_cxx_source_compiles("
#if defined(__ARM_NEON__) || defined(__ARM_NEON)
int main() { return 0; }
#else
#error no neon support
#endif
" IS_NEON)

check_cxx_source_compiles("
    #if defined(__ARM_FEATURE_SVE)
    int main() { return 0; }
    #else
    #error no sve2 support
    #endif
" IS_SVE2)

set(CMAKE_C_FLAGS "${__SAVE_C_FLAGS}" )
set(CMAKE_CXX_FLAGS "${__SAVE_CXX_FLAGS}")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DPARALLEL -Wall -Wextra -Wpedantic -Werror")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DPARALLEL -Wall -Wextra -Wpedantic -Werror")
if( IS_AVX )
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${AVX_FLAGS}")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${AVX_FLAGS}")
elseif( IS_SVE2 )
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${SVE2_FLAGS}")
    set(CMAKE_C_FLAGS "${CMAKE_CXX_FLAGS} ${SVE2_FLAGS}")
elseif (IS_NEON)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
elseif( CROSS_AMD64 )
    string(REPLACE "native" "x86-64-v4" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${AVX_FLAGS}")
    string(REPLACE "native" "x86-64-v4" CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${AVX_FLAGS}")
else ()
    message(FATAL_ERROR "unsupported architecture (platforms available AVX-512, NEON")
endif ()
MESSAGE(STATUS "CMAKE_CXX_FLAGS:${CMAKE_CXX_FLAGS}")

execute_process(
        COMMAND git rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_COMMIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
)
file(GENERATE
        OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated/build_flags.hpp"
        CONTENT "#pragma once\n\ninline constexpr const char* kCompilerFlags = \"${CMAKE_CXX_FLAGS}\";\n#pragma once\n\ninline constexpr const char* kGitCommitHash = \"${GIT_COMMIT_HASH}\";\n"
)

add_subdirectory(lib)

##
##
##
add_executable(redux redux.cpp
        redux.cpp
        redux.hpp
        json_support.cpp
        cpuname.cpp
        benchmark.cpp
        samplecounts.cpp
        json_support.cpp
)
target_include_directories(redux PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(redux PRIVATE vector_reduce Boost::program_options Boost::timer Boost::json TBB::tbb)


add_executable(unittests unittests.cpp)
target_include_directories(unittests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib)
target_link_libraries(unittests PRIVATE vector_reduce Boost::timer GTest::GTest GTest::Main)

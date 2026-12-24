//
// Created by parallels on 12/23/26.
//
#include <numeric>

#include "vector_reduce.h"

namespace stdx = std::experimental;
using std::vector;

template<typename T>
using simd_vector_t = std::vector<vector_t<T> >;

template<typename T>
T vector_reduce_simd_std(const T *src, size_t len, T initial)
{
    const auto sz = vector_t<T>::size() ;
    vector_t<T> zero = 0  ;
    auto remainder = len % sz;
    auto nlen = len - remainder  ;
    auto slen = nlen / sz;
    simd_vector_t<T> data(slen) ;

    for( size_t i = 0 ; i < slen ; i++ )
    {
        data[i].copy_from(&src[i * sz], stdx::vector_aligned) ;
    }

    auto vaccumulate = std::reduce(data.begin(), data.end(), zero) ;
    initial += stdx::reduce(vaccumulate) ;

    src += nlen ;
    for ( size_t i = 0 ; i < remainder  ; i++ )
        initial += *src++ ;

    return initial ;
}


template double vector_reduce_simd_std<double>(const double *src, size_t len, double initial /* = 0 */) ;
template float vector_reduce_simd_std<float>(const float *src, size_t len, float initial /* = 0 */) ;
template int64_t vector_reduce_simd_std<int64_t>(const int64_t *src, size_t len, int64_t initial /* = 0 */) ;
template int32_t vector_reduce_simd_std<int32_t>(const int32_t *src, size_t len, int32_t initial /* = 0 */) ;

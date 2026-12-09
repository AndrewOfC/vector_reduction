/*
 * MIT License
 *
 * Copyright (c) 2026 Andrew Ellis Page
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * SPDX short identifier: MIT
 */
#include <stddef.h>
#include "vector_reduce.h"

/*
 *  GENERATED CODE.  Do not make permanent modifications here.
 */
#if defined(__AVX512F__)
#include <immintrin.h>
#elif defined(__ARM_NEON__) || defined(__ARM_NEON)
#include <arm_neon.h>
#else
#error "Unsupported CPU"
#endif

int64_t vector_reduce_int64(const int64_t *src, size_t len, int64_t initial /* = 0 */)
{
#if defined(__AVX512F__)
    __m512i vaccumulate = _mm512_setzero_si512() ;

    /*
     * 
     */
    while( len >= 16 * 8 ) {
        __m512i r000 = _mm512_load_epi64(&src[0]) ;
        __m512i r001 = _mm512_load_epi64(&src[8]) ;
        __m512i r002 = _mm512_load_epi64(&src[16]) ;
        __m512i r003 = _mm512_load_epi64(&src[24]) ;
        __m512i r004 = _mm512_load_epi64(&src[32]) ;
        __m512i r005 = _mm512_load_epi64(&src[40]) ;
        __m512i r006 = _mm512_load_epi64(&src[48]) ;
        __m512i r007 = _mm512_load_epi64(&src[56]) ;
        __m512i r008 = _mm512_load_epi64(&src[64]) ;
        __m512i r009 = _mm512_load_epi64(&src[72]) ;
        __m512i r010 = _mm512_load_epi64(&src[80]) ;
        __m512i r011 = _mm512_load_epi64(&src[88]) ;
        __m512i r012 = _mm512_load_epi64(&src[96]) ;
        __m512i r013 = _mm512_load_epi64(&src[104]) ;
        __m512i r014 = _mm512_load_epi64(&src[112]) ;
        __m512i r015 = _mm512_load_epi64(&src[120]) ;
        
        r000 = _mm512_add_epi64(r000, r008) ;
        r001 = _mm512_add_epi64(r001, r009) ;
        r002 = _mm512_add_epi64(r002, r010) ;
        r003 = _mm512_add_epi64(r003, r011) ;
        r004 = _mm512_add_epi64(r004, r012) ;
        r005 = _mm512_add_epi64(r005, r013) ;
        r006 = _mm512_add_epi64(r006, r014) ;
        r007 = _mm512_add_epi64(r007, r015) ;
        
        r000 = _mm512_add_epi64(r000, r004) ;
        r001 = _mm512_add_epi64(r001, r005) ;
        r002 = _mm512_add_epi64(r002, r006) ;
        r003 = _mm512_add_epi64(r003, r007) ;
        
        r000 = _mm512_add_epi64(r000, r002) ;
        r001 = _mm512_add_epi64(r001, r003) ;
        
        r000 = _mm512_add_epi64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 16 * 8 ;
        src += 16 * 8  ;
    } // while
    /*
     * 
     */
    while( len >= 8 * 8 ) {
        __m512i r000 = _mm512_load_epi64(&src[0]) ;
        __m512i r001 = _mm512_load_epi64(&src[8]) ;
        __m512i r002 = _mm512_load_epi64(&src[16]) ;
        __m512i r003 = _mm512_load_epi64(&src[24]) ;
        __m512i r004 = _mm512_load_epi64(&src[32]) ;
        __m512i r005 = _mm512_load_epi64(&src[40]) ;
        __m512i r006 = _mm512_load_epi64(&src[48]) ;
        __m512i r007 = _mm512_load_epi64(&src[56]) ;
        
        r000 = _mm512_add_epi64(r000, r004) ;
        r001 = _mm512_add_epi64(r001, r005) ;
        r002 = _mm512_add_epi64(r002, r006) ;
        r003 = _mm512_add_epi64(r003, r007) ;
        
        r000 = _mm512_add_epi64(r000, r002) ;
        r001 = _mm512_add_epi64(r001, r003) ;
        
        r000 = _mm512_add_epi64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 8 * 8 ;
        src += 8 * 8  ;
    } // while
    /*
     * 
     */
    while( len >= 4 * 8 ) {
        __m512i r000 = _mm512_load_epi64(&src[0]) ;
        __m512i r001 = _mm512_load_epi64(&src[8]) ;
        __m512i r002 = _mm512_load_epi64(&src[16]) ;
        __m512i r003 = _mm512_load_epi64(&src[24]) ;
        
        r000 = _mm512_add_epi64(r000, r002) ;
        r001 = _mm512_add_epi64(r001, r003) ;
        
        r000 = _mm512_add_epi64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 4 * 8 ;
        src += 4 * 8  ;
    } // while
    /*
     * 
     */
    while( len >= 2 * 8 ) {
        __m512i r000 = _mm512_load_epi64(&src[0]) ;
        __m512i r001 = _mm512_load_epi64(&src[8]) ;
        
        r000 = _mm512_add_epi64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 2 * 8 ;
        src += 2 * 8  ;
    } // while
    /*
     * 
     */
    while( len >= 1 * 8 ) {
        __m512i r000 = _mm512_load_epi64(&src[0]) ;
        vaccumulate += r000 ;
        len -= 1 * 8 ;
        src += 1 * 8  ;
    } // while
    initial += _mm512_reduce_add_epi64(vaccumulate) ;
    
    

    // clean up on aisle 3
    for( size_t i = 0 ; i < len ; i++, src++ ) {
        initial += *src ;
    }

    return initial ;
#elif defined(__ARM_NEON__) || defined(__ARM_NEON)
    int64x2_t vaccumulate = vdupq_n_s64(0.0) ;

    /*
     * 
     */
    while( len >= 16 * 2 ) {
        int64x2_t r000 = vld1q_s64(&src[0]) ;
        int64x2_t r001 = vld1q_s64(&src[2]) ;
        int64x2_t r002 = vld1q_s64(&src[4]) ;
        int64x2_t r003 = vld1q_s64(&src[6]) ;
        int64x2_t r004 = vld1q_s64(&src[8]) ;
        int64x2_t r005 = vld1q_s64(&src[10]) ;
        int64x2_t r006 = vld1q_s64(&src[12]) ;
        int64x2_t r007 = vld1q_s64(&src[14]) ;
        int64x2_t r008 = vld1q_s64(&src[16]) ;
        int64x2_t r009 = vld1q_s64(&src[18]) ;
        int64x2_t r010 = vld1q_s64(&src[20]) ;
        int64x2_t r011 = vld1q_s64(&src[22]) ;
        int64x2_t r012 = vld1q_s64(&src[24]) ;
        int64x2_t r013 = vld1q_s64(&src[26]) ;
        int64x2_t r014 = vld1q_s64(&src[28]) ;
        int64x2_t r015 = vld1q_s64(&src[30]) ;
        
        r000 = vaddq_s64(r000, r008) ;
        r001 = vaddq_s64(r001, r009) ;
        r002 = vaddq_s64(r002, r010) ;
        r003 = vaddq_s64(r003, r011) ;
        r004 = vaddq_s64(r004, r012) ;
        r005 = vaddq_s64(r005, r013) ;
        r006 = vaddq_s64(r006, r014) ;
        r007 = vaddq_s64(r007, r015) ;
        
        r000 = vaddq_s64(r000, r004) ;
        r001 = vaddq_s64(r001, r005) ;
        r002 = vaddq_s64(r002, r006) ;
        r003 = vaddq_s64(r003, r007) ;
        
        r000 = vaddq_s64(r000, r002) ;
        r001 = vaddq_s64(r001, r003) ;
        
        r000 = vaddq_s64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 16 * 2 ;
        src += 16 * 2  ;
    } // while
    /*
     * 
     */
    while( len >= 8 * 2 ) {
        int64x2_t r000 = vld1q_s64(&src[0]) ;
        int64x2_t r001 = vld1q_s64(&src[2]) ;
        int64x2_t r002 = vld1q_s64(&src[4]) ;
        int64x2_t r003 = vld1q_s64(&src[6]) ;
        int64x2_t r004 = vld1q_s64(&src[8]) ;
        int64x2_t r005 = vld1q_s64(&src[10]) ;
        int64x2_t r006 = vld1q_s64(&src[12]) ;
        int64x2_t r007 = vld1q_s64(&src[14]) ;
        
        r000 = vaddq_s64(r000, r004) ;
        r001 = vaddq_s64(r001, r005) ;
        r002 = vaddq_s64(r002, r006) ;
        r003 = vaddq_s64(r003, r007) ;
        
        r000 = vaddq_s64(r000, r002) ;
        r001 = vaddq_s64(r001, r003) ;
        
        r000 = vaddq_s64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 8 * 2 ;
        src += 8 * 2  ;
    } // while
    /*
     * 
     */
    while( len >= 4 * 2 ) {
        int64x2_t r000 = vld1q_s64(&src[0]) ;
        int64x2_t r001 = vld1q_s64(&src[2]) ;
        int64x2_t r002 = vld1q_s64(&src[4]) ;
        int64x2_t r003 = vld1q_s64(&src[6]) ;
        
        r000 = vaddq_s64(r000, r002) ;
        r001 = vaddq_s64(r001, r003) ;
        
        r000 = vaddq_s64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 4 * 2 ;
        src += 4 * 2  ;
    } // while
    /*
     * 
     */
    while( len >= 2 * 2 ) {
        int64x2_t r000 = vld1q_s64(&src[0]) ;
        int64x2_t r001 = vld1q_s64(&src[2]) ;
        
        r000 = vaddq_s64(r000, r001) ;
        vaccumulate += r000 ;
        len -= 2 * 2 ;
        src += 2 * 2  ;
    } // while
    /*
     * 
     */
    while( len >= 1 * 2 ) {
        int64x2_t r000 = vld1q_s64(&src[0]) ;
        vaccumulate += r000 ;
        len -= 1 * 2 ;
        src += 1 * 2  ;
    } // while
    
    initial += vgetq_lane_s64(vaccumulate, 0) + vgetq_lane_s64(vaccumulate, 1) ;
    
    

    // clean up on aisle 3
    for( size_t i = 0 ; i < len ; i++, src++ ) {
        initial += *src ;
    }

    return initial ;
#else
#error "Unsupported CPU or no vectorization defined"
#endif
}


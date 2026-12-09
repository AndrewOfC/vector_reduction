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

int32_t vector_reduce_int32(const int32_t *src, size_t len, int32_t initial /* = 0 */)
{
#if defined(__AVX512F__)
    __m512i vaccumulate = _mm512_setzero_si512() ;

    /*
     * 
     */
    while( len >= 16 * 16 ) {
        __m512i r000 = _mm512_load_epi32(&src[0]) ;
        __m512i r001 = _mm512_load_epi32(&src[16]) ;
        __m512i r002 = _mm512_load_epi32(&src[32]) ;
        __m512i r003 = _mm512_load_epi32(&src[48]) ;
        __m512i r004 = _mm512_load_epi32(&src[64]) ;
        __m512i r005 = _mm512_load_epi32(&src[80]) ;
        __m512i r006 = _mm512_load_epi32(&src[96]) ;
        __m512i r007 = _mm512_load_epi32(&src[112]) ;
        __m512i r008 = _mm512_load_epi32(&src[128]) ;
        __m512i r009 = _mm512_load_epi32(&src[144]) ;
        __m512i r010 = _mm512_load_epi32(&src[160]) ;
        __m512i r011 = _mm512_load_epi32(&src[176]) ;
        __m512i r012 = _mm512_load_epi32(&src[192]) ;
        __m512i r013 = _mm512_load_epi32(&src[208]) ;
        __m512i r014 = _mm512_load_epi32(&src[224]) ;
        __m512i r015 = _mm512_load_epi32(&src[240]) ;
        
        r000 = _mm512_add_epi32(r000, r008) ;
        r001 = _mm512_add_epi32(r001, r009) ;
        r002 = _mm512_add_epi32(r002, r010) ;
        r003 = _mm512_add_epi32(r003, r011) ;
        r004 = _mm512_add_epi32(r004, r012) ;
        r005 = _mm512_add_epi32(r005, r013) ;
        r006 = _mm512_add_epi32(r006, r014) ;
        r007 = _mm512_add_epi32(r007, r015) ;
        
        r000 = _mm512_add_epi32(r000, r004) ;
        r001 = _mm512_add_epi32(r001, r005) ;
        r002 = _mm512_add_epi32(r002, r006) ;
        r003 = _mm512_add_epi32(r003, r007) ;
        
        r000 = _mm512_add_epi32(r000, r002) ;
        r001 = _mm512_add_epi32(r001, r003) ;
        
        r000 = _mm512_add_epi32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 16 * 16 ;
        src += 16 * 16  ;
    } // while
    /*
     * 
     */
    while( len >= 8 * 16 ) {
        __m512i r000 = _mm512_load_epi32(&src[0]) ;
        __m512i r001 = _mm512_load_epi32(&src[16]) ;
        __m512i r002 = _mm512_load_epi32(&src[32]) ;
        __m512i r003 = _mm512_load_epi32(&src[48]) ;
        __m512i r004 = _mm512_load_epi32(&src[64]) ;
        __m512i r005 = _mm512_load_epi32(&src[80]) ;
        __m512i r006 = _mm512_load_epi32(&src[96]) ;
        __m512i r007 = _mm512_load_epi32(&src[112]) ;
        
        r000 = _mm512_add_epi32(r000, r004) ;
        r001 = _mm512_add_epi32(r001, r005) ;
        r002 = _mm512_add_epi32(r002, r006) ;
        r003 = _mm512_add_epi32(r003, r007) ;
        
        r000 = _mm512_add_epi32(r000, r002) ;
        r001 = _mm512_add_epi32(r001, r003) ;
        
        r000 = _mm512_add_epi32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 8 * 16 ;
        src += 8 * 16  ;
    } // while
    /*
     * 
     */
    while( len >= 4 * 16 ) {
        __m512i r000 = _mm512_load_epi32(&src[0]) ;
        __m512i r001 = _mm512_load_epi32(&src[16]) ;
        __m512i r002 = _mm512_load_epi32(&src[32]) ;
        __m512i r003 = _mm512_load_epi32(&src[48]) ;
        
        r000 = _mm512_add_epi32(r000, r002) ;
        r001 = _mm512_add_epi32(r001, r003) ;
        
        r000 = _mm512_add_epi32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 4 * 16 ;
        src += 4 * 16  ;
    } // while
    /*
     * 
     */
    while( len >= 2 * 16 ) {
        __m512i r000 = _mm512_load_epi32(&src[0]) ;
        __m512i r001 = _mm512_load_epi32(&src[16]) ;
        
        r000 = _mm512_add_epi32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 2 * 16 ;
        src += 2 * 16  ;
    } // while
    /*
     * 
     */
    while( len >= 1 * 16 ) {
        __m512i r000 = _mm512_load_epi32(&src[0]) ;
        vaccumulate += r000 ;
        len -= 1 * 16 ;
        src += 1 * 16  ;
    } // while
    initial += _mm512_reduce_add_epi32(vaccumulate) ;
    
    

    // clean up on aisle 3
    for( size_t i = 0 ; i < len ; i++, src++ ) {
        initial += *src ;
    }

    return initial ;
#elif defined(__ARM_NEON__) || defined(__ARM_NEON)
    int32x4_t vaccumulate = vdupq_n_s32(0.0) ;

    /*
     * 
     */
    while( len >= 16 * 4 ) {
        int32x4_t r000 = vld1q_s32(&src[0]) ;
        int32x4_t r001 = vld1q_s32(&src[4]) ;
        int32x4_t r002 = vld1q_s32(&src[8]) ;
        int32x4_t r003 = vld1q_s32(&src[12]) ;
        int32x4_t r004 = vld1q_s32(&src[16]) ;
        int32x4_t r005 = vld1q_s32(&src[20]) ;
        int32x4_t r006 = vld1q_s32(&src[24]) ;
        int32x4_t r007 = vld1q_s32(&src[28]) ;
        int32x4_t r008 = vld1q_s32(&src[32]) ;
        int32x4_t r009 = vld1q_s32(&src[36]) ;
        int32x4_t r010 = vld1q_s32(&src[40]) ;
        int32x4_t r011 = vld1q_s32(&src[44]) ;
        int32x4_t r012 = vld1q_s32(&src[48]) ;
        int32x4_t r013 = vld1q_s32(&src[52]) ;
        int32x4_t r014 = vld1q_s32(&src[56]) ;
        int32x4_t r015 = vld1q_s32(&src[60]) ;
        
        r000 = vaddq_s32(r000, r008) ;
        r001 = vaddq_s32(r001, r009) ;
        r002 = vaddq_s32(r002, r010) ;
        r003 = vaddq_s32(r003, r011) ;
        r004 = vaddq_s32(r004, r012) ;
        r005 = vaddq_s32(r005, r013) ;
        r006 = vaddq_s32(r006, r014) ;
        r007 = vaddq_s32(r007, r015) ;
        
        r000 = vaddq_s32(r000, r004) ;
        r001 = vaddq_s32(r001, r005) ;
        r002 = vaddq_s32(r002, r006) ;
        r003 = vaddq_s32(r003, r007) ;
        
        r000 = vaddq_s32(r000, r002) ;
        r001 = vaddq_s32(r001, r003) ;
        
        r000 = vaddq_s32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 16 * 4 ;
        src += 16 * 4  ;
    } // while
    /*
     * 
     */
    while( len >= 8 * 4 ) {
        int32x4_t r000 = vld1q_s32(&src[0]) ;
        int32x4_t r001 = vld1q_s32(&src[4]) ;
        int32x4_t r002 = vld1q_s32(&src[8]) ;
        int32x4_t r003 = vld1q_s32(&src[12]) ;
        int32x4_t r004 = vld1q_s32(&src[16]) ;
        int32x4_t r005 = vld1q_s32(&src[20]) ;
        int32x4_t r006 = vld1q_s32(&src[24]) ;
        int32x4_t r007 = vld1q_s32(&src[28]) ;
        
        r000 = vaddq_s32(r000, r004) ;
        r001 = vaddq_s32(r001, r005) ;
        r002 = vaddq_s32(r002, r006) ;
        r003 = vaddq_s32(r003, r007) ;
        
        r000 = vaddq_s32(r000, r002) ;
        r001 = vaddq_s32(r001, r003) ;
        
        r000 = vaddq_s32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 8 * 4 ;
        src += 8 * 4  ;
    } // while
    /*
     * 
     */
    while( len >= 4 * 4 ) {
        int32x4_t r000 = vld1q_s32(&src[0]) ;
        int32x4_t r001 = vld1q_s32(&src[4]) ;
        int32x4_t r002 = vld1q_s32(&src[8]) ;
        int32x4_t r003 = vld1q_s32(&src[12]) ;
        
        r000 = vaddq_s32(r000, r002) ;
        r001 = vaddq_s32(r001, r003) ;
        
        r000 = vaddq_s32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 4 * 4 ;
        src += 4 * 4  ;
    } // while
    /*
     * 
     */
    while( len >= 2 * 4 ) {
        int32x4_t r000 = vld1q_s32(&src[0]) ;
        int32x4_t r001 = vld1q_s32(&src[4]) ;
        
        r000 = vaddq_s32(r000, r001) ;
        vaccumulate += r000 ;
        len -= 2 * 4 ;
        src += 2 * 4  ;
    } // while
    /*
     * 
     */
    while( len >= 1 * 4 ) {
        int32x4_t r000 = vld1q_s32(&src[0]) ;
        vaccumulate += r000 ;
        len -= 1 * 4 ;
        src += 1 * 4  ;
    } // while
    
    initial += vgetq_lane_s32(vaccumulate, 0) + vgetq_lane_s32(vaccumulate, 1) + vgetq_lane_s32(vaccumulate, 2) + vgetq_lane_s32(vaccumulate, 3) ;
    
    

    // clean up on aisle 3
    for( size_t i = 0 ; i < len ; i++, src++ ) {
        initial += *src ;
    }

    return initial ;
#else
#error "Unsupported CPU or no vectorization defined"
#endif
}


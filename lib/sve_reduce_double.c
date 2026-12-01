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
#if defined(__ARM_FEATURE_SVE)
#include <arm_sve.h>
#else
#error "SVE not supported or not enabled"
#endif

double sve_reduce_double(const double *src, size_t len, double initial /* = 0 */)
{
    svfloat64_t vaccumulate = svdup_f64(0.0) ;
    double final[32] ;
    svbool_t pg = svptrue_b64();
    uint64_t lanes = svcntd();
    /*
     * 
     */
    while( len >= 16 * lanes ) {
        svfloat64_t r000 = svld1_f64(pg, &src[0*lanes]) ;
        svfloat64_t r001 = svld1_f64(pg, &src[1*lanes]) ;
        svfloat64_t r002 = svld1_f64(pg, &src[2*lanes]) ;
        svfloat64_t r003 = svld1_f64(pg, &src[3*lanes]) ;
        svfloat64_t r004 = svld1_f64(pg, &src[4*lanes]) ;
        svfloat64_t r005 = svld1_f64(pg, &src[5*lanes]) ;
        svfloat64_t r006 = svld1_f64(pg, &src[6*lanes]) ;
        svfloat64_t r007 = svld1_f64(pg, &src[7*lanes]) ;
        svfloat64_t r008 = svld1_f64(pg, &src[8*lanes]) ;
        svfloat64_t r009 = svld1_f64(pg, &src[9*lanes]) ;
        svfloat64_t r010 = svld1_f64(pg, &src[10*lanes]) ;
        svfloat64_t r011 = svld1_f64(pg, &src[11*lanes]) ;
        svfloat64_t r012 = svld1_f64(pg, &src[12*lanes]) ;
        svfloat64_t r013 = svld1_f64(pg, &src[13*lanes]) ;
        svfloat64_t r014 = svld1_f64(pg, &src[14*lanes]) ;
        svfloat64_t r015 = svld1_f64(pg, &src[15*lanes]) ;
        
        r000 = svadd_f64_x(pg, r000, r008) ;
        r001 = svadd_f64_x(pg, r001, r009) ;
        r002 = svadd_f64_x(pg, r002, r010) ;
        r003 = svadd_f64_x(pg, r003, r011) ;
        r004 = svadd_f64_x(pg, r004, r012) ;
        r005 = svadd_f64_x(pg, r005, r013) ;
        r006 = svadd_f64_x(pg, r006, r014) ;
        r007 = svadd_f64_x(pg, r007, r015) ;
        
        r000 = svadd_f64_x(pg, r000, r004) ;
        r001 = svadd_f64_x(pg, r001, r005) ;
        r002 = svadd_f64_x(pg, r002, r006) ;
        r003 = svadd_f64_x(pg, r003, r007) ;
        
        r000 = svadd_f64_x(pg, r000, r002) ;
        r001 = svadd_f64_x(pg, r001, r003) ;
        
        r000 = svadd_f64_x(pg, r000, r001) ;
        vaccumulate += r000 ;
        len -= 16 * lanes ;
        src += 16 * lanes  ;
    } // while
    /*
     * 
     */
    while( len >= 8 * lanes ) {
        svfloat64_t r000 = svld1_f64(pg, &src[0*lanes]) ;
        svfloat64_t r001 = svld1_f64(pg, &src[1*lanes]) ;
        svfloat64_t r002 = svld1_f64(pg, &src[2*lanes]) ;
        svfloat64_t r003 = svld1_f64(pg, &src[3*lanes]) ;
        svfloat64_t r004 = svld1_f64(pg, &src[4*lanes]) ;
        svfloat64_t r005 = svld1_f64(pg, &src[5*lanes]) ;
        svfloat64_t r006 = svld1_f64(pg, &src[6*lanes]) ;
        svfloat64_t r007 = svld1_f64(pg, &src[7*lanes]) ;
        
        r000 = svadd_f64_x(pg, r000, r004) ;
        r001 = svadd_f64_x(pg, r001, r005) ;
        r002 = svadd_f64_x(pg, r002, r006) ;
        r003 = svadd_f64_x(pg, r003, r007) ;
        
        r000 = svadd_f64_x(pg, r000, r002) ;
        r001 = svadd_f64_x(pg, r001, r003) ;
        
        r000 = svadd_f64_x(pg, r000, r001) ;
        vaccumulate += r000 ;
        len -= 8 * lanes ;
        src += 8 * lanes  ;
    } // while
    /*
     * 
     */
    while( len >= 4 * lanes ) {
        svfloat64_t r000 = svld1_f64(pg, &src[0*lanes]) ;
        svfloat64_t r001 = svld1_f64(pg, &src[1*lanes]) ;
        svfloat64_t r002 = svld1_f64(pg, &src[2*lanes]) ;
        svfloat64_t r003 = svld1_f64(pg, &src[3*lanes]) ;
        
        r000 = svadd_f64_x(pg, r000, r002) ;
        r001 = svadd_f64_x(pg, r001, r003) ;
        
        r000 = svadd_f64_x(pg, r000, r001) ;
        vaccumulate += r000 ;
        len -= 4 * lanes ;
        src += 4 * lanes  ;
    } // while
    /*
     * 
     */
    while( len >= 2 * lanes ) {
        svfloat64_t r000 = svld1_f64(pg, &src[0*lanes]) ;
        svfloat64_t r001 = svld1_f64(pg, &src[1*lanes]) ;
        
        r000 = svadd_f64_x(pg, r000, r001) ;
        vaccumulate += r000 ;
        len -= 2 * lanes ;
        src += 2 * lanes  ;
    } // while
    /*
     * 
     */
    while( len >= 1 * lanes ) {
        svfloat64_t r000 = svld1_f64(pg, &src[0*lanes]) ;
        vaccumulate += r000 ;
        len -= 1 * lanes ;
        src += 1 * lanes  ;
    } // while
    
    
    svst1_f64(pg, &final[0], vaccumulate) ;
    for (uint64_t i = 0; i < lanes; i++)
        initial += final[i] ;
    

    // clean up on aisle 3
    for( size_t i = 0 ; i < len ; i++, src++ ) {
        initial += *src ;
    }

    return initial ;
}
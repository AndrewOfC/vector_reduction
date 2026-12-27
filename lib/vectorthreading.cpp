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

//
// Created by andrew on 11/19/26.
//

#include "vectorthreading.hpp"

#include <cassert>
#include <iostream>

template<typename T>
VectorThreading<T>::VectorThreading(ReductionFunction reduction, int num_threads_/* = -1 */ )
: threadcore(num_threads_), reduction(reduction) {
    results = new T[num_threads];
    lengths = new size_t[num_threads];
    data_ptrs = new const T*[num_threads];
    for (int i = 0; i < num_threads; ++i) {
        lengths[i] = 0;
        data_ptrs[i] = nullptr;
    }
}

template<typename T>
VectorThreading<T>::~VectorThreading()
{
    delete[] lengths;
    delete[] results;
    delete[] data_ptrs;
}

template<typename T>
void VectorThreading<T>::run(int index)
{
    set_affinity( index );
    data_ptrs[index] = nullptr;
    for ( ;; ) {
        if ( wait_for_work([this, index](){ return data_ptrs[index] == nullptr; }) )
            return ;
        /*
         * the work
         */
        auto r = reduction(data_ptrs[index], lengths[index], 0);
        results[index] = r;
        data_ptrs[index] = nullptr ;
    }
}

template<typename T>
T VectorThreading<T>::reduce(const T* data, size_t len, T initial)
{
    int i ;
    {
        auto lock = get_lock();

        size_t chunk_size = (len+num_threads) / num_threads;
        chunk_size += 64 - (chunk_size % 64) ; // round up to 64 bytes
        for(  i = 0 ; i < num_threads ; i++ ) {
            data_ptrs[i] = data ;
            lengths[i] = 0;
        }
        i = 0 ;
        auto nptr = data ;
        while ( len ) {
            if ( len >= chunk_size )
                lengths[i] = chunk_size;
            else
                lengths[i] = len;
            data_ptrs[i] = nptr ;

            nptr += lengths[i] ;

            len -= lengths[i] ;
            i++;
        }
        for (  ; i < num_threads ; i++ )
        {
            lengths[i] = 0 ;
        }
        launch(num_threads) ;

    // Wait for all threads to finish
        wait_for_done(lock);
        // Combine results from all threads
        for ( i = 0; i < num_threads; ++i) {
            initial += results[i];
        }
    }

    return initial;
}

template class VectorThreading<double> ;
template class VectorThreading<float> ;
template class VectorThreading<int64_t> ;
template class VectorThreading<int32_t> ;
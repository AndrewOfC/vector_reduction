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
// Created by andrew on 12/10/26.
//

#include "vector_thread_stride.hpp"

#include <future>

template<typename T>
VectorThreadStride<T>::VectorThreadStride(int num_threads_)
: threadcore(num_threads_)
{
    results = new T[num_threads];
    lengths = new size_t[num_threads];
    for ( int i = 0; i < num_threads; i++ )
        lengths[i] = 0 ;
}

template<typename T>
VectorThreadStride<T>::~VectorThreadStride()
{
    delete [] results;
    delete [] lengths;
}

template<typename T>
T VectorThreadStride<T>::reduce(const T* data_, size_t len, T initial)
{
    auto lock = get_lock();
    auto length_per_thread = len / this->num_threads;
    auto remainder = len % this->num_threads;

    len -= remainder;
    int n = 0 ;
    while ( len > 0 )
    {
        results[n] = 0 ;
        if ( len > length_per_thread )
            lengths[n] = length_per_thread;
        else
            lengths[n] = len;

        len -= lengths[n] ;
        n += 1 ;
    } // while
    for ( auto i = n ; i < num_threads; i++ )
        lengths[i] = 0 ;

    this->data = data_;

    if ( n > 0 )
        launch(n) ;

    int offset = length_per_thread * num_threads;
    for ( size_t j = 0; j < remainder; j++)
    {
        initial += data[offset + j];
    }

    wait_for_done(lock);

    for ( int j = 0; j < n ; j++ )
    {
        initial += this->results[j];
    }
    return initial;
}

template<typename T>
void VectorThreadStride<T>::run(int lane)
{
    set_affinity(lane);
    for( ;; ) {
        if ( wait_for_work([this, lane]{return lengths[lane] ==0 ; } ) )
            return ;
        // the work
        T result_ = 0 ;
        auto index = lane;
        for( size_t i = 0; i < lengths[lane]; i++ ) {
            result_ += this->data[index];
            index += this->num_threads;
        }
        this->results[lane] = result_;
        lengths[lane] = 0 ;
    } // for
}


template class VectorThreadStride<double> ;
template class VectorThreadStride<float> ;
template class VectorThreadStride<int64_t> ;
template class VectorThreadStride<int32_t> ;
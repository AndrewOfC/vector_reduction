//
// Created by andrew on 11/19/26.
//

#include "vectorthreading.hpp"

#include <cassert>
#include <iostream>

template<typename T>
VectorThreading<T>::VectorThreading(ReductionFunction reduction, int num_threads_/* = -1 */ )
: num_threads(num_threads_ == -1 ? std::thread::hardware_concurrency() : num_threads_), reduction(reduction) {
    results = new T[num_threads];
    lengths = new size_t[num_threads];
    data_ptrs = new const T*[num_threads];
    for (int i = 0; i < num_threads; ++i) {
        lengths[i] = 0;
        data_ptrs[i] = nullptr;
    }
}
template<typename T>
void VectorThreading<T>::stop() {
    std::unique_lock<std::mutex> lock(busy_mutex);
    stop_ = true;
    assert(busies == 0) ;
    busies = num_threads ;
    busy_cv.notify_all();
    while (busies > 0) {
        ready_cv.wait(lock);
    }
}

template<typename T>
VectorThreading<T>::~VectorThreading()
{
    stop() ;
    if ( threads)
    {
        for (int i = 0; i < num_threads; ++i) {
            threads[i].join();
        }
    }

    delete[] threads;
    delete[] lengths;
    delete[] results;
    delete[] data_ptrs;
}

template<typename T>
void VectorThreading<T>::start() {
    delete [] threads ;
    busies = num_threads ;
    threads = new std::thread[num_threads];
    {
        std::unique_lock<std::mutex> lock(busy_mutex);
        for (int i = 0; i < num_threads; ++i) {
            threads[i] = std::thread(&VectorThreading::threadFunction, this, i);
        }
        while (busies > 0) {
            ready_cv.wait(lock);
        }
    }
}

template<typename T>
void VectorThreading<T>::threadFunction(VectorThreading<T>* threading, int index)
{
    threading->run(index);
}

template<typename T>
void VectorThreading<T>::run(int index)
{
    T result_ = 0 ;
    // Thread work goes here
    for ( ;; ) {
        {
            std::unique_lock<std::mutex> lock(busy_mutex);
            results[index] = result_;
            data_ptrs[index] = nullptr;
            busies -= 1 ;
            ready_cv.notify_one();
            while ( data_ptrs[index] == nullptr ) {
                busy_cv.wait(lock);
                if ( stop_ ) {
                    busies -= 1 ;
                    ready_cv.notify_one();
                    return ;
                }
            }
        }
        /*
         * the work
         */
        result_ = reduction(data_ptrs[index], lengths[index], 0);
    }
}

template<typename T>
T VectorThreading<T>::reduce(const T* data, size_t len, T initial)
{
    int i ;
    {
        std::unique_lock<std::mutex> lock(busy_mutex);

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
        busies = num_threads ;
        busy_cv.notify_all();

    // Wait for all threads to finish
        while (busies) {
            ready_cv.wait(lock);
        }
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
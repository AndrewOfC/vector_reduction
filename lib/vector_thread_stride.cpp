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
    auto remainder = len % this->num_threads;

    auto length_per_thread = len / this->num_threads;
    for ( int i = 0; i < num_threads; i++ )
        lengths[i] = length_per_thread;

    this->data = data_;

    launch() ;

    int offset = length_per_thread * num_threads;
    for (size_t i = 0; i < remainder; i++)
    {
        initial += data[offset + i];
    }

    wait_for_done(lock);

    for ( int i = 0; i < num_threads; i++ )
    {
        initial += this->results[i];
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
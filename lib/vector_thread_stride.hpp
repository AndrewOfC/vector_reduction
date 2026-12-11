//
// Created by andrew on 12/10/26.
//

#pragma once
#ifndef REDUX_VECTOR_THREAD_STRIDE_HPP
#define REDUX_VECTOR_THREAD_STRIDE_HPP
#include "vectorthreading.hpp"

template<typename T>
class VectorThreadStride : public VectorThreading<T> {
public:
    explicit VectorThreadStride(typename VectorThreading<T>::ReductionFunction reduction, int num_threads=-1) : VectorThreading<T>(reduction, num_threads) {}
    T reduce(const T* data, size_t len, T initial = 0) override;
private:
    void run(int index) override;
    size_t lengths_per_thread = 0;
    const T *data;
};



#endif //REDUX_VECTOR_THREAD_STRIDE_HPP

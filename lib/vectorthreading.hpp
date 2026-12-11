//
// Created by andrew on 11/19/26.
//

#pragma once
#ifndef REDUX_VECTORTHREADING_HPP
#define REDUX_VECTORTHREADING_HPP
#include <condition_variable>
#include <functional>
#include <thread>

#include "threadcore.hpp"

template<typename T>
class VectorThreading : public threadcore {
public:
    using ReductionFunction = T (*)(const T*, size_t, T);

    explicit VectorThreading(ReductionFunction reduction, int num_threads=-1) ;
    virtual ~VectorThreading() ;

    virtual T reduce(const T*, size_t len, T initial = 0) ;

private:
    void run(int index) override;
    T result ;
    ReductionFunction const reduction;

    const T **data_ptrs ;// one per thread
    size_t *lengths ;// one per thread
protected:
    T *results ;
};

#endif //REDUX_VECTORTHREADING_HPP

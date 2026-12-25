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

    T reduce(const T*, size_t len, T initial = 0) ;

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

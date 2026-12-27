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
// Created by andrew on 10/21/26.
//

#include <numeric>
#include <boost/align/aligned_allocator.hpp>
#include <gtest/gtest.h>

#include "vector_reduce.h"
#include <vectorthreading.hpp>
#include <boost/iterator/is_iterator.hpp>

#include "vector_thread_stride.hpp"

template<typename ty>
using vector_aligned64_t = std::vector<ty, boost::alignment::aligned_allocator<ty, 64>>;

#ifdef __AVX512F__
#define VECTOR_SIZE_IN_BITS 512
#elif defined(__ARM_NEON__) || defined(__ARM_NEON)
#define VECTOR_SIZE_IN_BITS 128
#else
#error "Unsupported architecture"
#endif

template<typename T>
void CreateTrivialData(vector_aligned64_t<T>& data, size_t n) {
    data.resize(n);
    for (size_t i = 0; i < n; ++i) {
        data[i] = static_cast<T>(i);
    }
}

template<typename T>
void TrivalTestInner(size_t n) {
    vector_aligned64_t<T> data;
    CreateTrivialData(data, n);
    auto correct = std::reduce(data.begin(), data.end(), static_cast<T>(0));

    auto check = vector_reduce_cpu(data.data(), data.size(), static_cast<T>(0));;
    EXPECT_EQ(correct, check) << "vector_reduce_cpu failed";

    check = vector_reduce(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "vector_reduce failed";

    check = vector_reduce_simd(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "vector_reduce_simd failed";

    check = va_reduce(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "va_reduce failed";

    check = va_reduce_simd(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "va_reduce_simd() failed" ;

    check = vector_reduce_cpu(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "vector_reduce_cpu() failed";

    check = vector_reduce_simd_std(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "vector_reduce_simd_std() failed";

    VectorThreading<T> threading(vector_reduce);
    threading.start();
    check = threading.reduce(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "VectorThreading failed " << data.size() ;

    VectorThreadStride<T> threading2;
    threading2.start();
    check = threading2.reduce(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "VectorThreadStride failed " << data.size() ;

#if defined(__ARM_FEATURE_SVE)
    check = sve_reduce(data.data(), data.size(), static_cast<T>(0));
    EXPECT_EQ(correct, check) << "sve_reduce failed";
#endif

}

template<typename T>
void TrivialTest()
{
    vector_aligned64_t<T> data;
    size_t n = (VECTOR_SIZE_IN_BITS/(sizeof(T)*8))*64;
    TrivalTestInner<T>(n+65);
    TrivalTestInner<T>(n+129);
    TrivalTestInner<T>(n+33);
    TrivalTestInner<T>(n+17);
    TrivalTestInner<T>(511);
    TrivalTestInner<T>(255);
    TrivalTestInner<T>(127);
    TrivalTestInner<T>(63);
    TrivalTestInner<T>(31);
    TrivalTestInner<T>(15);
    TrivalTestInner<T>(7);
}

TEST(VectorReduceTest, TrivialDouble) {
    TrivialTest<double>();
}

TEST(VectorReduceTest, TrivialFloat) {
    TrivialTest<float>();
}

TEST(VectorReduceTest, TrivialInt64) {
    TrivialTest<int64_t>();
}

TEST(VectorReduceTest, TrivialInt32) {
    TrivialTest<int32_t>();
}

TEST(Threading, Double)
{
    vector_aligned64_t<double> data ;
    CreateTrivialData(data, 40960);
    auto correct = std::reduce(data.begin(), data.end(), static_cast<double>(0));

    VectorThreading <double> threading(vector_reduce_double);
    threading.start();

    for ( int i = 0; i < 10000 ; i++ ) {
        auto check = threading.reduce(data.data(), data.size(), static_cast<double>(0));
        EXPECT_EQ(correct, check) << "VectorThreading failed";
    }
}

TEST(StrideThreading, Double)
{
    vector_aligned64_t<double> data ;
    CreateTrivialData(data, 40960);
    auto correct = std::reduce(data.begin(), data.end(), static_cast<double>(0));
    VectorThreadStride<double> threads;

    threads.start();
    auto check = threads.reduce(data.data(), data.size(), static_cast<double>(0));
    EXPECT_EQ(correct, check) << "VectorStrideThreading failed";

}

TEST(StrideThreading, ThreadIssue)
{
    vector_aligned64_t<double> data ;
    CreateTrivialData(data, 7);
    auto correct = std::reduce(data.begin(), data.end(), static_cast<double>(0));
    VectorThreadStride<double> threads;

    threads.start();
    auto check = threads.reduce(data.data(), data.size(), static_cast<double>(0));
    EXPECT_EQ(correct, check) << "VectorStrideThreading failed";

}


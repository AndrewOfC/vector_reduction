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
// Created by parallels on 10/29/26.
//

#include <fstream>
#include <iostream>
#include <boost/timer/timer.hpp>
#include <iomanip>
#include <random>
#include <execution>
#include <boost/range/numeric.hpp>
#include <boost/program_options.hpp>
#include <boost/json.hpp>
#include <sys/mman.h>
#include "redux.hpp"
#include "vectorthreading.hpp"
#include "vector_reduce.h"
#include "vector_thread_stride.hpp"


using namespace std;
using boost::timer::cpu_timer;

template<typename T>
bool almostEqualAbsolute(T a, T b, T tolerance = (T)5e-7) {
    return std::fabs(a - b) <= tolerance;
}

template<typename T>
void filldata(vector_aligned64_t<T>& data, size_t size, bool simple)
{
    data.resize(size);
    if (!simple)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(-1000, 1000);
        for (size_t i = 0; i < data.size(); i++)
        {
            data[i] = (T)(dist(gen));
        }
    }
    else
    {
        for (size_t i = 0; i < data.size(); i++)
        {
            data[i] = i;
        }
    }
}

bool isGitHubActions() {
    const char* env = std::getenv("GITHUB_ACTIONS");    return env != nullptr && std::strcmp(env, "true") == 0;
}
template<typename T>
using reduce_func_t = std::function<T(const T*, size_t, T)>;

template<typename T>
class BenchRunner {
public:
    BenchRunner(const vector_aligned64_t<T>& data, int iterations, double simple_elapsed, size_t count, int precision = 3) ;
    void run(reduce_func_t<T> func, const std::string& label, double *speedup) ;
    void run(T (*func)(const T *, size_t, T), const std::string& label, double *speedup) ;
private:
    const vector_aligned64_t<T>& data_;
    T correct_ ;
    int iterations_;
    double simple_elapsed_;
    size_t count_;
    int precision_;
};

template<typename T>
BenchRunner<T>::BenchRunner(const vector_aligned64_t<T>& data, int iterations, double simple_elapsed, size_t count, int precision)
    : data_(data), iterations_(iterations), simple_elapsed_(simple_elapsed), count_(count), precision_(precision)
{
    correct_ = std::reduce(data_.begin(), data_.end(), static_cast<T>(0));
}

template<typename T>
void BenchRunner<T>::run(reduce_func_t<T> func, const std::string& label, double *speedup)
{
    cpu_timer timer;
    T result = 0;
    for (int i = 0; i < iterations_; ++i)
    {
        result = func(data_.data(), count_, 0.0);
    }
    timer.stop();
    auto elapsed = timer.elapsed().user;
    *speedup = simple_elapsed_ / elapsed;
    auto correct = std::reduce(data_.begin(), data_.end(), static_cast<T>(0));
    auto deviation = (fabs(result - correct) * 100) / correct;
    cout << setw(25) << label << " speedup: " << std::fixed << std::setprecision(3) << *speedup << "  Deviation: " << deviation << "%" << endl;
}

template<typename T>
void BenchRunner<T>::run(T (*func)(const T *, size_t, T), const std::string& label, double *speedup)
{
    auto f = [func](const T* data, size_t count, T initial) -> T {
        return func(data, count, initial);
    };
    run(f, label, speedup);
}

template<typename T>
bool BenchmarkRun(size_t count, size_t iterations, double runTime, BenchmarkRecord& record, int thread_count,
    bool threads_only /*=false*/, bool doThreads /* = false */ , bool simple /*= false*/)
{
    ostringstream default_stream ;
    vector_aligned64_t<T> data ;
    filldata(data, count, simple);
    const auto correct = std::reduce(data.begin(), data.end(), static_cast<T>(0));
    mlock(data.data(), data.size() * sizeof(T)); // prevent paging to disk for performance testing
    record.type_name = typeid(T).name();
    record.sample_count = count;
    record.iterations = iterations;
    size_t total_iterations = 0;

    cout << "##" << endl;
    cout << "## Performance run for type: " << typeid(T).name() << ", count: " << count << ", iterations: " << iterations ;
    cout << " threads=" << thread_count << endl;
    cout << "##" << endl;

    string formatt = "%u" ;
    T result = 0, initial=0.0 ;
    boost::timer::nanosecond_type simple_elapsed ;
    cpu_timer timer ;
    if ( runTime > 0.0 )
    {
        while ( timer.elapsed().user < runTime * 1e9 )
        {
            for (size_t i = 0; i < iterations; ++i)
            {
                result = vector_reduce_simple(data.data(), count, initial);
            }
            total_iterations += iterations ;
        }
        timer.stop();
        simple_elapsed = timer.elapsed().user ;
        auto deviation_percent = (fabs(result - correct)*100) / correct ;
        cout << "Total iterations: " << total_iterations ;
        cout << "  Deviation: " << deviation_percent << "%" << endl;
    }
    else {
       for (unsigned int i = 0; i < iterations; ++i)
        {
            result = vector_reduce_simple(data.data(), count, initial);
            //correct = boost::accumulate(data, initial);
        }
        simple_elapsed = timer.elapsed().user;
    }
    iterations = total_iterations;

    BenchRunner<T> runner(data, iterations, simple_elapsed, count);
    if ( ! threads_only )
    {
        /*
         * vector_reduce_simple
         */
        cout << "simple Result: " << result << "  " << timer.format(5, formatt) << endl;


        /*
         * std::reduce
         */
        auto f = [&](const T* data, size_t count, T initial) -> T {
            return std::reduce(data, data + count, initial);
        };
        runner.run(f, "std::reduce", &record.std_reduce_speedup);

        /*
         * vector_reduce
         */
        runner.run(vector_reduce, "intrinsic", &record.intrinsic_speedup);

        /*
         * vector_reduce_simd
         */
        runner.run(vector_reduce_simd, "vector_reduce_simd", &record.std_simd_speedup);

        /*
         * vector_reduce_simple_simd
         */
        runner.run(vector_reduce_simple_simd, "vector_reduce_simple_simd", &record.std_simple_simd_speedup);

        /*
         * va_reduce
         */
        runner.run(va_reduce, "va_reduce", &record.std_vararg_speedup);

        /*
         * va_reduce_simd
         */
        runner.run(va_reduce_simd, "va_reduce_simd", &record.std_vararg_speedup_simd);

        /*
         * cpu_reduce
         */
        runner.run(vector_reduce_cpu, "cpu_reduce", &record.cpu_speedup);

        /*
         * simd_std_speedup
         */
        runner.run(vector_reduce_simd_std, "vector_reduce_simd_std", &record.simd_std_speedup);
    } // !threads_only

    /*
     * threading
     */

    if ( ! isGitHubActions() && doThreads ) { // for some reason, GitHub Actions doesn't like threading, even on a selfhosted runner, so we skip it there
        /*
         * Threading
         */
        VectorThreading<T> threading(vector_reduce_simd, thread_count);
        threading.start();
        auto f2 = [&threading](const T* data, size_t count, T initial) -> T {
            //return std::reduce(std::execution::par, data, data + count, initial);
            return threading.reduce(data, count, initial);
        };
        runner.run(f2, "threading", &record.threaded_speedup);

        /*
         * Threads with stride
         */
        VectorThreadStride<T> threading2 ;
        threading2.start();
        auto f3 = [&threading2](const T* data, size_t count, T initial) -> T {
           return threading2.reduce(data, count, initial);
        } ;
        runner.run(f3, "strided threading", &record.thread_stride_speedup);
    }

#ifdef __ARM_FEATURE_SVE
    /*
     * sve_reduce
     */
    runner.run(sve_reduce, "sve_reduce", &record.sve_speedup);
#endif
    return true ;
}

template bool BenchmarkRun<double>(size_t count, size_t iterations, double runTime, BenchmarkRecord&, int, bool, bool, bool simple /*= false*/) ;
template bool BenchmarkRun<float>(size_t count, size_t iterations, double runTime, BenchmarkRecord&, int, bool, bool, bool simple /*= false*/) ;
template bool BenchmarkRun<int64_t>(size_t count, size_t iterations, double runTime, BenchmarkRecord&, int, bool, bool, bool simple /*= false*/) ;
template bool BenchmarkRun<int32_t>(size_t count, size_t iterations, double runTime, BenchmarkRecord&, int, bool, bool, bool simple /*= false*/) ;
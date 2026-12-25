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

#include "threadcore.hpp"

#ifndef NDEBUG
#include <iostream>
#endif

#include <cassert>

threadcore::threadcore(int num_threads_)
: num_threads(num_threads_ == -1 ? std::thread::hardware_concurrency() : num_threads_), threads(nullptr), busies(0)
{

}

threadcore::~threadcore()
{
    stop() ;
    delete [] threads ;
}

void threadcore::start()
{
    if ( threads != nullptr )
    {
#ifndef NDEBUG
        std::cerr << __PRETTY_FUNCTION__ << " Threads already started" << std::endl;
#endif
        return ;
    }
    threads = new std::thread[num_threads];
    {
        auto lock = get_lock();
        busies = num_threads ;
        for (int i = 0; i < num_threads; ++i) {
            threads[i] = std::thread(&threadcore::threadFunction, this, i);
        }
        while (busies > 0) {
            ready_cv.wait(lock);
        }
    }
}

void threadcore::stop()
{
    lock_t lock(busy_mutex);
    stop_ = true;
    assert(busies == 0) ;
    busies = num_threads ;
    busy_cv.notify_all();
    while (busies > 0) {
        ready_cv.wait(lock);
    }
    for (int i = 0; i < num_threads; ++i) {
        threads[i].join();
    }
}

bool threadcore::wait_for_work(work_test_t wait_condition)
{
    lock_t lock(busy_mutex);
    busies -= 1 ;
    ready_cv.notify_one(); //TODO test for zero busies here to avoid spurious wake ups
    while ( wait_condition()  ) {
        busy_cv.wait(lock);
        if ( stop_ ) {
            busies -= 1 ;
            ready_cv.notify_one();
            return true ;
        }
    }
    return false ;
}

void threadcore::wait_for_done( std::unique_lock<std::mutex>&lock)
{
    while (busies > 0) {
        ready_cv.wait(lock);
    }
}


void threadcore::launch()
{
    busies = num_threads ;
    busy_cv.notify_all();
}

void threadcore::set_affinity(int index)
{
#ifdef __linux__
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(index, &cpuset);

    pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
#else
#error "not implemented for this OS"
#endif

}

void threadcore::threadFunction(threadcore* core, int index)
{
    core->run(index);
}

//
// Created by andrew on 12/10/26.
//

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

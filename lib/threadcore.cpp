//
// Created by andrew on 12/10/26.
//

#include "threadcore.hpp"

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
    delete [] threads ;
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
    std::unique_lock<std::mutex> lock(busy_mutex);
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
    std::unique_lock<std::mutex> lock(busy_mutex);
    busies -= 1 ;
    ready_cv.notify_one();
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

void threadcore::threadFunction(threadcore* core, int index)
{
    core->run(index);
}
//
// Created by andrew on 12/10/26.
//

#pragma once
#ifndef REDUX_THREADCORE_HPP
#define REDUX_THREADCORE_HPP
#include <condition_variable>
#include <functional>
#include <mutex>


class threadcore {
public:
    threadcore(int num_threads_ = -1) ;
    virtual ~threadcore() ;
    void start() ;
    void stop() ;

    bool wait_for_work(std::function<bool()> wait_condition);

protected:
    int const num_threads;
    using work_test_t = std::function<bool(void)> ;
    using lock_t = std::unique_lock<std::mutex> ;
    lock_t get_lock() { return lock_t(busy_mutex); }
    /**
     * wait for work on a batch to be done or all threads to be ready at start
     * @param lock
     */
    void wait_for_done(lock_t &lock);
    /**
     * launch a batch of work
     */
    void launch() ;
    /**
     * method to invoke to have thread associated with a specific core.
     * Invoke from your overriden run() method
     * @param index
     */
    void set_affinity(int index) ;

private:
    static void threadFunction(threadcore* core, int index) ;

    /**
     * Override to implement specific thread work
     * @param index
     */
    virtual void run(int index) = 0;
    std::thread* threads = nullptr;
    int busies = 0;
    bool stop_ = false;
    std::mutex busy_mutex;
    std::condition_variable busy_cv, ready_cv ;
};


#endif //REDUX_THREADCORE_HPP

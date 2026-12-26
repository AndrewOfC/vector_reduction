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

#pragma once
#ifndef REDUX_THREADCORE_HPP
#define REDUX_THREADCORE_HPP
#include <condition_variable>
#include <functional>
#include <mutex>
#include <vector>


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
    void launch(int n_threads) ;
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
    std::vector<std::thread> threads;
    int busies = 0;
    bool stop_ = false;
    std::mutex busy_mutex;
    std::condition_variable busy_cv, ready_cv ;
};


#endif //REDUX_THREADCORE_HPP

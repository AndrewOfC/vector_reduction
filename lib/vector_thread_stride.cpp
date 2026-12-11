//
// Created by andrew on 12/10/26.
//

#include "vector_thread_stride.hpp"

template<typename T>
T VectorThreadStride<T>::reduce(const T* data_, size_t len, T initial)
{
    auto remainder = len % this->num_threads;
    {
        std::unique_lock<std::mutex> lock(this->busy_mutex);
        lengths_per_thread = len / this->num_threads;
        this->busies = this->num_threads;
        this->data = data_;
        this->busy_cv.notify_all();
        while (this->busies > 0) {
            this->ready_cv.wait(lock);
        }
    }
}

template<typename T>
void VectorThreadStride<T>::run(int lane)
{
    for( ;; ) {
        std::unique_lock<std::mutex> lock(this->busy_mutex);
        this->ready_cv.notify_one();
        while ( lengths_per_thread == 0 ) {
            this->busy_cv.wait(lock);
            if ( this->stop_ ) {
                this->busies -= 1 ;
                this->ready_cv.notify_one();
                return ;
            }
            // the work
            T result_ = 0 ;
            auto index = lane;
            for( int i = 0; i < lengths_per_thread; i++ ) {
               result_ += this->data_[index];
                index += this->num_threads;
            }

        } // while
    } // for
}
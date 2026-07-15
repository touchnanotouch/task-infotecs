#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>


template <typename T>
class MessageQueue {
    private:
        std::queue<T> _queue;
        std::mutex _mutex;
        std::condition_variable _cv;

    public:
        void push(T value) {
            std::lock_guard<std::mutex> lock(_mutex);

            _queue.push(std::move(value));

            _cv.notify_one();
        }


        T pop() {
            std::unique_lock<std::mutex> lock(_mutex);

            _cv.wait(lock, [this] { return !_queue.empty(); });

            T value = std::move(_queue.front());

            _queue.pop();

            return value;
        }


        bool is_empty() {
            std::lock_guard<std::mutex> lock(_mutex);

            return _queue.empty();
        }


        void clear() {
            std::lock_guard<std::mutex> lock(_mutex);

            while (!_queue.empty()) {
                _queue.pop();
            }
        }
};

#endif

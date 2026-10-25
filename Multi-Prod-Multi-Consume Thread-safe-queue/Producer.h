#include <mutex>

std::queue<int> queue;


#pragma once
class BoundedQueue {
public:
	bool push(T item);
	bool try_push(T item);
	bool lock_guard;


};

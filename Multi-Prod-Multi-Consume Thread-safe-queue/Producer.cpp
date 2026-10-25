#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include "Producer.h"

std::queue<int> queue;
std::mutex mtx;

template <typename T>

class BoundedQueue {

public:
	bool push(T item) {
		int top;
		int len = std::strlen(item);
		int stack[len];
		if (top == len) {
			cout << "\Stack Overflow!!  No more insertions!!!";
		}
		else
		{
			cout << "\nEnter the item that you want to insert: ";
			cin >> item;
			top = top + 1;
			stack[top] = item;
			cout << "\nItem inserted in the stack.";
		}
	}

	void pop(T item)
	{
		if (top == -1) {
			cout << "\nStack underflow!!  No more deletions"
		}

		else {
			item = stack[top];
			top = top - 1;
			cout << "\nDeleted item: " << item << "\n";
		}
	}

	void peek() {
		if (top == -1)
		{
			return;
		}

		else {
			stack[top];
		}
	}
	void lock_guard<std::mutex> lock() {
		mtx.lock();
	}

	void unlock_guard<std::mutex> unlock() {
		mtx.unlock();
	}
};

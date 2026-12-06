#include <iostream>
#include <cassert>
#include "BoundedQueue.h"
#include <mutex>
#include <thread>
#include <vector>
#include <atomic>

int main() {
	BoundedQueue<int> q(100);
	assert(q.push(1));
	assert(q.push(20));
//	assert(!q.push(30));            // full

	int v = 0;
	assert(q.pop(v));
	assert(v == 1);
	assert(q.pop(v));
	assert(v == 20);
	assert(!q.pop(v));

	constexpr int P = 2, C = 2, N = 1000;
	constexpr int TOTAL = P * N;

	std::atomic<int> consumed{ 0 };
	std::vector<std::vector<int>> results(C);

	std::vector<std::thread> threads;

	int counter = 0;
	std::mutex mtx;


	for (int p = 0; p < P; ++p) {
		threads.emplace_back([&q, p] {
			for (int i = 0; i < N; ++i) {
				int value = p * N + i;
				while (!q.push(value)) {
					std::this_thread::yield();
				}
			}
			});
	}

	for (int c = 0; c < C; ++c) {
		threads.emplace_back([&q, &consumed, &results, c] {
			int v = 0;
			while (consumed.load() < TOTAL) {
				if (q.pop(v)) {
					results[c].push_back(v);
					++consumed;
				}
				else {
					std::this_thread::yield();
				}
			}
			});
	}

	for (auto& t : threads) t.join();
/*	auto work = [&] { for (int i = 0; i < 1000000; ++i) {
		//std::lock_guard<std::mutex> lock(mtx);
		++counter;
	} };

	std::thread producerOne([&q]{
	for (int i = 0; i < N; ++i){
		while(!q.push(i)) std::this_thread::yield();
	}
	});

	std::thread producerTwo([&q]{
		for (int i = 0; i < N; ++i){
			while(!q.push(N+i)) std::this_thread::yield();
		}
	});

	std::thread consumerOne([&]{
		int v = 0;
		while (consumed < 2*N){
		if (q.pop(v)){resultsOne.push_back(v); ++consumed;}

		else {std::this_thread::yield();}
	});

		std::thread consumerTwo([&]{
		int v = 0;
		while (consumed < 2*N){
		if (q.pop(v)){resultsTwo.push_back(v); ++consumed;}

		else {std::this_thread::yield();}
	});


	std::thread producer([&q] {
		for (int i = 0; i < N; ++i) {
			while (!q.push(i)) {
				std::this_thread::yield();
			}
		}
		
		});

	std::thread consumer([&q] {
		int expected = 0;
		int v;

		while (expected != N) {
			if (q.pop(v))
				if (v == expected) {
					expected++;
				}
				else {
					std::this_thread::yield();
				}
		}
		});

	std::thread a(work), b(work);
	a.join(); b.join();
	std::cout << counter;

	producer.join();
	consumer.join();*/
}
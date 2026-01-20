#include <thread>
#include "Threads.h"
#include <chrono>

void I_Love_Threads()
{
	std::cout << "I Love Threads" << std::endl;
}

void call_I_Love_Threads()
{
	std::thread t1(I_Love_Threads);
	t1.join();
}

void getPrimes(const int begin, const int end, std::vector<int>& primes)
{
	primes.resize(0);
	bool prime = true;
	for (int i = begin; i <= end; i++)
	{
		for (int j = 2; j < i; j++)
		{
			if (j % i == 0)
			{
				prime = false;
			}
		}
		if (i >= 2 && prime)
		{
			primes.resize(primes.size() + 1);
			primes[primes.size() - 1] = i;
		}
		prime = true;
	}
}

void printVector(const std::vector<int> primes)
{
	for (int i = 0; i < primes.size(); i++)
	{
		std::cout << primes[i] << std::endl;
	}
}

std::vector<int> callGetPrimes(int begin, int end)
{
	std::vector<int> primeList;
	std::thread t1(getPrimes, begin, end, std::ref(primeList));
	auto start = std::chrono::steady_clock::now();

	t1.join();

	auto finish = std::chrono::steady_clock::now();

	std::chrono::duration<double, std::milli> duration = finish - start;
	std::cout << "The Thread was running for" << duration.count() << "seconds" << std::endl;

	return primeList;
}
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
			if (i % j == 0)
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
	std::cout << "The Thread was running for" << duration.count() << "milliseconds" << std::endl;

	return primeList;
}

void writePrimesToFile(const int begin, const int end, std::ofstream& file)
{
	std::vector<int> v1 = callGetPrimes(begin, end);
	for (int i = 0; i < v1.size(); i++)
	{
		file << v1[i] << std::endl;
	}
}

void callWritePrimesMultipleThreads(int begin, const int end, const std::string filePath, const int N)
{
	int add = (end - begin) / N;
	std::ofstream file;
	file.open(filePath);
	if (!file.is_open())
	{
		std::cout << "file can't be opened" << std::endl;
		return;
	}
	for (int i = 0; i < N; i++)
	{
		if (i == N - 1)
		{
			std::thread t1(writePrimesToFile, begin, end, std::ref(file));
			t1.join();
		}
		else
		{
			std::thread t1(writePrimesToFile, begin, begin + add, std::ref(file));
			t1.join();
		}
		begin += add;
	}
}
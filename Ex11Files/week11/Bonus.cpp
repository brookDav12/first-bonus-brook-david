#include "Bonus.h"

void colorful(int num)
{
	HANDLE con = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(con, num);
	for (int i = 0; i < 10; i++)
	{
		std::cout << "Color" << std::endl;
	}
}

void full()
{
	for (int num = 1; num <= 15; num++)
	{
		std::thread t(colorful, num);
		t.join();
	}
}

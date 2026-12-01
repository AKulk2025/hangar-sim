#include <iostream>
#include "simulator.hpp"
#include <random>

int main()
{
    std::mt19937 rng(42);
    std::cout << "load" << "," << "wait" << "\n";
    for (int i = 2; i < 19; i++)
    {
        double wait;
        double total_wait = 0.0;
        double load = i * 0.05;
        for (int j = 1; j <= 5; j++)
        {
            total_wait += simulate(load, 1.0, 1, 1000000, j);
        }
        wait = total_wait / 5;
        std::cout << load << "," << wait << "\n";
    }
}

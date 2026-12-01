#include <iostream>
#include "simulator.hpp"
#include <vector>

const int NUM_LOADS = 18;
const int NUM_SEEDS = 5;
const double SERVICE_RATE = 1.0;
const int NUM_BAYS = 1;

int main()
{

    std::vector<double> results(NUM_LOADS * NUM_SEEDS);
    std::cout << "load" << "," << "wait" << "\n";
    for (int i = 2; i <= 19; i++)
    {
        double wait;
        double total_wait = 0.0;
        double arrival_rate = i * 0.05;
        int num_bays = 1;
        for (int j = 1; j <= NUM_SEEDS; j++)
        {
            total_wait += simulate(arrival_rate, SERVICE_RATE, NUM_BAYS, 1000000, j);
        }
        wait = total_wait / NUM_SEEDS;
        double load = arrival_rate / (NUM_BAYS * SERVICE_RATE);
        std::cout << load << "," << wait << "\n";
    }
}

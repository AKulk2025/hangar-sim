#include <random>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include "simulator.hpp"

int main()
{

    std::cout << "avg wait time for one hangar: " << simulate(0.8, 1.0, 1, 1000000, 42) << "\n";
    std::cout << "avg wait time for two hangars: " << simulate(1.6, 1.0, 2, 1000000, 42) << "\n";
    std::cout << "avg wait time for three hangars: " << simulate(2.4, 1.0, 3, 1000000, 42) << "\n";
}

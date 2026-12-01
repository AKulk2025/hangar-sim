#include <random>
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include "simulator.hpp"

bool check(std::string test_name, double actual, double expected, double tolerance)
{
    double relative_error = std::abs((actual - expected)) / std::abs(expected);
    if (relative_error < tolerance)
    {
        std::cout << std::fixed << test_name << ": " << "[PASS] -> ACTUAL: " << actual << " EXPECTED: " << expected << "\n";
        return true;
    }
    std::cout << std::fixed << test_name << ": " << "[FAIL] -> ACTUAL: " << actual << " EXPECTED: " << expected << "\n";
    return false;
}

int main()
{
    bool all_passed = true;

    all_passed &= check("one hangar", simulate(0.8, 1.0, 1, 1000000, 42), 4.00, 0.03);
    all_passed &= check("two hangars", simulate(1.6, 1.0, 2, 1000000, 42), 1.78, 0.03);
    all_passed &= check("three hangars", simulate(2.4, 1.0, 3, 1000000, 42), 1.08, 0.03);

    return all_passed ? 0 : 1;
}

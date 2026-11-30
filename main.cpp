#include <iostream>
#include <cmath>

const double G = 9.81;
const double PI = 3.14159265358979323846;

int main() { 
    double v0 = 50.0; // initial launch speed
    double angle = 45.0; // initial angle
    double exact_range = v0 * v0 * std::sin(2 * angle * PI /180.0) / G;
    std::cout << "Exact range: " << exact_range << " m\n";
}
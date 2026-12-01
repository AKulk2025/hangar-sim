#include <random>
#include <iostream>
 struct Airplane {
    double arrival_time;
    double repair_duration;

    double departure_time() {
        return arrival_time + repair_duration;
    }
 };

int main() {
    Airplane planeA;
    Airplane planeB;

    planeA.arrival_time = 1.0;
    planeA.repair_duration = 2.0;
    std::cout << "Departure Time: " << planeA.departure_time();

    planeB.arrival_time = 2.0;
    planeB.repair_duration = 1.5;
    std::cout << "Departure Time: " << planeA.departure_time();

}
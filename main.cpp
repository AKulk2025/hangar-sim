#include <random>
#include <iostream>
#include <vector>

struct Airplane
{
    double arrival_time;
    double repair_duration;
    double start_time 0.0;

    double wait_time()
    {
        return start_time - arrival_time;
    }
};

int main()
{

    std::vector<Airplane> planes_list;
    double bay_free_at = 0.0;

    Airplane planeA;
    Airplane planeB;
    Airplane planeC;
    Airplane planeD;

    planeA.arrival_time = 1.0;
    planeA.repair_duration = 2.0;

    planeB.arrival_time = 2.0;
    planeB.repair_duration = 1.5;

    planes_list.push_back(planeA);
    planes_list.push_back(planeB);

    double wait_time_total = 0.0;
    for (std::size_t i = 0; i < planes_list.size(); i++)
    {
        Airplane& curr_plane = planes_list[i];
        if (bay_free_at >= curr_plane.start_time)
        {
            curr_plane.start_time = bay_free_at;
        }
        else
        {
            curr_plane.start_time = curr_plane.arrival_time;
            bay_free_at = curr_plane.start_time;
        }
        wait_time_total += curr_plane.wait_time();
        bay_free_at += curr_plane.repair_duration;
    }

    double avg_wait_time = wait_time_total / planes_list.size();
    std::cout << "Avg Wait Time: " << avg_wait_time << '\n';
}
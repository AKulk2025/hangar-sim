#include <random>
#include <iostream>
#include <vector>
#include <queue>

struct Airplane
{
    double arrival_time;
    double repair_duration;
    double start_time = 0.0;

    double wait_time()
    {
        return start_time - arrival_time;
    }
};

enum class eventType
{
    ARRIVAL,
    FINISH
};

struct Event
{
    double time;
    eventType type;

    bool operator>(const Event& other) const {
        return time > other.time;
    }
};

int main()
{

    std::vector<Airplane> planes_list;
    double bay_free_at = 0.0;

    double prev_arrival = 0.0;

    // initializing events
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventList;
    std::priority_queue<double> waiting_list;

    std::mt19937 rng(42);
    std::exponential_distribution<double> gap(0.8);
    std::exponential_distribution<double> gap2(1.0);
    for (int i = 0; i < 1000000; i++)
    {
        Airplane curr_plane;
        double curr_gap = gap(rng);
        curr_plane.arrival_time = prev_arrival + curr_gap;
        curr_plane.repair_duration = gap2(rng);
        planes_list.push_back(curr_plane);
        prev_arrival += curr_gap;

        eventList.push({curr_plane.arrival_time, eventType::ARRIVAL});
        eventList.push({curr_plane.repair_duration + curr_plane.arrival_time, eventType::FINISH});
    }

    double wait_time_total = 0.0;
    for (std::size_t i = 0; i < planes_list.size(); i++)
    {
        Airplane &curr_plane = planes_list[i];
        if (bay_free_at >= curr_plane.arrival_time)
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
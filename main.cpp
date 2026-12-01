#include <random>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int N = 1000000;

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

    bool operator>(const Event &other) const
    {
        return time > other.time;
    }
};

int main()
{
    double sim_time = 0.0;
    bool bay_busy = false;
    int arrived = 0;
    int served = 0;
    double total_wait = 0.0;

    std::queue<double> waiting;
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventList;

    std::mt19937 rng(42);
    std::exponential_distribution<double> gap(0.8);
    std::exponential_distribution<double> gap2(1.0);

    eventList.push({gap(rng), eventType::ARRIVAL});

    while (served < N)
    {
        eventList.pop();
        Event curr_event = eventList.top();
        sim_time = curr_event.time;

        if (curr_event.type == eventType::ARRIVAL)
        {

            if (!bay_busy)
            {
                bay_busy = true;
                eventList.push(sim_time + gap2(rng), eventType::FINISH);
            }

            std::cout << "arrival: " << sim_time << "\n";
            arrived++;

            if (arrived < N)
            {
                eventList.push({sim_time + gap(rng), eventType::ARRIVAL});
            }
        }

        else
        {
            std::cout << "departure: " << sim_time << "\n";
            served++;
        }
    }
}

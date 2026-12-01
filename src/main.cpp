#include <random>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int NUM_AIRCRAFT = 1000000;
const double ARRIVAL_RATE = 1.6;
const double SERVICE_RATE = 1.0;
const int NUM_BAYS = 2;

enum class EventType
{
    ARRIVAL,
    FINISH
};


// Event construction
struct Event
{
    double time;
    EventType type;

    bool operator>(const Event &other) const
    {
        return time > other.time;
    }
};

int main()
{
    double sim_time = 0.0;
    int bay_busy = 0;
    int arrived = 0;
    int served = 0;
    double total_wait = 0.0;

    // Waiting list (for arrivals that haven't gotten serviced yet)
    std::queue<double> waiting;

    // Queue to track all arrivals and leaves
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventList;

    std::mt19937 rng(42);
    std::exponential_distribution<double> gap(ARRIVAL_RATE);
    std::exponential_distribution<double> gap2(SERVICE_RATE);

    eventList.push({gap(rng), EventType::ARRIVAL});


    // Simulation
    while (served < NUM_AIRCRAFT)
    {
        Event curr_event = eventList.top();
        eventList.pop();
        sim_time = curr_event.time;

        if (curr_event.type == EventType::ARRIVAL)
        {

            if (bay_busy < NUM_BAYS)
            {
                bay_busy++;
                eventList.push({sim_time + gap2(rng), EventType::FINISH});
            }
            else {
                waiting.push(sim_time);
            }

            arrived++;

            if (arrived < NUM_AIRCRAFT)
            {
                eventList.push({sim_time + gap(rng), EventType::ARRIVAL});
            }
        }

        else
        {
            served++;
            if(!waiting.empty()) {
                double arrived_at = waiting.front(); waiting.pop();
                total_wait += sim_time - arrived_at;
                eventList.push({sim_time + gap2(rng), EventType::FINISH});
            }
            else {
                bay_busy-=1;
            }
            // std::cout << "departure: " << sim_time << "\n";
        }
    }

    double avg_wait_time = total_wait / NUM_AIRCRAFT;
    std::cout << "avg wait time: " << avg_wait_time << "\n";

}

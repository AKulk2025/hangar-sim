#include <queue>
#include <random>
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

double simulate(double arrival_rate, double service_rate, int num_bays, int num_aircraft, unsigned seed)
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
    std::mt19937 rng(seed);
    std::exponential_distribution<double> gap(arrival_rate);
    std::exponential_distribution<double> gap2(service_rate);

    eventList.push({gap(rng), EventType::ARRIVAL});

    // Simulation
    while (served < num_aircraft)
    {
        Event curr_event = eventList.top();
        eventList.pop();
        sim_time = curr_event.time;

        if (curr_event.type == EventType::ARRIVAL)
        {

            if (bay_busy < num_bays)
            {
                bay_busy++;
                eventList.push({sim_time + gap2(rng), EventType::FINISH});
            }
            else
            {
                waiting.push(sim_time);
            }

            arrived++;

            if (arrived < num_aircraft)
            {
                eventList.push({sim_time + gap(rng), EventType::ARRIVAL});
            }
        }

        else
        {
            served++;
            if (!waiting.empty())
            {
                double arrived_at = waiting.front();
                waiting.pop();
                total_wait += sim_time - arrived_at;
                eventList.push({sim_time + gap2(rng), EventType::FINISH});
            }
            else
            {
                bay_busy -= 1;
            }
            // std::cout << "departure: " << sim_time << "\n";
        }
    }

    double avg_wait_time = total_wait / num_aircraft;
    return avg_wait_time;
}
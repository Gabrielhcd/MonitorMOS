#pragma once

#include <chrono>

class CreateTelemetryByPID
{
public:
    int StartRecordingTime();
    int StopRecordingTime();
    int ProgramDuration();

    auto GetStartTime() { return start_time; }
    auto GetStopTime() { return stop_time; }
    auto GetTotalTime() { return total_time; }
    auto GetZeroTime() { return zero_time; }

private:
    std::chrono::steady_clock::time_point start_time;
    std::chrono::steady_clock::time_point stop_time;
    std::chrono::duration<long long, std::ratio<1, 1000000>> total_time;
    std::chrono::steady_clock::time_point zero_time;
};

#include <chrono>
#include "CreateTelemetryByPID.h"

int CreateTelemetryByPID::StartRecordingTime()
{
    start_time = std::chrono::high_resolution_clock::now();
    return 0;
}

int CreateTelemetryByPID::StopRecordingTime()
{
    stop_time = std::chrono::high_resolution_clock::now();
    return 0;
}

int CreateTelemetryByPID::ProgramDuration()
{
    total_time = std::chrono::duration_cast<std::chrono::microseconds>(stop_time - start_time);
    return 0;
}


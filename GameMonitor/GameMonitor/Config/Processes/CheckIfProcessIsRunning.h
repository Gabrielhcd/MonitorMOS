#pragma once

#ifndef MY_HEADER_H
#define MY_HEADER_H

#include <windows.h>
#endif 
class CheckIfProcessIsRunning
{
public:
    //IF running on windows
    int CreateSnapshoot();
    int CheckProcessIsRunningByPID(wchar_t const* PID);

private:
    HANDLE hSnapshot;
};

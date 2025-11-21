#include <Windows.h>
#include <TlHelp32.h>
#include "CheckIfProcessIsRunning.h"

#include <iostream>

int CheckIfProcessIsRunning::CreateSnapshoot()
{
    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE)
    {
        std::cerr << "CreateToolhelp32Snapshot failed" << '\n';
        return 1;
    }
}

int CheckIfProcessIsRunning::CheckProcessIsRunningByPID(wchar_t const* PID)
{
    PROCESSENTRY32 processentry32_w;
    processentry32_w.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hSnapshot, &processentry32_w))
    {
        std::cerr << "Process32First failed" << '\n';
        CloseHandle(hSnapshot);
        return 1;
    }

    do
    {
        if (_wcsicmp(processentry32_w.szExeFile, PID) == 0)
        {
            CloseHandle(hSnapshot);
            return 0;
        }
    } while (Process32Next(hSnapshot, &processentry32_w));

    CloseHandle(hSnapshot);
    return 1;
}

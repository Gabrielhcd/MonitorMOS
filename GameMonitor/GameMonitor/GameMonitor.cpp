#include <iostream>
#include <wbemidl.h>
#include <windows.h>

#include <chrono>
#include <thread>

#pragma comment(lib, "wbemuuid.lib")

#include <string>

#include "Config/DetectOS/OSDetection.h"
#include "Config/DetectOS/OSList.h"
#include "Config/DetectOS/Windows/EventSink.h"
#include "Config/DetectOS/Windows/QuerySink.h"

#include "Config/Processes/CheckIfProcessIsRunning.h"
#include "Recording/CreateTelemetryByPID.h"


void MonitorProgram();
int IsHResultValid(HRESULT hResult, int step,
    IWbemLocator* pWbemLocator = nullptr, IWbemServices* pWbemServices = nullptr,
    IUnsecuredApartment* pUnsecuredApartment = nullptr, EventSink* pEventSink = nullptr,
    IUnknown* pStubUnk = nullptr, IWbemObjectSink* pWbemObjectSink = nullptr);
void TestWMI();

void Background_Task();

int main(int argc, char* argv[])
{
    std::cout <<"Main thread started." <<'\n';
    
    std::thread background_thread(Background_Task);

    background_thread.join();
    std::cout <<"Main thread: Background task joined." <<'\n';
    return 0;
}

void MonitorProgram()
{
    std::string input_line;
    int one = 1;
    const EOS_List runningOS = OSDetection::GetOSName();
    if (runningOS == EOS_List::Windows32 || runningOS == EOS_List::Windows64)
    {
        CheckIfProcessIsRunning check_if_process_is_running;
        CreateTelemetryByPID create_telemetry_by_pid;
        while (true)
        {
            if (check_if_process_is_running.CheckProcessIsRunningByPID(L"notepad.exe") == 0)
            {
                create_telemetry_by_pid.StartRecordingTime();
                std::cout << "Notepad started" << '/n';
            }
            if (create_telemetry_by_pid.GetStartTime() == create_telemetry_by_pid.GetZeroTime()
                && check_if_process_is_running.CheckProcessIsRunningByPID(L"notepad.exe") != 0)
            {
                create_telemetry_by_pid.StopRecordingTime();
                std::cout << "Notepad stopped" << '/n';
            }
            std::cout << one++;
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            std::getline(std::cin, input_line);
            if (input_line.empty())
            {
                break;
            }
        }
    }
}

void Background_Task()
{
    std::cout <<"Background task started." <<'\n';
    TestWMI();
}

void TestWMI()
{
    HRESULT hResult;

    //Step 1 - Initialize COM--------------------------------------------------------------------------------
    hResult = CoInitializeEx(0, COINIT_MULTITHREADED);
    

    IsHResultValid(hResult, 1);
    std::cout << "One done.." <<'\n';

    //Step 2 - Set general COM security levels----------------------------------------------------------------
    hResult = CoInitializeSecurity(
    NULL,                        // Security descriptor    
    -1,                          // COM negotiates authentication service
    NULL,                        // Authentication services
    NULL,                        // Reserved
    RPC_C_AUTHN_LEVEL_DEFAULT,   // Default authentication level for proxies
    RPC_C_IMP_LEVEL_IMPERSONATE, // Default Impersonation level for proxies
    NULL,                        // Authentication info
    EOAC_NONE,                   // Additional capabilities of the client or server
    NULL);             // Reserved)

    IsHResultValid(hResult, 2);
    std::cout << "two done.." <<'\n';

    //Step 3 - Obtain the initial locator to WMI----------------------------------------------------------------
    IWbemLocator* pWbemLocator = nullptr;
    IUnsecuredApartment* pUnsecuredApartment = nullptr;
    
    hResult = CoCreateInstance(
        CLSID_WbemLocator,
        0,
        CLSCTX_LOCAL_SERVER,
        IID_IWbemLocator,
        reinterpret_cast<LPVOID*>(&pWbemLocator));

    IsHResultValid(hResult, 3);
    std::cout << "three done.." <<'\n';

    //Step 4 - Connect to WMI through the IWbemLocator::ConnectServer method------------------------------------
    IWbemServices* pWbemServices = nullptr;
    
    hResult = pWbemLocator->ConnectServer(
        BSTR(L"root\\default"),  //namespace
        NULL,                    // User name 
        NULL,                    // User password
        NULL,                    // Locale 
        NULL,                    // Security flags
        0,                       // Authority 
        0,                       // Context object 
        &pWbemServices);         // IWbemServices proxy

    IsHResultValid(hResult, 4);
    std::cout << "four done.." <<'\n';
    
    //Step 5 - Set security levels on the proxy-----------------------------------------------------------------
    hResult = CoSetProxyBlanket(
        pWbemServices,               // Indicates the proxy to set
        RPC_C_AUTHN_WINNT,           // RPC_C_AUTHN_xxx
        RPC_C_AUTHZ_NONE,            // RPC_C_AUTHZ_xxx
        NULL,                        // Server principal name
        RPC_C_AUTHN_LEVEL_CALL,      // RPC_C_AUTHN_LEVEL_xxx
        RPC_C_IMP_LEVEL_IMPERSONATE, // RPC_C_IMP_LEVEL_xxx
        NULL,                        // client identity
        EOAC_NONE                    // proxy capabilities 
       );

    IsHResultValid(hResult, 5);
    std::cout << "five done.." <<'\n';

    // Step 6: --------------------------------------------------
    // Use the IWbemServices pointer to make requests of WMI ----

    // For example, get the name of the operating system.
    // The IWbemService::ExecQueryAsync method will call
    // the QuerySink::Indicate method when it receives a result
    // and the QuerySink::Indicate method will display the OS name
    /*QuerySink* pResponseSink = new QuerySink();
    pResponseSink->AddRef();
    hResult = pWbemServices->ExecQueryAsync(
        bstr_t("WQL"),
        bstr_t("SELECT * FROM Win32_OperatingSystem"),
        WBEM_FLAG_BIDIRECTIONAL,
        NULL,
        pResponseSink);*/

   
    // Step 6: -------------------------------------------------
    // Receive event notifications -----------------------------

    // Use an unsecured apartment for security
    //IUnsecuredApartment* pUnsecuredApartment = nullptr;

    /*
     *Unused code(?)
     *
     *hResult = CoCreateInstance(
        CLSID_UnsecuredApartment,
        NULL,
        CLSCTX_LOCAL_SERVER,
        IID_IUnsecuredApartment,
        reinterpret_cast<void**>(&pUnsecuredApartment));

    hResult = CoCreateInstance(
        CLSID_WbemLocator,
        0,
        CLSCTX_LOCAL_SERVER,
        IID_IWbemLocator,
        reinterpret_cast<LPVOID*>(&pWbemLocator));
    */

    EventSink* pEventSink = new EventSink;
    pEventSink->AddRef();

    IUnknown* pStubUnk = nullptr;
    pUnsecuredApartment->CreateObjectStub(pEventSink, &pStubUnk);

    IWbemObjectSink* pWbemObjectSink = nullptr;
    pStubUnk->QueryInterface(
        IID_IWbemObjectSink,
        reinterpret_cast<void**>(&pWbemObjectSink));

    BSTR QueryLanguage = SysAllocString(L"WQL");
    BSTR Query = SysAllocString(L"SELECT * FROM __InstanceCreationEvent WITHIN 1 WHERE TargetInstance ISA 'Win32_Process'");

    // The ExecNotificationQueryAsync method will call
    // The EventQuery::Indicate method when an event occurs
    hResult = pWbemServices->ExecNotificationQueryAsync(
        _bstr_t(QueryLanguage),
        _bstr_t(Query),
        WBEM_FLAG_SEND_STATUS,
        NULL,
        pWbemObjectSink
        );

    IsHResultValid(hResult, 6, pWbemLocator, pWbemServices, pUnsecuredApartment, pEventSink, pStubUnk, pWbemObjectSink);
    
    //Wait for event
    Sleep(1000);
    hResult = pWbemServices->CancelAsyncCall(pWbemObjectSink);

    //Keep the service alive to receive notifications
    std::cout << "Kepping it alive.." <<'\n';
    std::string line;
    std::getline(std::cin, line);
    
    //Locator and services cleanUp
    pWbemLocator->Release();
    pWbemServices->Release();

    //Request CleanUp
    //pResponseSink->Release();

    
    //Event cleanup
    pUnsecuredApartment->Release();
    pEventSink->Release();
    pStubUnk->Release();
    pWbemObjectSink->Release();
    CoUninitialize();
    
}

int IsHResultValid(HRESULT hResult, int step,IWbemLocator* pWbemLocator, IWbemServices* pWbemServices,
    IUnsecuredApartment* pUnsecuredApartment, EventSink* pEventSink,IUnknown* pStubUnk, IWbemObjectSink* pWbemObjectSink)
{
    if (FAILED(hResult))
    {
        switch (step)
        {
            case 1:
                {
                    std::cout<<"Step "<< step << " Failed to initialize COM library Error code = 0x" <<hex << hResult << '\n';
                    return 1;
                }
            case 2:
                {
                    std::cout <<"Step "<< step << " Failed to initialize security Error code = 0x" <<hex << hResult << '\n';
                    CoUninitialize();
                    return 1;
                }
            case 3:
                {
                    std::cout << "Step "<< step <<" Failed to create IWbemLocator object Error code = 0x" <<hex << hResult << '\n';
                    CoUninitialize();
                    return 1;
                }
            case 4:
                {
                    std::cout << "Step "<< step <<" Could not connect Error code = 0x" <<hex << hResult << '\n';
                    pWbemLocator->Release();
                    CoUninitialize();
                    return 1;
                }
            case 5:
                {
                   std::cout << "Step "<< step <<" Could not set proxy blanket Error code = 0x" <<hex << hResult << '\n';
                    pWbemLocator->Release();
                    pWbemServices->Release();
                    CoUninitialize();
                    return 1;
                }
            case 6:
                {
                    std::cout << "Step "<< step <<" ExecNotificationQueryAsync failed Error code = 0x" <<hex << hResult << '\n';
                    pWbemServices->Release();
                    pWbemLocator->Release();
                    pUnsecuredApartment->Release();
                    pEventSink->Release();
                    pStubUnk->Release();
                    pWbemObjectSink->Release();
                    CoUninitialize();
                    return 1;
                }
            default:
                {
                    std::cout << "Some weird shit happened!!!!!!";
                    return 1;
                }
        }
    }
    return 0;
}




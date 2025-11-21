// EventSink.cpp
#include "eventsink.h"

ULONG EventSink::AddRef()
{
    return InterlockedIncrement(&m_lRef);
}

ULONG EventSink::Release()
{
    LONG lRef = InterlockedDecrement(&m_lRef);
    if(lRef == 0)
        delete this;
    return lRef;
}

HRESULT EventSink::QueryInterface(REFIID riid, void** ppv)
{
    if (riid == IID_IUnknown || riid == IID_IWbemObjectSink)
    {
        *ppv = static_cast<IWbemObjectSink*>(this);
        AddRef();
        return WBEM_S_NO_ERROR;
    }
    return E_NOINTERFACE;
}


HRESULT EventSink::Indicate(long lObjectCount, IWbemClassObject **apObjArray)
{
    HRESULT hres = S_OK;
    VARIANT variantObject;
    for (int i = 0; i < lObjectCount; i++)
    {
        //start
        /*hres = apObjArray[i]->Get(_bstr_t(L"TargetInstance"), 0, &variantObject, 0, 0);
        if (FAILED(hres)) std::cout << "Error with code 0x" <<hex <<hres << '\n';
        IWbemClassObject* pTargetInstance = reinterpret_cast<IWbemClassObject*>(this);
        if (!pTargetInstance) std::cout << "Error with code 0x" <<hex <<hres << '\n';

        VARIANT vtName;
        hres = pTargetInstance->Get(_bstr_t(L"Name"), 0, &vtName, 0, 0);
        if (FAILED(hres) || vtName.vt != VT_BSTR) std::cout << "Error with code 0x" <<hex <<hres << '\n';
        if (_wcsicmp(V_BSTR(&vtName), L"notepad.exe") == 0) std::cout << "notepad.exe started" <<'\n';

        VariantClear(&vtName);
        VariantClear(&variantObject);*/
        
        //end
        printf("Event occurred\n");
    }

    return WBEM_S_NO_ERROR;
}

HRESULT EventSink::SetStatus(
            /* [in] */ long lFlags,
            /* [in] */ HRESULT hResult,
            /* [in] */ BSTR strParam,
            /* [in] */ IWbemClassObject *pObjParam
        )
{
    if(lFlags == WBEM_STATUS_COMPLETE)
    {
        printf("Call complete. hResult = 0x%X\n", hResult);
    }
    else if(lFlags == WBEM_STATUS_PROGRESS)
    {
        printf("Call in progress.\n");
    }

    return WBEM_S_NO_ERROR;
}    // end of EventSink.cpp
#include "OSList.h"
#include "OSDetection.h"

EOS_List OSDetection::GetOSName()
{
    #ifdef _WIN32
        return EOS_List::Windows32;
    #elif _WIN64    
        return EOS_List::Windows64;
    #elif __APPLE__ || __MACH__
        return EOS_List::MacOSX;
    #elif __linux__
        return EOS_List::Linux;
    #elif __unix____
        return EOS_List::Unix;
    #elif __FreeBSD__
        return EOS_List::FreeBSD;
    #else
        return EOS_List::Unkown;
    #endif
}

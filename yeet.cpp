// yeet.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <Windows.h> 
#include <shellapi.h>
#include <cstdio>
#include <string>

int wmain(int argc, wchar_t** argv)
{
    if (argc < 2)
    {
        wprintf(L"Usage: %s <program> [arguments...]\n", argv[0]);
        return 1;
    }

    // Build parameters string from arguments (skip the program name)
    std::wstring parameters;
    for (int i = 2; i < argc; i++)
    {
        if (i > 2)
        {
            parameters += L" ";
        }
        parameters += argv[i];
    }

    SHELLEXECUTEINFOW sei{
        .cbSize = sizeof(sei),
        .fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI,
        .lpVerb = NULL,  // Use default verb (usually "open")
        .lpFile = argv[1],
        .lpParameters = parameters.empty() ? NULL : parameters.c_str(),
        .nShow = SW_SHOWNORMAL,
    };

    if (!ShellExecuteExW(&sei))
    {
        DWORD error = GetLastError();
        wprintf(L"Failed to start process. Error: %lu\n", error);
        return 1;
    }

    wprintf(L"Process started successfully. PID: %lu\n", GetProcessId(sei.hProcess));

    // Clean up handle
    if (sei.hProcess)
    {
        CloseHandle(sei.hProcess);
    }

    return 0;
}

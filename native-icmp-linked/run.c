#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include <stdio.h>

typedef int (WINAPI *entry_fn)(void *);

int wmain(int argc, wchar_t **argv) {
    USHORT process, native;
    if (argc != 2 || !IsWow64Process2(GetCurrentProcess(), &process, &native) ||
        process != IMAGE_FILE_MACHINE_UNKNOWN || native != IMAGE_FILE_MACHINE_ARM64)
        return 1;
    HMODULE module = LoadLibraryW(argv[1]);
    if (!module) return 2;
    entry_fn entry = (entry_fn)GetProcAddress(module, "UseIcmpHandle");
    if (!entry) return 3;
    HANDLE handle = IcmpCreateFile();
    if (handle == INVALID_HANDLE_VALUE) return 4;
    int result = entry(handle);
    printf("{\"process_machine\":%u,\"native_machine\":%u,\"result\":%d}\n",
           (unsigned)process, (unsigned)native, result);
    return 0;
}

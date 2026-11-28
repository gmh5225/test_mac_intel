#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

typedef DWORD (WINAPI *CreateTableCall)(DWORD, void **);
typedef DWORD (WINAPI *DestroyTableCall)(void *);

int wmain(int argc, wchar_t **argv) {
    if (argc != 2) return 2;
    USHORT emulated = 0, native = 0;
    if (!IsWow64Process2(GetCurrentProcess(), &emulated, &native) || emulated) return 3;
#if defined(_M_ARM64)
    if (native != IMAGE_FILE_MACHINE_ARM64) return 4;
#elif defined(_M_X64)
    if (native != IMAGE_FILE_MACHINE_AMD64) return 4;
#else
#error This fixture requires native Windows ARM64 or x64.
#endif
    HMODULE library = LoadLibraryExW(argv[1], NULL, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    wchar_t loaded[MAX_PATH] = {0};
    if (!library || !GetModuleFileNameW(library, loaded, MAX_PATH) || _wcsicmp(loaded, argv[1])) {
        fprintf(stderr, "Loading the requested module failed (%lu)\n", GetLastError());
        return 5;
    }
    CreateTableCall create = (CreateTableCall)GetProcAddress(library, "CreateTable");
    DestroyTableCall destroy = (DestroyTableCall)GetProcAddress(library, "DestroyTable");
    if (!create || !destroy) return 6;
    int marker = 0;
    void *untouched = &marker;
    DWORD invalid = create(0, &untouched);
    if (invalid != ERROR_INVALID_PARAMETER || untouched != &marker) return 7;
    printf("{\"native_machine\":%u,\"create_rva\":%llu,\"destroy_rva\":%llu,\"invalid_status\":%lu,\"output_preserved\":true,\"valid\":[",
           (unsigned)native, (unsigned long long)((uintptr_t)create - (uintptr_t)library),
           (unsigned long long)((uintptr_t)destroy - (uintptr_t)library), invalid);
    const DWORD sizes[] = {1, 32};
    for (unsigned i = 0; i < ARRAYSIZE(sizes); ++i) {
        void *table = NULL;
        DWORD made = create(sizes[i], &table);
        if (made != ERROR_SUCCESS || !table) return 8;
        DWORD closed = destroy(table);
        if (closed != ERROR_SUCCESS) return 9;
        printf("%s{\"input\":%lu,\"status\":%lu,\"opaque_output\":true,\"destroy_status\":%lu}", i ? "," : "", sizes[i], made, closed);
    }
    puts("]}");
    FreeLibrary(library);
    return 0;
}

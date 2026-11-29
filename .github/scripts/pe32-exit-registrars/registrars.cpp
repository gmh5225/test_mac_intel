#include <corecrt_startup.h>
#include <windows.h>
#include <cstddef>
#include <cstdio>

static_assert(sizeof(void *) == 4);
static_assert(sizeof(_onexit_table_t) == 3 * sizeof(void *));

struct GuardedTable {
  unsigned before[2];
  _onexit_table_t table;
  unsigned after[2];

  bool intact() const {
    return before[0] == 0xd73a51f1u && before[1] == 0x049bc21eu &&
           after[0] == 0xc461e703u && after[1] == 0x1eb27965u;
  }
};

constexpr unsigned registrations = 97;
unsigned order[registrations]{};
unsigned called = 0;
bool executing = false;
bool early = false;
bool returning = false;
unsigned defaultCalls = 0;

int record(unsigned value) {
  if (!executing || called >= registrations) {
    early = true;
    return 0;
  }
  order[called++] = value;
  return 0;
}

int __cdecl recordA() { return record(1); }
int __cdecl recordB() { return record(2); }

template <size_t N>
void line(const char (&text)[N]) {
  DWORD written = 0;
  if (!WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), text, DWORD(N - 1),
                 &written, nullptr) || written != N - 1)
    ExitProcess(99);
}

void __cdecl defaultFirst() {
  if (returning && defaultCalls++ == 1)
    line("default-first\n");
  else
    line("unexpected-default-first\n");
}
void __cdecl defaultSecond() {
  if (returning && defaultCalls++ == 0)
    line("default-second\n");
  else
    line("unexpected-default-second\n");
}

int __cdecl main() {
  HMODULE provider = GetModuleHandleW(L"ucrtbase.dll");
  wchar_t path[MAX_PATH]{};
  if (!provider || !GetModuleFileNameW(provider, path, MAX_PATH))
    return 1;
  GuardedTable g{{0xd73a51f1u, 0x049bc21eu}, {}, {0xc461e703u, 0x1eb27965u}};
  if (_initialize_onexit_table(nullptr) != -1 ||
      _register_onexit_function(nullptr, recordA) != -1 ||
      _execute_onexit_table(nullptr) != -1 || early || called)
    return 2;
  if (_initialize_onexit_table(&g.table) || !g.intact() ||
      g.table._first != g.table._last || g.table._last != g.table._end)
    return 3;
  if (_crt_atexit(defaultFirst) || _crt_atexit(defaultSecond) || defaultCalls)
    return 4;
  unsigned full = 0, room = 0;
  for (unsigned i = 0; i != registrations; ++i) {
    if (g.table._last == g.table._end)
      ++full;
    else
      ++room;
    if (_register_onexit_function(&g.table, i % 5 < 2 ? recordA : recordB) ||
        !g.intact() || early || called || defaultCalls)
      return 5;
  }
  if (full < 2 || !room)
    return 6;
  executing = true;
  if (_execute_onexit_table(&g.table) || called != registrations || early ||
      !g.intact() || g.table._first != g.table._last ||
      g.table._last != g.table._end)
    return 7;
  for (unsigned i = 0; i != registrations; ++i)
    if (order[i] != ((registrations - 1 - i) % 5 < 2 ? 1u : 2u))
      return 8;
  executing = false;
  if (_execute_onexit_table(&g.table) || _initialize_onexit_table(&g.table) ||
      !g.intact() || early || called != registrations || defaultCalls)
    return 9;
  std::printf("provider=%ls\nregistrations=%u full=%u room=%u reverse=%u\n",
              path, registrations, full, room, called);
  std::fflush(stdout);
  line("main-return\n");
  returning = true;
  return 0;
}

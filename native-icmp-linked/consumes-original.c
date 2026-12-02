extern int __stdcall IcmpCloseHandle(void *);
__declspec(dllexport) int __stdcall UseIcmpHandle(void *h){return !IcmpCloseHandle(h);}

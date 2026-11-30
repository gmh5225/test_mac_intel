__declspec(dllimport) int run_probe(int);
int main(int argc, char **argv) { (void)argv; return run_probe(argc > 1); }

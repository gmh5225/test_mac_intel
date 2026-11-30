#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdio.h>

__declspec(dllexport) int run_probe(int embed) {
  if (!embed) {
    puts(Py_GetVersion());
    return 0;
  }
  PyConfig config;
  PyConfig_InitPythonConfig(&config);
  config.parse_argv = 0;
  config.install_signal_handlers = 0;
  config.write_bytecode = 0;
  PyStatus status = Py_InitializeFromConfig(&config);
  if (PyStatus_Exception(status)) {
    fprintf(stderr, "%s\n", status.err_msg ? status.err_msg : "initialization failed");
    PyConfig_Clear(&config);
    return 1;
  }
  PyConfig_Clear(&config);
  int rc = PyRun_SimpleString(
      "import sys, encodings, json, struct, ctypes\n"
      "print(json.dumps({'prefix':sys.prefix,'base_prefix':sys.base_prefix,"
      "'path':sys.path,'encodings':encodings.__file__,'bits':struct.calcsize('P')*8}))");
  int finalized = Py_FinalizeEx();
  return rc == 0 && finalized == 0 ? 0 : 2;
}

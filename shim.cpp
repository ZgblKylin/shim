#include <windows.h>
#include <tchar.h>
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>
#include <string_view>
#include <boost/asio.hpp>
#include <boost/process.hpp>
#include "shim_config.h"

#define TO_STR2(x) #x
#define TO_STR(x) TO_STR2(x)
#define TO_TCHAR2(def) _T(TO_STR(def))
#define TO_TCHAR(def) TO_TCHAR2(def)

// https://github.com/kiennq/scoop-better-shimexe
BOOL WINAPI CtrlHandler(DWORD ctrlType) {
  switch (ctrlType) {
    // Ignore all events, and let the child process
    // handle them.
    case CTRL_C_EVENT:
    case CTRL_BREAK_EVENT:
    case CTRL_CLOSE_EVENT:
    case CTRL_LOGOFF_EVENT:
    case CTRL_SHUTDOWN_EVENT:
      return TRUE;

    default:
      return FALSE;
  }
}

int _tmain(int argc, _TCHAR* argv[]) {
  SetConsoleCtrlHandler(CtrlHandler, TRUE);
  std::vector<std::basic_string<TCHAR>> args;
  args.reserve(shim_args_count + argc - 1);
  std::copy(std::begin(shim_args), shim_args + shim_args_count,
            std::back_inserter(args));
  std::copy(argv + 1, argv + argc, std::back_inserter(args));
  boost::asio::io_context ctx;
  boost::process::process proc(ctx, shim_target, args);
  return boost::process::execute(std::move(proc));
}

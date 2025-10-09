#include <windows.h>
#include <tchar.h>
#include <cstdlib>
#include <vector>
#include <string>
#include <boost/asio.hpp>
#include <boost/process.hpp>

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
    case CTRL_CLOSE_EVENT:
    case CTRL_LOGOFF_EVENT:
    case CTRL_BREAK_EVENT:
    case CTRL_SHUTDOWN_EVENT:
      return TRUE;

    default:
      return FALSE;
  }
}

int _tmain(int argc, _TCHAR* argv[]) {
  constexpr const _TCHAR* wsl = _T("C:\\Windows\\System32\\wsl.exe");
  std::vector<std::basic_string<TCHAR>> args;
  args.reserve(
#ifdef WSL_DISTRIBUTION
      2 +
#endif  // WSL_DISTRIBUTION
      1 + (argc - 1));
#ifdef WSL_DISTRIBUTION
  args.emplace_back(_T("-d"));
  args.emplace_back(TO_TCHAR(WSL_DISTRIBUTION));
#endif  // WSL_DISTRIBUTION
  args.emplace_back(_T("ssh"));
  for (int i = 1; i < argc; ++i) {
    args.push_back(argv[i]);
  }
  boost::asio::io_context ctx;
  boost::process::process proc(ctx, wsl, args);
  SetConsoleCtrlHandler(CtrlHandler, TRUE);
  return boost::process::execute(std::move(proc));
}

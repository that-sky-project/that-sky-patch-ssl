#include <windows.h>
#include <string>
#include "includes/htmod.h"
#include "config/config.hpp"
#include "ssl/patch.hpp"
#include "net/net.hpp"
#include "util/fs.hpp"
#include "util/log.hpp"

static HMODULE gSelf = nullptr;

extern "C" __declspec(dllexport) HTStatus HTMLAPI HTModOnInit(void *) {
  const std::string cfg = xyl::util::moduleDir(gSelf) + "\\sslpatch.json";
  xyl::config::load(cfg.c_str());

  bool ok = true;
  if (xyl::config::get().patchSsl) ok = xyl::ssl::init(gSelf) && ok;
  if (xyl::config::get().customServer.enabled) ok = xyl::net::init(gSelf) && ok;
  if (!xyl::config::get().patchSsl && !xyl::config::get().customServer.enabled)
    XYLOG("config: all features off; no hooks installed");
  if (!ok) { XYLOG("hook init failed"); return HT_FAIL; }
  return HT_SUCCESS;
}

extern "C" __declspec(dllexport) HTStatus HTMLAPI HTModOnEnable(void *) {
  // XYLOG("enabled (ssl hits=%llu, net hits=%llu)", xyl::ssl::hits(), xyl::net::hits());
  return HT_SUCCESS;
}

extern "C" __declspec(dllexport) void HTMLAPI HTModRenderGui(float, void *) {}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) gSelf = hModule;
  return TRUE;
}

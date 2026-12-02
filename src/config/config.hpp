// sslpatch.json is a flat feature-toggle config: every feature is independent
// and can be combined freely, e.g. patch SSL *and* redirect to a custom server
// at the same time:
//
//   {
//     "patch_ssl": true,
//     "custom_server": {
//       "enabled":     true,
//       "force_http":  false,
//       "account":     { "from": "...", "to": "..." },
//       "ws":          { "from": "",    "to": "" }
//     }
//   }
//
// A feature runs iff its top-level key is `true` (and, for `custom_server`,
// its nested `enabled` is `true`). Anything missing/invalid defaults to off.
#pragma once
#include <string>

namespace xyl::config {

// when a request's domain equals `from`, it is rewritten to `to` (which may be
// "host" or "host:port").
struct DomainMap {
  std::string from;
  std::string to;
};

// Settings for the "custom_server" feature.
struct CustomServer {
  bool      enabled  = false; // master switch for the whole feature
  bool      forceHttp = false; // downgrade the protocol to http (wss -> plain ws)
  DomainMap account;           // account-server (HTTP) redirect
  DomainMap ws;                // WebSocket redirect; an empty field inherits `account`

  // Effective WS redirect: an empty ws.from / ws.to falls back to the account's.
  // Leaving the whole `ws` block empty therefore mirrors `account`.
  DomainMap wsResolved() const {
    DomainMap r = ws;
    if (r.from.empty()) r.from = account.from;
    if (r.to.empty())   r.to   = account.to;
    return r;
  }
};

struct Settings {
  bool         patchSsl = false; // bypass ssl_verify_cert_chain
  CustomServer customServer;
};

// Load settings from the JSON file at `absPath`. If the file is missing (or
// unparseable) a default config is written there and the built-in defaults are
// used. Call once at init, before ssl::init(). Returns false only on hard error.
bool load(const char *absPath);

// The active settings (built-in defaults until load() runs).
const Settings &get();

} // namespace xyl::config

#ifndef PORTAL_CLIENT_H_
#define PORTAL_CLIENT_H_

#include <sdbus-c++/IConnection.h>
#include <sdbus-c++/Types.h>
#include <sdbus-c++/sdbus-c++.h>

#include <cstdint>
#include <future>
#include <map>
#include <string>

#include "image.h"

struct XdgPortalResponse {
  std::uint32_t status;
  std::map<std::string, sdbus::Variant> result;
};

/**
 * @brief Wrapper over XDG Portal to perform certain functions in KDE Plasma.
 */
class PortalClient {
 public:
  PortalClient();

  /**
   * @brief Returns a fullscreen screenshot in RGBA format.
   */
  Image GrabScreen() const;
  /**
   * @brief Simulates a left mouse click at the given screen coordinates.
   */
  void Click(double x, double y) const;

 private:
  std::unique_ptr<sdbus::IConnection> connection_;
  std::string remote_desktop_session_id_;
  unsigned int screen_cast_session_id_;
  std::string RandomHandle(size_t length) const;
  template <typename Expected, typename T1, typename... Ts>
  decltype(auto) GetArg(T1&& arg1, Ts&&... args) const {
    if constexpr (std::is_same_v<std::decay_t<Expected>, std::decay_t<T1>>) {
      return std::forward<T1>(arg1);
    } else {
      if constexpr (std::is_constructible_v<Expected, T1>) {
        return Expected(arg1);
      } else {
        return GetArg<Expected>(std::forward<Ts>(args)...);
      }
    }
  }

  /**
   * @brief Makes a blocking call to XDG portal. Returns a map of return values
   * from the call (see XDG Portal docs)
   */
  template <typename... XdgArgs>
  XdgPortalResponse CallPortal(std::string interface_name,
                               std::string method_name,
                               bool wait_for_return_value,
                               XdgArgs&&... xdg_args) const {
    auto&& options = GetArg<std::map<std::string, sdbus::Variant>>(xdg_args...);

    auto outboundProxy = sdbus::createProxy(
        *connection_, sdbus::ServiceName{"org.freedesktop.portal.Desktop"},
        sdbus::ObjectPath{"/org/freedesktop/portal/desktop"});
    if (wait_for_return_value) {
      auto handle_token = RandomHandle(16);
      std::string responseObjectPath =
          std::format("/org/freedesktop/portal/desktop/request/{}/{}",
                      outboundProxy->getConnection().getUniqueName().substr(1),
                      handle_token);
      options["handle_token"] = sdbus::Variant{handle_token};
      std::replace(responseObjectPath.begin(), responseObjectPath.end(), '.',
                   '_');
      auto inboundProxy = sdbus::createProxy(
          outboundProxy->getConnection(),
          sdbus::ServiceName{"org.freedesktop.portal.Desktop"},
          sdbus::ObjectPath{responseObjectPath});
      std::promise<XdgPortalResponse> promise;
      inboundProxy->uponSignal("Response")
          .onInterface("org.freedesktop.portal.Request")
          .call([&promise](uint32_t status,
                           std::map<std::string, sdbus::Variant> result) {
            promise.set_value({.status = status, .result = result});
          });
      outboundProxy->callMethod(method_name)
          .onInterface(interface_name)
          .withArguments(std::forward<XdgArgs>(xdg_args)...);
      auto result = promise.get_future().get();
      return result;
    } else {
      outboundProxy->callMethod(method_name)
          .onInterface(interface_name)
          .withArguments(std::forward<XdgArgs>(xdg_args)...);
      return {.status = 0, .result = std::map<std::string, sdbus::Variant>{}};
    }
  }
};

#endif

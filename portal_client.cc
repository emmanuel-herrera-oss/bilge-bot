#include "portal_client.h"

#include <sdbus-c++/IConnection.h>
#include <sdbus-c++/Types.h>

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <random>
#include <thread>

std::string PortalClient::RandomHandle(size_t length) const {
  const std::string charset =
      "0123456789"
      "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
      "abcdefghijklmnopqrstuvwxyz";

  std::random_device rd;
  std::mt19937 generator(rd());

  std::uniform_int_distribution<size_t> distribution(0, charset.size() - 1);

  std::string result;
  result.reserve(length);

  for (size_t i = 0; i < length; ++i) {
    result += charset[distribution(generator)];
  }

  return result;
}

PortalClient::PortalClient() {
  connection_ = sdbus::createSessionBusConnection();
  connection_->enterEventLoopAsync();

  // Request required permissions
  auto session_result = CallPortal(
      "org.freedesktop.portal.RemoteDesktop", "CreateSession", true,
      std::map<std::string, sdbus::Variant>{
          {"session_handle_token", sdbus::Variant{RandomHandle(16)}}});
  remote_desktop_session_id_ =
      session_result.result.at("session_handle").get<std::string>();
  CallPortal(
      "org.freedesktop.portal.RemoteDesktop", "SelectDevices", true,
      sdbus::ObjectPath{remote_desktop_session_id_},
      std::map<std::string, sdbus::Variant>{
          {"persist_mode", sdbus::Variant{(uint32_t)2}},  // Persist always
          {"types", sdbus::Variant{(uint32_t)2}}});       // Mouse
  CallPortal("org.freedesktop.portal.ScreenCast", "SelectSources", true,
             sdbus::ObjectPath{remote_desktop_session_id_},
             std::map<std::string, sdbus::Variant>{});
  auto start_session_result =
      CallPortal("org.freedesktop.portal.RemoteDesktop", "Start", true,
                 sdbus::ObjectPath{remote_desktop_session_id_}, "",
                 std::map<std::string, sdbus::Variant>{});
  auto streams = start_session_result.result.at("streams")
                     .get<std::vector<sdbus::Struct<
                         uint32_t, std::map<std::string, sdbus::Variant>>>>();
  screen_cast_session_id_ = std::get<0>(streams[0]);
  // TODO: Use resume token
  /*std::cout
      << start_session_result.result.at("restore_token").get<std::string>()
      << std::endl;*/
}

Image PortalClient::GrabScreen() const {
  auto screenshot_result =
      CallPortal("org.freedesktop.portal.Screenshot", "Screenshot", true, "",
                 std::map<std::string, sdbus::Variant>{});
  auto path = screenshot_result.result.at("uri").get<std::string>().substr(7);
  Image image(path);
  std::filesystem::remove(std::filesystem::path{path});
  return image;
}

void PortalClient::Click(double x, double y) const {
  CallPortal(
      "org.freedesktop.portal.RemoteDesktop", "NotifyPointerMotionAbsolute",
      false, sdbus::ObjectPath{remote_desktop_session_id_},
      std::map<std::string, sdbus::Variant>{}, screen_cast_session_id_, x, y);
  CallPortal("org.freedesktop.portal.RemoteDesktop", "NotifyPointerButton",
             false, sdbus::ObjectPath{remote_desktop_session_id_},
             std::map<std::string, sdbus::Variant>{}, (int32_t)272,
             (uint32_t)1);
  std::this_thread::sleep_for(std::chrono::milliseconds(500));
  CallPortal("org.freedesktop.portal.RemoteDesktop", "NotifyPointerButton",
             false, sdbus::ObjectPath{remote_desktop_session_id_},
             std::map<std::string, sdbus::Variant>{}, (int32_t)272,
             (uint32_t)0);
}

#pragma once

#include <cstdint>
#include <mutex>
#include <optional>

namespace helion::server {
// One gate per transport lifetime. Authorization changes, writes and socket
// retirement share this boundary; a queued broadcast never re-resolves an fd.
class SessionDelivery {
 public:
  using Ticket = std::uint64_t;
  void player(bool value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (player_ != value) { player_ = value; ++generation_; }
  }
  std::optional<Ticket> recipient() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!open_ || !player_) return std::nullopt;
    return generation_;
  }
  template<class F> bool write(F action) {
    std::lock_guard<std::mutex> lock(mutex_);
    return open_ && action();
  }
  template<class F> bool publish(Ticket ticket, F action) {
    std::lock_guard<std::mutex> lock(mutex_);
    return open_ && player_ && generation_ == ticket && action();
  }
  template<class F> void close(F action) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!open_) return;
    open_ = false; player_ = false; ++generation_;
    action();
  }
 private:
  std::mutex mutex_;
  Ticket generation_ = 0;
  bool open_ = true, player_ = false;
};
} // namespace helion::server

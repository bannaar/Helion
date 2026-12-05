#pragma once

#include <algorithm>
#include <chrono>
#include <deque>
#include <ostream>
#include <optional>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <utility>

namespace helion::server {
// Matches the Production backup payload bound. Never commit an unbackable save.
inline constexpr std::size_t kMaxPersistenceBytes = 64 * 1024 * 1024;
inline constexpr std::size_t kRetainedChatMessages = 256;
inline constexpr std::size_t kRetainedChatBytes = 256 * 1024;

struct ChatMessage { std::string user, text; };
class ChatHistory {
 public:
  void append(ChatMessage message) {
    const auto added = message.user.size() + message.text.size();
    // Allocation failure must leave the accounting and retained history intact.
    messages_.push_back(std::move(message));
    bytes_ += added;
    while (messages_.size() > kRetainedChatMessages || bytes_ > kRetainedChatBytes) {
      bytes_ -= messages_.front().user.size() + messages_.front().text.size();
      messages_.pop_front();
    }
  }
  void clear() { messages_.clear(); bytes_ = 0; }
  auto begin() const { return messages_.begin(); }
  auto end() const { return messages_.end(); }
  std::size_t size() const { return messages_.size(); }
 private:
  std::deque<ChatMessage> messages_;
  std::size_t bytes_ = 0;
};

// Per-account, process-local token bucket shared by that account's sessions.
class ChatBudget {
 public:
  using Clock = std::chrono::steady_clock;
  bool allow(Clock::time_point now) {
    if (last_) tokens_ = std::min(8.0, tokens_ + std::max(0.0,
      std::chrono::duration<double>(now - *last_).count()));
    last_ = now;
    if (tokens_ < 1.0) return false;
    tokens_ -= 1.0;
    return true;
  }
 private:
  double tokens_ = 8.0;
  std::optional<Clock::time_point> last_;
};

// Bounded while serializing, rather than allocating a whole oversized snapshot
// and checking afterward. ostream badbit exceptions propagate write failures.
class SnapshotBuffer : public std::streambuf {
 public:
  explicit SnapshotBuffer(std::size_t maximum = kMaxPersistenceBytes) : maximum_(maximum) {}
  const std::string& content() const { return content_; }
 protected:
  std::streamsize xsputn(const char* bytes, std::streamsize count) override {
    if (count < 0 || static_cast<std::size_t>(count) > maximum_ - content_.size())
      throw std::runtime_error("persistence size limit exceeded");
    content_.append(bytes, static_cast<std::size_t>(count));
    return count;
  }
  int_type overflow(int_type value) override {
    if (traits_type::eq_int_type(value, traits_type::eof())) return traits_type::not_eof(value);
    const char byte = traits_type::to_char_type(value);
    xsputn(&byte, 1);
    return value;
  }
 private:
  std::size_t maximum_;
  std::string content_;
};
} // namespace helion::server

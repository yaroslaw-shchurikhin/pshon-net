#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>

namespace pshon::net {

enum class body_result_t { accepted, too_large, refused };

class body_receiver_t {
 public:
  using sink_t = std::function<bool(std::string_view)>;
  using progress_t = std::function<void(std::uint64_t, std::uint64_t)>;

  body_receiver_t(std::string& buffer, std::uint64_t limit);
  body_receiver_t(sink_t sink, std::uint64_t total, progress_t progress = {});
  [[nodiscard]] bool fits(std::uint64_t bytes) const;
  [[nodiscard]] body_result_t push(std::string_view chunk);
  [[nodiscard]] std::uint64_t received() const;

 private:
  std::string* m_buffer = nullptr;
  std::uint64_t m_limit;
  std::uint64_t m_received = 0;
  sink_t m_sink;
  std::uint64_t m_total = 0;
  progress_t m_progress;
};

}

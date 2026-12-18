#include <pshon/net/net.hpp>

#include <utility>

namespace pshon::net {

body_receiver_t::body_receiver_t(std::string& buffer, std::uint64_t limit)
    : m_buffer(&buffer), m_limit(limit) {}

body_receiver_t::body_receiver_t(sink_t sink, std::uint64_t total, progress_t progress)
    : m_limit(UINT64_MAX), m_sink(std::move(sink)), m_total(total), m_progress(std::move(progress)) {
  if (m_progress) {
    m_progress(0, m_total);
  }
}

bool body_receiver_t::fits(std::uint64_t bytes) const {
  const auto used = m_buffer ? m_buffer->size() : m_received;
  return used <= m_limit && bytes <= m_limit - used;
}

body_result_t body_receiver_t::push(std::string_view chunk) {
  if (!fits(chunk.size())) {
    return body_result_t::too_large;
  }
  if (chunk.empty()) {
    return body_result_t::accepted;
  }
  if (m_buffer) {
    m_buffer->append(chunk);
  } else if (!m_sink || !m_sink(chunk)) {
    return body_result_t::refused;
  }
  m_received += chunk.size();
  if (m_progress) {
    m_progress(m_received, m_total);
  }
  return body_result_t::accepted;
}

std::uint64_t body_receiver_t::received() const {
  return m_received;
}

}

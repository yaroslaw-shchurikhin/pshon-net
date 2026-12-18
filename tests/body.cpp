#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <pshon/net/net.hpp>
#include <vector>

using namespace pshon::net;

TEST_CASE("bounded decoded chunks") {
  std::string output = "x";
  body_receiver_t body(output, 4);
  CHECK_FALSE(body.fits(UINT64_MAX));
  CHECK(body.push("a") == body_result_t::accepted);
  CHECK(body.push(std::string_view("\0b", 2)) == body_result_t::accepted);
  CHECK(body.push("") == body_result_t::accepted);
  CHECK(body.push("c") == body_result_t::too_large);
  CHECK(output == std::string("xa\0b", 4));
  CHECK(body.received() == 3);
}

TEST_CASE("stream refusal does not advance progress") {
  std::vector<std::uint64_t> events;
  body_receiver_t body([](auto data) { return data == "ok"; }, 0,
                       [&](auto n, auto total) { CHECK(total == 0); events.push_back(n); });
  CHECK(body.push("ok") == body_result_t::accepted);
  CHECK(body.push("fail") == body_result_t::refused);
  CHECK(body.received() == 2);
  CHECK(events == std::vector<std::uint64_t>{0, 2});
}

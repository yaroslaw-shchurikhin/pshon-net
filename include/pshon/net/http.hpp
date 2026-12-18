#pragma once
#include <pshon/net/net.hpp>
#include <curl/curl.h>
#include <future>
#include <memory>
#include <stop_token>

namespace pshon::net {
struct request_t {
    std::string url;
    std::string agent = "desktop";
    std::string proxy;
    long connect_ms = 5000;
    long timeout_ms = 15000;
    long redirects = 0;
    std::uint64_t limit = 1048576;
    body_receiver_t::sink_t sink;
    body_receiver_t::progress_t progress;
};
struct response_t {
    CURLcode error = CURLE_FAILED_INIT;
    long status = 0;
    bool too_large = false;
    std::string body;
};

inline response_t get(const request_t& request, std::stop_token stop = {}) {
    response_t result;
    if (stop.stop_requested()) {
        result.error = CURLE_ABORTED_BY_CALLBACK;
        return result;
    }
    if (request.url.find('\0') != std::string::npos || request.timeout_ms <= 0 ||
        request.connect_ms <= 0 || request.redirects < 0) {
        result.error = CURLE_BAD_FUNCTION_ARGUMENT;
        return result;
    }
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl_easy_init(), curl_easy_cleanup);
    if (!handle) return result;
    body_receiver_t receiver([&](std::string_view bytes) {
        if (request.sink) return request.sink(bytes);
        result.body.append(bytes);
        return true;
    }, 0, request.progress);
    struct state_t {
        body_receiver_t& receiver;
        response_t& result;
        const request_t& request;
        std::stop_token stop;
    } state{receiver, result, request, stop};
    auto write = +[](char* data, size_t size, size_t count, void* opaque) -> size_t {
        auto& s = *static_cast<state_t*>(opaque);
        const auto n = size * count;
        if (s.stop.stop_requested()) return 0;
        if (n > s.request.limit - s.receiver.received()) {
            s.result.too_large = true;
            return 0;
        }
        try {
            return s.receiver.push({data, n}) == body_result_t::accepted ? n : 0;
        } catch (...) { return 0; }
    };
    auto cancel = +[](void* opaque, curl_off_t, curl_off_t, curl_off_t, curl_off_t) -> int {
        return static_cast<state_t*>(opaque)->stop.stop_requested();
    };
    result.error = CURLE_OK;
    auto set = [&](CURLoption option, auto value) {
        if (!result.error) result.error = curl_easy_setopt(handle.get(), option, value);
    };
    set(CURLOPT_URL, request.url.c_str());
    set(CURLOPT_PROTOCOLS_STR, "http,https");
    set(CURLOPT_REDIR_PROTOCOLS_STR, "https");
    set(CURLOPT_FOLLOWLOCATION, long(request.redirects > 0));
    set(CURLOPT_MAXREDIRS, request.redirects);
    set(CURLOPT_USERAGENT, request.agent.c_str());
    if (!request.proxy.empty()) set(CURLOPT_PROXY, request.proxy.c_str());
    set(CURLOPT_NOSIGNAL, 1L);
    set(CURLOPT_TIMEOUT_MS, request.timeout_ms);
    set(CURLOPT_CONNECTTIMEOUT_MS, request.connect_ms);
    set(CURLOPT_WRITEFUNCTION, write);
    set(CURLOPT_WRITEDATA, &state);
    set(CURLOPT_XFERINFOFUNCTION, cancel);
    set(CURLOPT_XFERINFODATA, &state);
    set(CURLOPT_NOPROGRESS, 0L);
    if (!result.error) result.error = curl_easy_perform(handle.get());
    curl_easy_getinfo(handle.get(), CURLINFO_RESPONSE_CODE, &result.status);
    if (stop.stop_requested()) result.error = CURLE_ABORTED_BY_CALLBACK;
    return result;
}

inline auto get_async(request_t request, std::stop_token stop = {}) {
    return std::async(std::launch::async, [request = std::move(request), stop] { return get(request, stop); });
}
}

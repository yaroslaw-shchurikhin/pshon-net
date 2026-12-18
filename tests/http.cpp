#include <pshon/net/http.hpp>
using namespace pshon::net;
int main(int, char** argv) {
    request_t req;
    req.url = argv[1];
    if (get_async(req).get().body != "hello") return 1;
    req.limit = 4;
    if (!get(req).too_large) return 2;
    std::stop_source stop;
    stop.request_stop();
    if (get(req, stop.get_token()).error != CURLE_ABORTED_BY_CALLBACK) return 3;
    req.limit = 5;
    req.sink = [](auto) { return false; };
    if (get(req).error != CURLE_WRITE_ERROR) return 4;
    req.url = "file:///invalid";
    return get(req).error != CURLE_UNSUPPORTED_PROTOCOL;
}

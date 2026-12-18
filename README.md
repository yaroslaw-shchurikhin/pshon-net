# pshon-net

C++20 HTTP response body delivery for synchronous and asynchronous clients. The default body receiver has no network dependency. See [API](docs/api.md) and [integration](docs/integration.md).

Run `meson setup build && meson test -C build --print-errorlogs`. Only tests require doctest.

Enable -Dhttp=true to add the optional libcurl GET client and loopback suite. Only this target needs libcurl 7.85 or newer.

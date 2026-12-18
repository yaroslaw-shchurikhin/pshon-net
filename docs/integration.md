# Integration

Place a checkout in subprojects/pshon-net for development. Use a release commit in a Meson wrap after publication. Add the dependency only to the HTTP implementation target.

```meson
net = dependency('pshon-net', version : '>=1.0.0', fallback : ['pshon-net', 'pshon_net_dep'])
```

```cpp
#include <pshon/net/net.hpp>

bool collect(std::string& output, std::string_view decoded) {
  pshon::net::body_receiver_t body(output, 8u << 20);
  return body.push(decoded) == pshon::net::body_result_t::accepted;
}
```

For asynchronous reads keep the receiver and its destination alive across suspensions. For a streaming sink, preserve the reason for refusal separately to distinguish cancellation from write failures. Adapters can implement an injected HTTP interface downstream without adding an updater dependency to this library.

# Response bodies

Create one `pshon::net::body_receiver_t` per response. Call it serially on the transport thread. It starts no tasks and owns no sockets. Do not reenter it. Supply nonthrowing callbacks. Allocation and callback exceptions propagate.

- `body_receiver_t(buffer, limit)` borrows a mutable string. Keep it alive and exclusive. Existing contents count toward the limit. Use `fits(n)` to check a known length or pending allocation. Feed decoded bytes even if the wire length is smaller. Each push checks the remaining capacity before appending.
- `body_receiver_t(sink, total, progress)` stores callbacks by value. Captured references must remain valid. The constructor immediately reports zero bytes. Total is a hint, with zero for unknown. Enforce package limits and check cancellation in the sink. Consume or copy each view before returning.
- `push(view)` returns `accepted` for empty input without calling the sink. Successful nonempty writes advance `received()` and notify progress. Stop on `too_large` (limit or counter overflow) or `refused` (missing or rejecting sink). Neither advances the counter. Discard partial output on any failure. A sink can have side effects before refusal.

The backend must validate framing and signal completion. A byte count alone does not establish success. Keep TLS peer and hostname verification, redirect checks, proxy selection, deadlines, cancellation and HTTP status handling in the transport. Close streams and clean up partial files in the owner.

Enable -Dhttp=true and use pshon-net-http with libcurl 7.85+. http.hpp get(request_t, stop_token) returns transport error, HTTP status, limit flag and body. get_async copies the request and returns a joining future. Pass explicit HTTP(S) URLs, positive timeouts in ms, optional proxy and bounded redirect count (HTTPS destinations only). TLS verification uses curl defaults. A sink replaces buffering. Keep captures alive and callbacks nonthrowing. Progress total is unknown. Check status and error and discard partial output on failure.

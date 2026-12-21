# HTTP and errors

## Async calls

All HTTP calls are **async** -- they return a `std::future` (`execute()` and every generated service call; typed calls resolve to `Expected<T, Error>`). WebSocket events arrive via listeners.

## Raw HTTP

Use the raw builder when no generated service call exists for an endpoint:

```cpp
auto result = sdk->raw()
    .get("https://example.accelbyte.io/iam/v3/public/namespaces/{namespace}/users/me")
    .with_path_param("namespace", "mygame")
    .with_bearer_token()
    .execute()      // std::future<HttpResult>
    .get();         // std::variant<HttpResponse, Error>
```

For typed calls, see [architecture.md](architecture.md#services).

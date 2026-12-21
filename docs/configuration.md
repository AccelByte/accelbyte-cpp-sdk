# Configuration

Settings reach the SDK through the builder in code, through JSON files, or through `AB_*` environment variables.

## Builder

```cpp
auto sdk = accelbyte::AccelByteInstance::init()
    .with_base_url("https://mystudio-myawesomegame.prod.gamingservices.accelbyte.io")
    .with_namespace("mygame")
    .with_client_id("your-client-id")
    .with_client_secret("your-client-secret")
    .build();
```

## Settings files

Settings can also come from `accelbyte_sdk_config.json` and `accelbyte_sdk_oauth.json`, searched in the working directory, then `~/.accelbyte`. `AB_*` env vars override the files. No mapping code is needed:

```cpp
auto sdk = accelbyte::AccelByteInstance::init()
    .from_settings()    // throws ConfigException when a settings file cannot be loaded
    .build();           // throws "ConfigError: base_url is required" if no source set it
```

## HTTPS only

`base_url` and every entry of `service_urls` must be `https` (`wss` for WebSocket). Plain `http`/`ws` is a config error for any host, `localhost` included. The one exception is the AMS watchdog target (default `localhost:5555/watchdog`, `AMS_WATCHDOG_URL`).

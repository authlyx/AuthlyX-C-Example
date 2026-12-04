# AuthlyX C SDK

Official C SDK and console example for AuthlyX V3 (3.1.0).

Full documentation: https://docs.authlyx.dev

## Requirements

- A C99 compiler. The SDK also builds as C11, C17 and C++11 or later.
- Windows 10 or later: no extra libraries. HTTPS uses WinHTTP and the Windows certificate store.
- Linux and macOS: libcurl and pthreads
- CMake 3.16 or later

Ed25519, SHA-256, SHA-512, PBKDF2 and JSON are built in, so there is no OpenSSL dependency.

Tested on Windows with MSVC as C99, C11, C17 and C++11, with both WinHTTP and libcurl.

## Run the example

Put your app key and version in `example/main.c`:

```c
app = authlyx_create("YOUR_APP_KEY", "1.0.0", NULL, &error);
```

Then build and run it:

```bat
cmake -S . -B build
cmake --build build --config Release
build\Release\authlyx-example.exe
```

You can find your app key under your app's credentials in the [dashboard](https://dash.authlyx.dev).

## Add it to your own project

The whole SDK is the single file `authlyx.h`. Copy it into your project and, in exactly one `.c` file, define `AUTHLYX_IMPLEMENTATION` before including it:

```c
#define AUTHLYX_IMPLEMENTATION
#include "authlyx.h"
```

Every other file includes `authlyx.h` without the define. With MSVC the Windows libraries are linked automatically. With other compilers, link `winhttp bcrypt crypt32 advapi32 user32 shell32` on Windows or `curl pthread m` elsewhere.

With CMake you can instead add this folder and link the `authlyx` target:

```cmake
add_subdirectory(AuthlyX-C-Example)
target_link_libraries(your-app PRIVATE authlyx)
```

Then use the client:

```c
#include "authlyx.h"

authlyx_result result;
authlyx_client *app = authlyx_create("YOUR_APP_KEY", "1.0.0", NULL, &result);
authlyx_result_free(&result);

if (authlyx_init(app, &result)) {
    printf("Connected\n");
} else {
    printf("%s\n", result.message);
}
authlyx_result_free(&result);
authlyx_destroy(app);
```

## Results

Every call returns `1` on success and `0` on failure, and fills an `authlyx_result`:

| Field | Meaning |
| --- | --- |
| `success` | `1` or `0` |
| `code` | A code such as `APP_INITIALIZED` or `INVALID_CREDENTIALS` |
| `message` | A message you can show to the user |
| `kind` | For failures: `server`, `network`, `security`, `storage` or `client` |
| `request_id` | The server request ID, for support |
| `data` | The response data, read with the `authlyx_value_*` functions |

Pass `NULL` as the result if you only need the return value. Otherwise free it with `authlyx_result_free` before reusing it. All codes are listed in [Errors](https://docs.authlyx.dev/api-reference/errors).

## Signing in

```c
authlyx_login(app, "YOUR_USERNAME", "YOUR_PASSWORD", &result);
authlyx_license_login(app, "YOUR_LICENSE_KEY", &result);
authlyx_device_login(app, &result);
```

Device login signs in the current Windows user without a form. The device has to be approved in your app first. See [Device login](https://docs.authlyx.dev/guides/device-login).

After signing in, read account details with `authlyx_user_string`, and free each string with `authlyx_free`:

```c
char *plan = authlyx_user_string(app, "Plan");
printf("Plan: %s\n", plan ? plan : "-");
authlyx_free(plan);
```

`authlyx_user_data` returns a copy of all account details as a value, which you free with `authlyx_value_free`.

Every method has its own page with examples under [SDK methods](https://docs.authlyx.dev/sdks/methods/login).

## Reading values

```c
if (authlyx_get_features(app, &result)) {
    const authlyx_value *features = authlyx_value_get(result.data, "features");
    size_t index;
    for (index = 0; index < authlyx_value_size(features); ++index) {
        printf("%s: %d\n", authlyx_value_key(features, index),
               authlyx_value_bool(authlyx_value_at(features, index)));
    }
}
authlyx_result_free(&result);
```

`authlyx_value_string`, `authlyx_value_number` and `authlyx_value_bool` read single values, and `authlyx_value_text` turns any value into text.

## Options

Start from `authlyx_options_init` and change what you need. Every option is optional on Windows.

```c
authlyx_options options;
authlyx_options_init(&options);
options.request_timeout = 10.0;
app = authlyx_create("YOUR_APP_KEY", "1.0.0", &options, &result);
```

| Option | Default | Meaning |
| --- | --- | --- |
| `system_id` | Windows user SID | Required on Linux and macOS |
| `store` | Windows protected store | Where the installation key and offline access are saved. Required on Linux and macOS. |
| `request_timeout` | `8.0` | Seconds allowed for each call, including retries |
| `retry_limit` | `2` | Retries for temporary network and server errors, from 0 to 5 |
| `heartbeat` | `AUTHLYX_HEARTBEAT_SERVER` | Checks the session in the background at the server interval. `AUTHLYX_HEARTBEAT_MANUAL` leaves it to you. |
| `update_prompt` | `1` | Shows the Windows update box when an update is available or required |
| `ca_bundle` | none | A CA bundle file for HTTPS with libcurl |
| `on_connection` | none | Called with `online`, `disconnected`, `untrusted` or `disposed` |
| `on_session_invalidated` | none | Called with the result that ended the session |
| `callback_context` | none | Passed to both callbacks |

On Linux and macOS, choose a store and a system ID. For example, on Linux:

```c
options.system_id = machine_id;
options.store = authlyx_file_store_create("/var/lib/your-app/authlyx");
```

`authlyx_file_store_create` writes files readable only by the current user. `authlyx_memory_store_create` keeps nothing after the process ends. A store you create is yours to free with `authlyx_store_destroy` after the client is destroyed. You can also fill an `authlyx_store` with your own `load`, `save` and `remove` functions. `load` returns `1` when found, `0` when missing and `-1` on error, and the value it returns must be allocated with `malloc`.

On Windows, define `AUTHLYX_USE_CURL` (the `AUTHLYX_USE_CURL` CMake option) to use libcurl instead of WinHTTP.

## Threads

A client can be used from several threads. Calls are processed one at a time. Callbacks run on the thread that made the call, or on the background session thread, so keep them short.

## Starting up and updates

`authlyx_init` returns one of these codes:

| Code | Success | Meaning |
| --- | --- | --- |
| `APP_INITIALIZED` | Yes | Connected. Continue to sign-in. |
| `OFFLINE_MODE` | Yes | No internet, but this PC has saved offline access. |
| `NETWORK_...` | No | No internet and nothing saved. Offer to try again. |
| `UPDATE_REQUIRED` | No | This version is older than the one set in your dashboard. |
| `VERSION_MISMATCH` | No | This version is newer than the dashboard version and is not allowed. |

The failed result's `data` has an `update` object with `version`, `notes` and `url`. More in [Updates](https://docs.authlyx.dev/guides/updates) and [Allowed Versions](https://docs.authlyx.dev/guides/allowed-versions).

## Offline access

Once someone is signed in, saving offline access stores a signed permit on that PC:

```c
authlyx_save_offline_access(app, &result);
int available = authlyx_has_offline_access(app);
```

If they open your app later without internet, `authlyx_init` succeeds with the code `OFFLINE_MODE`, and they sign in with the same username and password or license key. Each permit belongs to one app and one account, and signing out removes it. More in [Offline access](https://docs.authlyx.dev/guides/offline).

## License

See `LICENSE.txt`.

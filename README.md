# jet-live playground

Minimal macOS C++ playground for trying [`jet-live`](https://github.com/ddovod/jet-live).

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## Run

```sh
./build/jet_live_playground
```

While the app is running:

1. Edit `src/greeter.cpp`, for example change the greeting string.
2. Save the file and wait for `jet-live` compilation logs.
3. Type `reload` in the app and press enter.
4. Type `exit` to quit.

You can also trigger reload with `SIGUSR1`:

```sh
kill -s USR1 $(pgrep jet_live_playground)
```

Use Debug builds. Avoid changing object layouts while the process is running; change function bodies first while evaluating the library.

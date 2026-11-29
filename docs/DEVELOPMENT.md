# Development guide

## Toolchain

The source targets C++11. On Windows, use MSYS2 UCRT64 GCC and ensure `g++` is on `PATH`. `windres` is optional and is only used to embed the Windows icon in the browser executable.

## Build from the repository root

```bash
mkdir -p build
g++ -std=c++11 -Wall -Wextra -pedantic -O2 src/server.cpp -o build/CampusFlow
g++ -std=c++11 -Wall -Wextra -pedantic -O2 src/console/Student_Information_System.cpp -o build/CampusFlowConsole
```

On Windows, add `-lws2_32` to the web-server command and use `.exe` output names.

## Working with sample data

Use only fictional records. Back up `data_storage/` before testing operations that update or delete records. Both applications share this folder, so close one before starting the other.

## Pull requests

- Keep changes focused and explain the user-visible impact.
- Do not commit generated binaries, compiler outputs, IDE folders, or private data.
- Compile both C++ entry points after changing shared structures or data formats.
- Update this documentation if project paths or launch steps change.

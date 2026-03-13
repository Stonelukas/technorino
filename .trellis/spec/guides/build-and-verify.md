# Build and Verify

Use the smallest honest verification set that covers the change.

## Format touched files

```bash
clang-format -i path/to/file.cpp path/to/file.hpp
```

## Configure and build

Run these from your build directory.

```bash
cmake -DBUILD_WITH_QTKEYCHAIN=OFF -DCHATTERINO_PLUGINS=ON -DBUILD_WITH_QT6=ON -DCHATTERINO_NIGHTLY_BUILD=On ..
cmake --build . --config Release
```

## Build with tests enabled

```bash
cmake -DBUILD_WITH_QTKEYCHAIN=OFF -DCHATTERINO_PLUGINS=ON -DBUILD_WITH_QT6=ON -DCHATTERINO_NIGHTLY_BUILD=On -DBUILD_TESTS=ON ..
cmake --build . --target ctest
```

## Run tests

```bash
ctest --output-on-failure
```

## When to run what

- **UI-only small change** → format + build
- **logic / provider / controller change** → format + build + relevant tests
- **new tests added** → configure with `BUILD_TESTS=ON`, then run tests
- **uncertain impact** → prefer the broader verification set

## Record in task/journal

Write down:
- exact commands run
- whether build passed
- whether tests passed
- any verification you intentionally skipped and why

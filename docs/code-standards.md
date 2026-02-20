# Code Standards & Conventions

## C++ Language Standards

| Standard | Version | Notes |
|----------|---------|-------|
| **C++ Standard** | C++17 | Modern STL, string_view, optional, variant support |
| **Compiler** | GCC 9+, Clang 10+, MSVC 2019+ | Cross-platform compatibility required |
| **Qt Framework** | Qt 6.0+ | No Qt5 support; Qt6-only APIs acceptable |

## Code Formatting

### clang-format Configuration

All code must be formatted using **clang-format** with the provided `.clang-format` configuration file.

**Before committing:**
```bash
# Format a single file
clang-format -i src/path/to/File.cpp

# Format entire src/ directory (recursive)
find src -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
```

**Key formatting rules:**
- **Indentation:** 4 spaces (no tabs)
- **Line length:** 100 characters (soft limit, break after operators)
- **Braces:** K&R style (opening brace on same line)
- **Namespace:** No indentation increase
- **Access modifiers:** Same indentation as class

**Example:**
```cpp
class MyClass
{
public:
    MyClass();
    virtual ~MyClass();

    void doSomething(const QString& text);

private:
    int _value;
};

MyClass::MyClass()
    : _value(0)
{
    // Constructor body
}

void MyClass::doSomething(const QString& text)
{
    if (text.isEmpty()) {
        return;
    }
    // Implementation
}
```

### IDE Setup

**Visual Studio Code:**
```json
{
    "C_Cpp.clangFormat.fallbackStyle": "LLVM",
    "[cpp]": {
        "editor.formatOnSave": true,
        "editor.defaultFormatter": "ms-vscode.cpptools"
    }
}
```

**CLion / Qt Creator:**
- Use built-in clang-format integration
- Configure to run on save
- Project already includes `.clang-format` configuration

## Naming Conventions

### Files

| Type | Style | Example |
|------|-------|---------|
| **Classes** | PascalCase | `MessageBuilder.hpp`, `TwitchChannel.cpp` |
| **Functions/Utils** | camelCase | `formatTime.hpp`, `parseUrl.cpp` (rare) |
| **Headers** | `.hpp` | Always use `.hpp` not `.h` |
| **Source** | `.cpp` | Always use `.cpp` not `.cc` |

**Convention:** One class per file (header + source pair).

### Classes & Types

```cpp
// Class names: PascalCase
class TwitchChannel { };
class MessageBuilder { };
class SplitContainer { };

// Struct names: PascalCase (follow class convention)
struct ConnectionInfo { };

// Enum names: PascalCase, values: UPPER_SNAKE_CASE
enum class MessageFlag {
    Timeout,
    Deleted,
    System,
};

// Type aliases: camelCase or PascalCase (prefer explicit names)
using MessagePtr = std::shared_ptr<Message>;
using ChannelPtr = std::shared_ptr<Channel>;
```

### Functions & Methods

```cpp
// Public methods: camelCase
public:
    void sendMessage(const QString& message);
    QString getChannelName() const;
    bool isConnected() const;

// Private methods: _camelCase (prefix with underscore)
private:
    void _handleError(const QString& error);
    void _parseIrcMessage(const QString& raw);
```

### Variables & Members

```cpp
// Local variables: camelCase
int messageCount = 0;
QString userName = "user123";

// Member variables: _camelCase (prefix with underscore)
private:
    QString _channelName;
    int _reconnectCount;
    MessagePtr _lastMessage;

// Constants: UPPER_SNAKE_CASE
static constexpr int MAX_MESSAGE_LENGTH = 500;
static constexpr auto DEFAULT_EMOTE_SIZE = 18;
```

### Qt Signals & Slots

```cpp
signals:
    void messageAppended(MessagePtr message);  // camelCase, no underscore
    void channelNameChanged(const QString& newName);

public slots:
    void onMessageReceived(const MessagePtr& msg);  // Prefix with "on"
    void handleError(const QString& error);
```

## File Structure

### Header File Template (.hpp)

```cpp
#pragma once

#include <QString>
#include <memory>

#include "common/Channel.hpp"
#include "singletons/Settings.hpp"

namespace chatterino {

// Forward declarations (if needed)
class MessageBuilder;

// Class documentation
/// \brief Brief description of what this class does.
///
/// More detailed description of the class, its responsibilities,
/// and key methods. Include usage examples if complex.
class MyClass
{
public:
    MyClass();
    virtual ~MyClass();

    // Public interface
    void doSomething(const QString& parameter);
    QString getName() const;

private:
    // Private members and methods
    int _state;

    void _updateState();
};

} // namespace chatterino
```

### Source File Template (.cpp)

```cpp
#include "path/to/MyClass.hpp"

#include <QDebug>

#include "singletons/Application.hpp"

namespace chatterino {

MyClass::MyClass()
    : _state(0)
{
    // Constructor
}

MyClass::~MyClass() = default;

void MyClass::doSomething(const QString& parameter)
{
    if (parameter.isEmpty()) {
        qWarning() << "Parameter is empty";
        return;
    }

    _state++;
    qDebug() << "State updated to" << _state;
}

QString MyClass::getName() const
{
    return "MyClass";
}

void MyClass::_updateState()
{
    // Private implementation
}

} // namespace chatterino
```

## Include Organization

**Order (strictly enforced by clang-format):**

1. **Project headers** (same directory)
2. **Component headers** (other technorino modules)
3. **Common/base headers** (chatterino namespace)
4. **Third-party headers** (Qt, boost, rapidjson)
5. **Standard library** (STL headers)

**Example:**
```cpp
// Same directory (if multi-file component)
#include "SplitInput.hpp"

// Other components
#include "singletons/Settings.hpp"
#include "providers/twitch/TwitchChannel.hpp"

// Common
#include "common/Channel.hpp"
#include "util/Helpers.hpp"

// Third-party
#include <QWidget>
#include <boost/interprocess/message_queue.hpp>
#include <rapidjson/document.h>

// Standard library
#include <memory>
#include <vector>
```

## Memory Management

### Smart Pointers

```cpp
// Use std::shared_ptr for reference-counted ownership
std::shared_ptr<Message> message = std::make_shared<Message>();

// Use std::unique_ptr for exclusive ownership
std::unique_ptr<QTimer> timer = std::make_unique<QTimer>();

// Raw pointers only for non-owning references
Widget* widget = this->findChild<Widget*>();

// Qt parent-child relationships (Qt manages memory)
auto button = new QPushButton(this);  // 'this' is parent, Qt deletes button
```

### Signal Connections

```cpp
// Prefer unique_ptr or shared_ptr for connection lifetime
class MyWidget : public QWidget
{
private:
    std::unique_ptr<QTimer> _timer;

public:
    MyWidget()
        : _timer(std::make_unique<QTimer>(this))
    {
        // Connection scoped to timer lifetime
        connect(_timer.get(), &QTimer::timeout, this, &MyWidget::onTimeout);
    }
};
```

## Function Size Guidelines

**Target:** Keep functions under 50 lines
**Maximum:** 100 lines before refactoring
**Warning Sign:** Function with >3 levels of nesting

```cpp
// GOOD: Small, focused function
QString formatTimestamp(qint64 ms)
{
    auto seconds = ms / 1000;
    auto minutes = seconds / 60;
    auto hours = minutes / 60;

    return QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes % 60, 2, 10, QChar('0'))
        .arg(seconds % 60, 2, 10, QChar('0'));
}

// BAD: Complex, hard to test
void processMessage(const MessagePtr& msg) {
    if (msg && msg->isVisible) {
        for (auto& element : msg->elements) {
            if (element->type == TEXT) {
                for (auto& word : element->words) {
                    if (word.contains("@")) {
                        // ... 50 more lines of nested logic
                    }
                }
            }
        }
    }
}

// BETTER: Extract helper functions
void processMessage(const MessagePtr& msg)
{
    if (!msg || !msg->isVisible) {
        return;
    }

    for (const auto& element : msg->elements) {
        if (element->type == TEXT) {
            _processMentions(element);
        }
    }
}

void MyClass::_processMentions(const MessageElement& element)
{
    // Extracted logic, easier to test
}
```

## Error Handling

### Avoid Exceptions

technorino uses **no exceptions**. Instead, return error codes or use `std::optional`.

```cpp
// GOOD: Optional return type
std::optional<User> getUser(const QString& name);

// GOOD: Error via signal
signals:
    void errorOccurred(const QString& message);

// Avoid: Exceptions are not caught
try {
    // This won't work in technorino
} catch (const std::exception& e) {
    // Never reached
}
```

### Logging Errors

```cpp
// Use Qt logging (qDebug, qWarning, qCritical)
if (connectionFailed) {
    qWarning() << "Failed to connect to Twitch:" << errorMessage;
}

// Include context (class, function, variable values)
qDebug() << "Message from" << username << "in channel" << channelName;
```

## Qt-Specific Patterns

### Signals & Slots

```cpp
// Declare signals and slots
class Channel : public QObject
{
    Q_OBJECT

signals:
    void messageAppended(MessagePtr message);

public slots:
    void onChatMessage(const QString& raw);
};

// Connect in constructor
Channel::Channel()
{
    // Direct connection (queued if cross-thread)
    connect(this, &Channel::messageAppended,
            this, &Channel::_onMessageAppended);
}

// Slot implementation
void Channel::onChatMessage(const QString& raw)
{
    auto message = _parseMessage(raw);
    emit messageAppended(message);
}
```

### Custom Widgets

```cpp
class MyWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    void _setupUi();
};
```

## pajlada Signals vs Qt Signals

**Use pajlada signals for:**
- Observable properties (settings, state changes)
- Cross-thread messaging without Qt hierarchy
- Lightweight, non-Qt objects

**Use Qt signals for:**
- UI widget communication
- Events that need queuing/prioritization
- Integration with Qt event loop

```cpp
// pajlada signal (observable property)
pajlada::Signals<QString> channelNameChanged;

channelNameChanged.connect([](const QString& newName) {
    qDebug() << "Channel changed to" << newName;
});

// Qt signal (widget event)
signals:
    void messageReceived(MessagePtr msg);
```

## Comment Guidelines

### When to Comment

**Always document:**
- Public APIs and exposed functions
- Complex algorithms or non-obvious logic
- Important design decisions
- Known limitations or workarounds

**Don't comment:**
- Obvious code (e.g., `count++`)
- Code that documents itself through naming
- Temporary debugging output (remove before committing)

### Documentation Format

```cpp
/// \brief One-line summary of the function.
///
/// More detailed description of what the function does,
/// parameters, return values, and side effects.
///
/// \param input Description of the input parameter
/// \return Description of the return value
///
/// \code
/// // Example usage:
/// auto result = myFunction(42);
/// \endcode
void myFunction(int input);

// Implementation comment explaining "why", not "what"
void MyClass::_handleError(const QString& error)
{
    // Skip transient network errors; only log persistent failures
    if (error.contains("timeout")) {
        return;
    }

    qWarning() << "Persistent error:" << error;
}
```

## Settings & Configuration

### Declaring Settings

```cpp
// In Settings.hpp
class Settings
{
public:
    // Display settings
    pajlada::SettingData<int> messageScrollback{"/display/scrollback", 1000};
    pajlada::SettingData<bool> showTimestamps{"/display/timestamps", true};

    // Feature flags
    pajlada::SettingData<QString> searchEngine{"/features/searchEngine", "google"};
    pajlada::SettingData<bool> enableBridge{"/moderation/bridge", false};
};
```

### Using Settings

```cpp
// Read setting
auto scrollback = getSettings()->messageScrollback.getValue();

// Listen to changes
getSettings()->messageScrollback.changed.connect([this]() {
    this->_applyScrollbackLimit();
});

// Update setting
getSettings()->messageScrollback.setValue(2000);
```

## Testing & Benchmarking

### Unit Tests

```bash
# Build with tests enabled
cmake -B build -DBUILD_TESTS=ON

# Run all tests
cmake --build build --target ctest
cd build && ctest

# Run specific test
ctest -R MyClassTest -V
```

### Benchmarking

```cpp
// In tests/benchmarks/MyBenchmark.cpp
#include "debug/Benchmark.hpp"

void benchmarkMessageParsing()
{
    BENCH_START("MessageParsing");

    for (int i = 0; i < 10000; ++i) {
        auto msg = parseMessage(sampleMessages[i]);
    }

    BENCH_END("MessageParsing");
}
```

## Pre-Commit Checklist

Before committing code:

- [ ] Code formatted with `clang-format`
- [ ] No compiler warnings (`-Wall -Wextra`)
- [ ] Builds on all supported platforms (local test, CI)
- [ ] No memory leaks (valgrind or ASAN if available)
- [ ] Follows naming conventions (files, classes, functions)
- [ ] Comments explain "why", not "what"
- [ ] Signals properly connected (no dangling)
- [ ] Settings properly initialized and persisted
- [ ] Error cases handled (invalid input, network failures)

## Troubleshooting Common Issues

| Issue | Solution |
|-------|----------|
| **Unexpected formatting after clang-format** | Update `.clang-format`, re-run formatter |
| **Compiler error about Qt missing** | Check `CMAKE_PREFIX_PATH` includes Qt6 install |
| **Signal not firing** | Verify receiver is not deleted; check Qt::DirectConnection vs Qt::QueuedConnection |
| **Memory corruption in debug** | Use `valgrind` or AddressSanitizer: `-fsanitize=address` |
| **Settings not persisting** | Verify pajlada setting key path follows convention |

---

**Last Updated:** 2026-02-20
**Standard:** C++17 | **Framework:** Qt6 | **Tool:** clang-format

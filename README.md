# kungfu-journal

A high-performance event logging system for financial trading, providing zero-copy message publishing and subscription capabilities based on memory-mapped files.

## Features

- **Zero-Copy Design**: Messages are stored in mmap memory, eliminating data copying between processes
- **High Throughput**: Memory-mapped file I/O for efficient read/write operations
- **Multi-Consumer Support**: Multiple consumers can simultaneously read the same data stream (broadcast mode)
- **Type-Safe**: Template-based message serialization with compile-time type checking
- **Cross-Platform**: Supports Linux and Windows

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                      Producer Process                       │
│  ┌─────────┐    ┌──────────┐    ┌─────────┐                │
│  │  writer │ -> │ journal  │ -> │  page   │                │
│  └─────────┘    └──────────┘    └────┬────┘                │
└──────────────────────────────────────┼──────────────────────┘
                                       │ mmap file
                                       ▼
┌─────────────────────────────────────────────────────────────┐
│                     Consumer Processes                       │
│  ┌─────────┐    ┌──────────┐    ┌─────────┐                │
│  │ reader  │ <- │ journal  │ <- │  page   │                │
│  └─────────┘    └──────────┘    └─────────┘                │
│  ┌─────────┐    ┌──────────┐                                │
│  │ reader  │ <- │ journal  │                                │
│  └─────────┘    └──────────┘                                │
└─────────────────────────────────────────────────────────────┘
```

## Quick Start

### Build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Run Examples

```bash
# Terminal 1: Start producer
./producer /tmp/kf_example_data

# Terminal 2: Start consumer
./consumer /tmp/kf_example_data
```

## Usage

### Define Message Type

```cpp
#include <kjournal/common.h>

struct trade_data {
  static constexpr int32_t tag = 1001;
  static constexpr bool has_data = true;
  char instrument_id[32];
  double price;
  int64_t volume;
  int64_t timestamp;
};
```

### Producer

```cpp
#include <kjournal/journal.h>
#include <kjournal/publisher.h>

using namespace kjournal;

auto locator = std::make_shared<locator>("/tmp/journal_data");
auto location = location::make_shared(mode::LIVE, category::STRATEGY, "group", "producer", locator);
auto pub = std::make_shared<null_publisher>();

writer_ptr w = std::make_shared<writer>(location, location::PUBLIC, false, pub);

trade_data data{};
strcpy(data.instrument_id, "AAPL");
data.price = 150.0;
data.volume = 100;
data.timestamp = time::now_in_nano();

w->write(time::now_in_nano(), data);
```

### Consumer

```cpp
#include <kjournal/journal.h>

using namespace kjournal;

auto locator = std::make_shared<locator>("/tmp/journal_data");
auto location = location::make_shared(mode::LIVE, category::STRATEGY, "group", "producer", locator);

reader_ptr r = std::make_shared<reader>(false);
r->join(location, location::PUBLIC, 0);

while (r->data_available()) {
  auto frame = r->current_frame();
  if (frame->msg_type() == trade_data::tag) {
    auto data = frame->data<trade_data>();
    // Process data...
  }
  r->next();
}
```

## Directory Structure

```
kungfu-journal/
├── CMakeLists.txt          # Build configuration
├── include/
│   └── kjournal/           # Public headers
│       ├── assemble.h      # Multi-journal assembly
│       ├── common.h        # Basic types and macros
│       ├── data.h          # locator and location classes
│       ├── define.h        # Version and forward declarations
│       ├── enums.h         # Enum definitions
│       ├── frame.h         # Message frame class
│       ├── journal.h       # Core journal/reader/writer classes
│       ├── murmurhash3.h   # Hash algorithm
│       ├── os.h            # Platform-specific mmap operations
│       ├── page.h          # Memory-mapped page management
│       ├── publisher.h     # Publisher interface
│       ├── time.h          # Time utilities
│       ├── types.h         # Frame and page header structures
│       └── util.h          # Utility functions
├── src/                    # Source files
└── examples/               # Example programs
    ├── producer.cpp        # Producer example
    └── consumer.cpp        # Consumer example
```

## Core Classes

| Class | Description |
|-------|-------------|
| `writer` | Writes messages to journal |
| `reader` | Reads messages from journal |
| `journal` | Manages page loading and frame iteration |
| `frame` | Wrapper for message data in mmap memory |
| `page` | Memory-mapped file management |
| `location` | Identifies a source of messages |
| `locator` | Manages file system paths |
| `assemble` | Merges multiple journals |

## Concurrency Model

| Scenario | Supported | Notes |
|----------|-----------|-------|
| Single Producer + Multiple Consumers | Yes | Broadcast mode, each consumer gets all data |
| Multiple Producers | No | Missing inter-process synchronization |
| Multiple Consumers | Yes | Independent read positions |

## Dependencies

- C++17 or later
- CMake 3.16+
- nlohmann/json (included in 3rdparty)
- fmt (included in 3rdparty)
- spdlog (included in 3rdparty)

## License

MIT License
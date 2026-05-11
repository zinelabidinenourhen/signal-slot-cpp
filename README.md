# Signal-Slot — Lightweight C++ Event System

A header-only, thread-safe Signal-Slot library built from scratch in modern C++17.  
Inspired by Qt's signal-slot mechanism and the Observer design pattern.

---

## Features

- Header-only — just drop `Signal.h` into your project
- Variadic templates — signals can carry any number of arguments of any type
- Thread-safe — built with `recursive_mutex` and `lock_guard`
- Disconnect by ID — each connection returns a unique ID for later removal
- Safe disconnect from within a slot — no deadlocks, no crashes
- Iterator-safe emission — uses an internal copy to avoid invalidation bugs

---

## Quick Start

```cpp
#include "Signal.h"
using namespace evt;

Signal<int> onValueChanged;

// Connect a slot
int id = onValueChanged.connect([](int val) {
    std::cout << "Value is now: " << val << "\n";
});

// Emit a signal
onValueChanged.emit(42);   // → "Value is now: 42"

// Disconnect by ID
onValueChanged.disconnect(id);
onValueChanged.emit(10);   // → nothing (slot removed)
```

---

## API

### `int connect(std::function<void(Args...)> slot)`
Registers a slot and returns its unique ID.

### `void disconnect(int id)`
Removes the slot associated with the given ID.

### `void emit(Args... args)`
Calls all connected slots with the provided arguments.

---

## Advanced Usage

### Multiple argument types
```cpp
Signal<std::string, int> onUserUpdate;

onUserUpdate.connect([](std::string name, int age) {
    std::cout << name << " is " << age << " years old\n";
});

onUserUpdate.emit("Ahlem", 25);
```

### Disconnect from within a slot
```cpp
Signal<int> battery;
int id = -1;

id = battery.connect([&](int val) {
    std::cout << "Received: " << val << "\n";
    battery.disconnect(id);  // safe — no deadlock
});

battery.emit(50);  // → "Received: 50"
battery.emit(30);  // → nothing (slot already removed)
```

### Thread-safe usage
```cpp
Signal<int> onTick;

onTick.connect([](int t) { std::cout << "Thread A: " << t << "\n"; });
onTick.connect([](int t) { std::cout << "Thread B: " << t << "\n"; });

std::thread t1([&]() { onTick.emit(1); });
std::thread t2([&]() { onTick.emit(2); });
t1.join();
t2.join();
```

---

## How It Works

| Concept | Implementation |
|---|---|
| Observer pattern | `Signal` = subject, slots = observers |
| Type-safe callbacks | `std::function<void(Args...)>` with variadic templates |
| Unique slot IDs | `std::map<int, function>` with auto-incrementing counter |
| Thread safety | `std::recursive_mutex` + `std::lock_guard` |
| Safe iteration | Snapshot copy of slots before emission |
| Deadlock prevention | `recursive_mutex` allows re-entry from within a slot |

---

## Concepts Covered

- Modern C++17
- Variadic templates (`typename... Args`)
- Type erasure (`std::function`)
- Observer / Signal-Slot design pattern
- STL: `std::map`, structured bindings (`auto& [id, slot]`)
- Multithreading: `std::thread`, `std::recursive_mutex`, `std::lock_guard`
- RAII (automatic lock release via `lock_guard`)
- Iterator invalidation prevention

---

## Build

No dependencies. C++17 or later required.

```bash
g++ -std=c++17 main.cpp -o main
./main
```

---

## Project Structure

```
signal-slot-cpp/
├── include/
│   └── Signal.h       # header-only library
├── examples/
│   └── main.cpp       # usage examples
└── README.md
```

---

## License

MIT

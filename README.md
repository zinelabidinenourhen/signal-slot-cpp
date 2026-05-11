# signal-slot-cpp

A header-only, thread-safe Signal-Slot event system in modern C++17.  
Inspired by Qt's signal-slot mechanism and the Observer design pattern.  
Built as a reusable library for event-driven architectures in engineering simulation software.

---

## Features

- **Header-only** — drop `Signal.h` into any project, no build system needed
- **Variadic templates** — signals carry any number of arguments of any type
- **Thread-safe** — `recursive_mutex` + `lock_guard` throughout
- **Disconnect by ID** — each connection returns a unique ID for clean removal
- **Safe self-disconnect** — a slot can disconnect itself during emission (no deadlock)
- **Iterator-safe** — internal snapshot prevents invalidation bugs during emit

---

## Quick Start

```cpp
#include "Signal.h"
using namespace evt;

Signal<double> onFieldStrength;

int id = onFieldStrength.connect([](double v) {
    std::cout << "Field: " << v << " V/m\n";
});

onFieldStrength.emit(42.5);   // → "Field: 42.5 V/m"
onFieldStrength.disconnect(id);
onFieldStrength.emit(10.0);   // → nothing
```

---

## Real-World Examples

### EMF Sensor Monitor

```cpp
Signal<double> onFieldStrength;
Signal<double> onThresholdAlert;

// log every reading
onFieldStrength.connect([](double v) {
    std::cout << "[LOG] " << v << " V/m\n";
});

// compute power density
onFieldStrength.connect([](double v) {
    double S = (v * v) / 377.0;  // S = E² / η₀
    std::cout << "[POWER] " << S << " W/m²\n";
});

// alert on ICNIRP limit (61 V/m)
onThresholdAlert.connect([](double v) {
    std::cout << "[ALERT] Limit exceeded: " << v << " V/m\n";
});
```

### FEM Solver Pipeline

```cpp
Signal<int, double> onIterationDone;   // iteration, residual
Signal<std::string> onStatusChanged;   // "meshing", "solving", "converged"
Signal<double>      onConverged;       // final residual

onStatusChanged.connect([](std::string s) {
    std::cout << "[STATUS] " << s << "\n";
});

onIterationDone.connect([](int i, double r) {
    std::cout << "[ITER " << i << "] residual = " << r << "\n";
});
```

### Thread-safe Parallel Sensor Reads

```cpp
Signal<int, double> onSensorRead;  // sensor_id, value

onSensorRead.connect([](int id, double val) {
    std::cout << "[SENSOR " << id << "] " << val << " V/m\n";
});

std::thread t1([&]() { onSensorRead.emit(1, 12.3); });
std::thread t2([&]() { onSensorRead.emit(2, 55.8); });
t1.join(); t2.join();
```

---

## API

| Method | Description |
|---|---|
| `int connect(slot)` | Register a slot, returns its unique ID |
| `void disconnect(int id)` | Remove slot by ID |
| `void emit(Args... args)` | Call all connected slots with given arguments |

---

## How It Works

| Problem | Solution |
|---|---|
| Type-safe callbacks with any signature | `std::function` + variadic templates |
| Remove specific slots cleanly | `std::map<int, function>` with auto ID |
| Thread safety across concurrent emits | `std::recursive_mutex` + `lock_guard` |
| Deadlock when slot calls disconnect | `recursive_mutex` allows re-entry |
| Crash from map modification during loop | Snapshot copy before iteration |

---

## Concepts Covered

`C++17` · `variadic templates` · `std::function` · `type erasure` · `Observer pattern`  
`std::map` · `structured bindings` · `std::thread` · `recursive_mutex` · `RAII` · `lock_guard`

---

## Build

```bash
g++ -std=c++17 examples/main.cpp -o main
./main
```

---

## Project Structure

```
signal-slot-cpp/
├── include/
│   └── Signal.h
├── examples/
│   └── main.cpp
└── README.md
```

---

## License

MIT

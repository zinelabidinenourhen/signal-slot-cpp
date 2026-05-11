#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>
#include "Signal.h"

using namespace std;
using namespace evt;

// ─────────────────────────────────────────────
//  Example 1 — EMF Sensor Monitor
//  Simulates an electromagnetic field sensor
//  that fires events when readings change
// ─────────────────────────────────────────────

class EMFSensor {
public:
    Signal<double> onFieldStrength;   // fires on every new reading (V/m)
    Signal<double> onThresholdAlert;  // fires only when limit is exceeded

    void read(double value) {
        onFieldStrength.emit(value);
        if (value > 61.0)  // ICNIRP limit for general public (V/m)
            onThresholdAlert.emit(value);
    }
};

void example_emf_sensor() {
    cout << "\n=== Example 1 — EMF Sensor Monitor ===\n";

    EMFSensor sensor;

    // log every reading
    sensor.onFieldStrength.connect([](double v) {
        cout << "[LOG] Field strength: " << v << " V/m\n";
    });

    // compute and display power density
    sensor.onFieldStrength.connect([](double v) {
        double S = (v * v) / 377.0;  // S = E² / η₀  (W/m²)
        cout << "[POWER] Power density: " << S << " W/m²\n";
    });

    // alert when ICNIRP limit exceeded
    sensor.onThresholdAlert.connect([](double v) {
        cout << "[ALERT] Exposure limit exceeded: " << v << " V/m (limit: 61 V/m)\n";
    });

    sensor.read(23.5);
    sensor.read(48.0);
    sensor.read(74.3);  // triggers alert
}

// ─────────────────────────────────────────────
//  Example 2 — FEM Simulation Pipeline
//  Simulates a finite element solver
//  emitting events at each stage
// ─────────────────────────────────────────────

class FEMSolver {
public:
    Signal<int, double>  onIterationDone;   // iteration number, residual error
    Signal<string>       onStatusChanged;   // "meshing", "solving", "converged", "error"
    Signal<double>       onConverged;       // final residual on convergence

    void run(int max_iter, double tolerance) {
        onStatusChanged.emit("meshing");
        onStatusChanged.emit("solving");

        double residual = 1.0;
        for (int i = 1; i <= max_iter; i++) {
            residual *= 0.4;  // simulated convergence
            onIterationDone.emit(i, residual);
            if (residual < tolerance) {
                onStatusChanged.emit("converged");
                onConverged.emit(residual);
                return;
            }
        }
        onStatusChanged.emit("error");
    }
};

void example_fem_solver() {
    cout << "\n=== Example 2 — FEM Simulation Pipeline ===\n";

    FEMSolver solver;

    solver.onStatusChanged.connect([](string status) {
        cout << "[STATUS] " << status << "\n";
    });

    solver.onIterationDone.connect([](int iter, double residual) {
        cout << "[ITER " << iter << "] residual = " << residual << "\n";
    });

    solver.onConverged.connect([](double residual) {
        cout << "[DONE] Simulation converged. Final residual: " << residual << "\n";
    });

    solver.run(20, 1e-3);
}

// ─────────────────────────────────────────────
//  Example 3 — Multi-device EMC Monitor
//  Multiple devices share one signal
//  Each can disconnect independently
// ─────────────────────────────────────────────

void example_emc_monitor() {
    cout << "\n=== Example 3 — Multi-device EMC Monitor ===\n";

    Signal<string, double> onEmission;  // device name, emission level (dBμV/m)

    // device A — always listening
    onEmission.connect([](string device, double level) {
        cout << "[MONITOR A] " << device << " → " << level << " dBμV/m\n";
    });

    // device B — disconnects after first alert above limit
    int id_b = -1;
    id_b = onEmission.connect([&](string device, double level) {
        if (level > 40.0) {
            cout << "[MONITOR B] Limit exceeded on " << device
                 << " (" << level << " dBμV/m) — unsubscribing\n";
            onEmission.disconnect(id_b);
        }
    });

    onEmission.emit("Device-01", 32.5);
    onEmission.emit("Device-02", 45.1);  // B fires alert and disconnects
    onEmission.emit("Device-03", 38.0);  // only A receives this
}

// ─────────────────────────────────────────────
//  Example 4 — Thread-safe parallel sensor reads
//  Multiple threads emit readings concurrently
// ─────────────────────────────────────────────

void example_threaded_sensors() {
    cout << "\n=== Example 4 — Thread-safe Parallel Sensor Reads ===\n";

    Signal<int, double> onSensorRead;  // sensor_id, value

    onSensorRead.connect([](int id, double val) {
        cout << "[SENSOR " << id << "] " << val << " V/m\n";
    });

    auto read_sensor = [&](int id, double val) {
        onSensorRead.emit(id, val);
    };

    thread t1(read_sensor, 1, 12.3);
    thread t2(read_sensor, 2, 55.8);
    thread t3(read_sensor, 3, 29.1);

    t1.join();
    t2.join();
    t3.join();
}

// ─────────────────────────────────────────────

int main() {
    example_emf_sensor();
    example_fem_solver();
    example_emc_monitor();
    example_threaded_sensors();
    return 0;
}

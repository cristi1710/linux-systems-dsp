# Linux DSP Project

I started this project to improve my C++ and Linux programming skills
while applying some of the signal processing concepts I learned during
my studies.

The project started with basic digital filters and spectral analysis.
I then extended it to streaming signal processing, multithreading and
performance benchmarking on Linux.

## What I implemented

### Signal processing

- Configurable moving average FIR filters
- First-order IIR low-pass filter
- Second-order Butterworth filter
- Frequency response analysis
- Direct DFT and recursive Cooley–Tukey FFT

### Linux programming

- Streaming filters using a circular buffer
- Periodic execution using `std::chrono`
- Producer-consumer architecture with two threads
- Thread synchronization using mutexes and condition variables
- CPU and memory monitoring
- Latency, jitter and deadline measurements
- Configuration files and CSV export

## Filtering Results

For the initial experiments, I used a 5 Hz sinusoidal signal with
a 30 Hz disturbance and a sampling frequency of 100 Hz.

![Filtering results](docs/figures/signals_comparison.png)

I compared three moving average filters with two IIR filters.

| Filter | Gain at 5 Hz | Gain at 30 Hz |
|---|---:|---:|
| FIR3 | 0.9674 | 0.1273 |
| FIR5 | 0.9040 | 0.2472 |
| FIR7 | 0.8137 | 0.0546 |
| IIR1 | 0.8922 | 0.3568 |
| Butterworth IIR2 | 0.9729 | 0.0556 |

The Butterworth filter provided a good compromise between preserving
the useful signal and attenuating the disturbance.

![Frequency response](docs/figures/frequency_response_db_comparison.png)

I also implemented the DFT to compare the spectra before and after
filtering.

![Signal spectrum](docs/figures/spectrum.png)

## DFT vs. FFT

After implementing the direct DFT, I implemented a recursive Radix-2 Cooley–Tukey
FFT to understand how the computational complexity can be reduced
from O(N²) to O(N log N).

These are the average execution times measured over five repetitions:

| Samples | DFT (ms) | FFT (ms) | Speedup |
|---:|---:|---:|---:|
| 128 | 2.388 | 0.171 | 14x |
| 256 | 7.957 | 0.338 | 23.5x |
| 512 | 19.354 | 0.415 | 46.6x |
| 1024 | 34.899 | 0.442 | 79x |
| 2048 | 112.170 | 0.763 | 147x |

For 2048 samples, the FFT was approximately 147 times faster on my
computer. The maximum numerical difference between the two
implementations was approximately 2.32e-10 across the tested sizes.

## Streaming on Linux

Instead of processing an entire vector at once, I implemented
stateful filters that process one sample at a time.

I also separated the signal generation and filtering into two threads:

```text
Producer
   |
   v
Circular queue
   |
   v
Consumer
   |
   v
FIR and IIR filtering
```

The producer generates samples periodically, while the consumer
processes them when they become available in the queue.

## Performance Results

I tested the multithreaded application at 100 Hz, 200 Hz and 1000 Hz.
For each frequency, I performed three runs of approximately 10 seconds.

| Metric | 100 Hz | 200 Hz | 1000 Hz |
|---|---:|---:|---:|
| Processed samples | 3000 | 6000 | 30000 |
| Dropped samples | 0 | 0 | 0 |
| Deadline misses | 0 | 0 | 9 |
| Mean pipeline latency (us) | 141.04 | 154.61 | 110.23 |
| P99 pipeline latency (us) | 212.96 | 216.41 | 174.65 |
| P99 absolute jitter (us) | 148.60 | 146.40 | 95.99 |
| Maximum response time (ms) | 5.84 | 1.39 | 6.14 |

The percentiles were calculated using the combined measurements
from the three runs at each frequency.

![Response time](docs/figures/benchmark_latency.png)

![Scheduling jitter](docs/figures/benchmark_jitter.png)

![CPU usage](docs/figures/benchmark_cpu.png)

One interesting observation was that the application processed all
39,000 samples without dropping any, but missed nine deadlines at
1000 Hz.

This helped me understand the difference between computational
performance and real-time guarantees. Even when filtering is fast,
OS scheduling and thread synchronization can introduce delays.

The raw benchmark data and reports can be found in
[docs/benchmarks](docs/benchmarks/).

## Build and Run

### Requirements

- Linux
- C++17
- CMake 3.16 or newer
- Python and Matplotlib for plotting

### Build

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
mkdir -p results
```

### Run the applications

Offline DSP analysis:

```bash
./build-release/linux_dsp
```

Single-thread streaming:

```bash
./build-release/linux_stream
```

Multithread streaming:

```bash
./build-release/linux_threaded config/stream.conf results/threaded_100hz
```

FFT benchmark:

```bash
./build-release/benchmark_fft
```

Automated performance benchmarks:

```bash
bash scripts/run_benchmarks.sh
```

### Generate plots

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt

python3 scripts/plot_signals_comparison.py
python3 scripts/plot_frequency_comparison.py
python3 scripts/plot_spectrum.py
```

For the latest streaming benchmark:

```bash
python3 scripts/plot_benchmarks.py "$(ls -dt results/final_* | head -n 1)"
```

## Tests

```bash
ctest --test-dir build-release --output-on-failure
```

All 10 CTest targets passed in both Debug and Release configurations.

## Test Environment

- Intel Core i7-12650H
- Ubuntu 22.04.5 LTS
- Linux kernel 6.8.0-149-generic
- GCC/G++ 11.4.0
- Release build

## Project Structure

```text
├── benchmarks/    # Performance measurements
├── config/        # Configuration files
├── docs/          # Plots and benchmark data
├── include/       # Header files
├── scripts/       # Python and Bash scripts
├── src/           # C++ source files
├── tests/         # Automated tests
└── CMakeLists.txt
```

## Limitations

The application currently uses generated signals rather than data
from physical sensors.

The experiments were performed on a standard Ubuntu kernel, so
the application does not provide hard real-time guarantees.

The benchmark results depend on the hardware and operating system.
import csv
import sys
import math
from pathlib import Path
import matplotlib.pyplot as plt

directory = Path(sys.argv[1])

frequencies = [100, 200, 1000]

latency_p99 = []
response_p99 = []
response_max = []
jitter_p99 = []
jitter_max = []
cpu_mean = []


def percentile99(values):
    values = sorted(values)
    return values[math.ceil(0.99 * len(values)) - 1]


for fs in frequencies:

    latency = []
    response = []
    jitter = []
    cpu = []

    for run in range(1, 4):

        prefix = directory / f"benchmark_{fs}hz_run{run}"

        previous_lateness = None
        previous_index = None

        with open(str(prefix) + ".csv", "r") as file:

            reader = csv.DictReader(file)

            for row in reader:

                index = int(row["n"])
                delay = float(row["lateness_us"])
                processing = float(row["latency_us"])

                latency.append(processing)
                response.append(delay + processing)

                if previous_index is not None:

                    if index == previous_index + 1:
                        jitter.append(abs(delay - previous_lateness))

                previous_lateness = delay
                previous_index = index

        with open(str(prefix) + ".txt", "r") as file:

            for line in file:

                if line.startswith("CPU usage:"):
                    value = line.split(":")[1].strip()
                    cpu.append(float(value.rstrip("%")))

    latency_p99.append(percentile99(latency))
    response_p99.append(percentile99(response))
    response_max.append(max(response))

    jitter_p99.append(percentile99(jitter))
    jitter_max.append(max(jitter))

    cpu_mean.append(sum(cpu) / len(cpu))


plt.figure(figsize=(10, 6))

plt.plot(frequencies, latency_p99, marker="o",
         label="Pipeline latency P99")

plt.plot(frequencies, response_p99, marker="o",
         label="Response time P99")

plt.plot(frequencies, response_max, marker="o",
         label="Maximum response time")

plt.plot(frequencies, [1e6 / fs for fs in frequencies],
         linestyle="--", label="Deadline")

plt.xscale("log")
plt.yscale("log")
plt.xticks(frequencies, frequencies)
plt.xlabel("Sampling frequency (Hz)")
plt.ylabel("Time (us)")
plt.title("Linux DSP Response Time")
plt.grid(True)
plt.legend()
plt.savefig(directory / "benchmark_latency.png", dpi=150)
plt.close()

plt.figure(figsize=(10, 6))

plt.plot(frequencies, jitter_p99, marker="o", label="P99")
plt.plot(frequencies, jitter_max, marker="o", label="Maximum")

plt.xscale("log")
plt.yscale("log")
plt.xticks(frequencies, frequencies)
plt.xlabel("Sampling frequency (Hz)")
plt.ylabel("Absolute jitter (us)")
plt.title("Linux Scheduling Jitter")
plt.grid(True)
plt.legend()
plt.savefig(directory / "benchmark_jitter.png", dpi=150)
plt.close()

plt.figure(figsize=(10, 6))

plt.bar([str(fs) for fs in frequencies], cpu_mean)

plt.xlabel("Sampling frequency (Hz)")
plt.ylabel("Mean CPU usage (%)")
plt.title("Linux DSP CPU Usage")
plt.grid(axis="y")
plt.savefig(directory / "benchmark_cpu.png", dpi=150)
plt.close()
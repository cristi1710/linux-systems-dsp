import csv
import matplotlib.pyplot as plt

time = []
useful = []
original = []
fir3 = []
fir5 = []
fir7 = []
iir = []
iir2 = []

with open("results/signals.csv", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        time.append(float(row["time"]))
        useful.append(float(row["useful"]))
        original.append(float(row["original"]))
        fir3.append(float(row["fir3"]))
        fir5.append(float(row["fir5"]))
        fir7.append(float(row["fir7"]))
        iir.append(float(row["iir"]))
        iir2.append(float(row["iir2"]))

plt.figure(figsize=(12, 6))
plt.plot(time, useful, label="Useful Signal (5 Hz)")
plt.plot(time, original, label="Noisy Signal (5 Hz + 30 Hz)")
plt.plot(time, fir3, label="Filtered Signal 3 (FIR3)")
plt.plot(time, fir5, label="Filtered Signal 5 (FIR5)")
plt.plot(time, fir7, label="Filtered Signal 7 (FIR7)")
plt.plot(time, iir, label="IIR1")
plt.plot(time, iir2, label="IIR2")
# plt.plot(time[1:], useful[:-1],
#        label="Useful Signal Delayed (10 ms)",
#        linestyle="--")

plt.xlim(0, 0.4)
plt.xlabel("Time (s)")
plt.ylabel("Amplitude")
plt.title("FIR Moving Average Filter")
plt.legend()
plt.grid(True)
plt.savefig("results/signals_comparison.png", dpi=150, bbox_inches="tight")
plt.close()
import csv
import matplotlib.pyplot as plt
import math

frequency = []
fir3 = []
fir5 = []
fir7 = []

with open("results/frequency_response.csv", "r") as file:
    reader = csv.DictReader(file)
    for row in reader:
        frequency.append(float(row["frequency"]))
        fir3.append(float(row["fir3"]))
        fir5.append(float(row["fir5"]))
        fir7.append(float(row["fir7"]))

plt.figure(figsize=(12, 6))
plt.plot(frequency, fir3, label="FIR3")
plt.plot(frequency, fir5, label="FIR5")
plt.plot(frequency, fir7, label="FIR7")
plt.title("Frequency Response - Moving Average FIR Filters")
plt.xlabel("Frequency (Hz)")
plt.ylabel("Magnitude Gain")
plt.xlim(0, 50)
plt.ylim(0, 1.05)
plt.grid(True)
plt.legend()
plt.savefig("results/frequency_response.png", dpi=150, bbox_inches="tight")
plt.close()

fir3_db = [20 * math.log10(max(x, 1e-6)) for x in fir3]
fir5_db = [20 * math.log10(max(x, 1e-6)) for x in fir5]
fir7_db = [20 * math.log10(max(x, 1e-6)) for x in fir7]

plt.figure(figsize=(12, 6))

plt.plot(frequency, fir3_db, label="FIR3")
plt.plot(frequency, fir5_db, label="FIR5")
plt.plot(frequency, fir7_db, label="FIR7")

plt.title("Frequency Response - Moving Average FIR Filters (dB)")
plt.xlabel("Frequency (Hz)")
plt.ylabel("Magnitude (dB)")

plt.xlim(0, 50)
plt.ylim(-80, 5)

plt.axvline(5, linestyle="--", color="gray")
plt.axvline(30, linestyle="--", color="gray")

plt.grid(True)
plt.legend()

plt.savefig("results/frequency_response_db.png", dpi=150, bbox_inches="tight")
plt.close()
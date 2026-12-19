import csv
import matplotlib.pyplot as plt

frequency = []
original = []
fir3 = []
fir5 = []
fir7 = []

with open("results/spectrum.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        frequency.append(float(row["frequency"]))
        original.append(float(row["original"]))
        fir3.append(float(row["fir3"]))
        fir5.append(float(row["fir5"]))
        fir7.append(float(row["fir7"]))

plt.figure(figsize=(12, 6))

plt.plot(frequency, original, label="Original")
plt.plot(frequency, fir3, label="FIR3")
plt.plot(frequency, fir5, label="FIR5")
plt.plot(frequency, fir7, label="FIR7")

plt.title("Signal Spectrum Before and After Filtering")
plt.xlabel("Frequency (Hz)")
plt.ylabel("Amplitude")
plt.xlim(0, 50)
plt.grid(True)
plt.legend()

plt.savefig("results/spectrum.png", dpi=150, bbox_inches="tight")
plt.close()
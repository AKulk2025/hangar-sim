import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

df = pd.read_csv("data/sweep.csv")
x = np.linspace(0.1, 0.95, 200)

plt.plot(x, x / (1 - x), label="Theory (M/M/1)")
plt.plot(df["load"], df["wait"], "o", label="Simulation")
plt.xlabel("Load (arrival rate / repair rate)")
plt.ylabel("Average wait (hours)")
plt.title("Hangar wait time vs. load, 1 bay")
plt.legend()
plt.savefig("docs/wait_vs_load.png", dpi=150)
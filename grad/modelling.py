import matplotlib.pyplot as plt
import numpy as np


def gen_wave_cont(initial_impulse, sample_count, cycles):
    X = np.linspace(0, cycles * 2 * np.pi, sample_count)
    Y = initial_impulse * np.sin(X)

    return X, Y


def gen_wave(initial_impulse, sample_count, cycles):
    time_step = (cycles * 2 * np.pi) / sample_count
    T = np.linspace(0, cycles * 2 * np.pi, sample_count)

    X = np.zeros(sample_count)
    X[0] = initial_impulse / time_step

    Y = np.zeros_like(X)

    for t in range(len(Y)):
        Y[t] = (1 / (4 + time_step**2)) * (
            time_step**2 * (X[t] + 2 * X[t - 1] + X[t - 2])
            - 2 * (time_step**2 - 4) * Y[t - 1]
            - (4 + time_step**2) * Y[t - 2]
        )

    return T, X, Y


cycles = 5
initial_impulse = 1

fig, axes = plt.subplots(2, 2, figsize=(12, 7))
cases = [200, 100, 50, 25]

for ax, sample_count in zip(axes.flat, cases):
    time_step = (cycles * 2 * np.pi) / sample_count

    X, Y = gen_wave_cont(initial_impulse, 1000, cycles)
    ax.plot(X, Y, "k--", label="Exact")

    T, _, Y = gen_wave(initial_impulse, sample_count, cycles)
    ax.plot(T, Y, label="Tustin")

    ax.set_title(f"$T_s = {time_step:.3g}$")
    ax.set_xlabel("Time t", loc="left")
    ax.set_ylabel("Position y(t)", loc="bottom")
    ax.grid(True)

plt.savefig("modelgraph.png")

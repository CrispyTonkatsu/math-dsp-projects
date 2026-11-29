import matplotlib.pyplot as plt
import numpy as np

cycles = 1
initial_impulse = 1

X = np.linspace(0, cycles * 2 * np.pi)
Y = initial_impulse * np.sin(X)

plt.figure()
plt.plot(X, Y)

plt.show()

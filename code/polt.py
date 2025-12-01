import numpy as np
import matplotlib.pyplot as plt

filename = "rsa.txt"



numbers = np.loadtxt(filename)
if filename == "rsa.txt":
    numbers = numbers[numbers <= 1000000]

plt.figure(figsize=(8, 6))
plt.hist(numbers, bins=50, edgecolor='black')
plt.title(f'{filename} Distribution')
plt.xlabel('Value')
plt.ylabel('Frequency')
plt.axvline(np.mean(numbers), color='red', linestyle='dashed', label=f'Mean = {np.mean(numbers):.2f}')
plt.legend()
plt.tight_layout()
plt.show()

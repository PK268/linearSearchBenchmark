import matplotlib.pyplot as plt

with open('performance_results.txt', 'r') as file:
    lines = file.readlines()

x = list(map(lambda line: int(line.split(',')[0]), lines))
y = list(map(lambda line: float(line.split(',')[1]), lines))

plt.plot(x, y, marker='o')
plt.xlabel('Index of correct element')
plt.ylabel('Execution Time (Ticks, 1 tick: 100µs)')
plt.title('Linear Search Performance')
plt.grid(True)
plt.show()

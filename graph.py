import csv
import matplotlib.pyplot as plt

n = []
bubble = []
heap = []

with open("times.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        n.append(int(row["n"]))
        bubble.append(float(row["bubble"]))
        heap.append(float(row["heap"]))

plt.plot(n, bubble, marker="o", label="пузырьковая")
plt.plot(n, heap, marker="o", label="пирамидальная")

plt.xlabel("количество элементов")
plt.ylabel("время, с")
plt.title("сравнение времени сортировок")

plt.xticks(n)
plt.grid(True)
plt.legend()
plt.tight_layout()

plt.savefig("graph.png", dpi=300)
plt.show()
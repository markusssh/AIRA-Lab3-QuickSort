import csv
from pathlib import Path

import matplotlib.pyplot as plt


folder = Path(__file__).parent
with (folder / "benchmark.csv").open() as file:
    rows = list(csv.DictReader(file))

sizes = [int(row["size"]) for row in rows]
insertion = [float(row["insertion_reversed"]) for row in rows]
quick = [float(row["quick_reversed"]) for row in rows]
threshold = next(n - 1 for n, a, b in zip(sizes, insertion, quick) if a > b)

fig, ax = plt.subplots(figsize=(11, 6))
ax.plot(sizes, insertion, label="Сортировка вставками", linewidth=2)
ax.plot(sizes, quick, label="QuickSort без вставок", linewidth=2)
ax.axvline(threshold, color="gray", linestyle="--", linewidth=1.2)
ax.text(threshold + 0.8, 0.94, f"Порог = {threshold}",
        transform=ax.get_xaxis_transform(), fontsize=12)
ax.set_title("Сортировка массивов в обратном порядке", fontsize=16, pad=12)
ax.set_xlabel("Количество элементов", fontsize=12)
ax.set_ylabel("Время на один массив, нс", fontsize=12)
ax.set_xlim(0, 65)
ax.set_ylim(bottom=0)
ax.set_xticks(range(0, 65, 4))
ax.grid(alpha=0.35)
ax.legend(loc="upper left", fontsize=12)
fig.text(0.5, 0.02, "AMD Ryzen 9 5900X · Linux · GCC 16.2.1 · Release (-O3) · int",
         ha="center", color="0.35")
fig.tight_layout(rect=(0, 0.045, 1, 1))
fig.savefig(folder / "threshold-reversed.png", dpi=150)

import csv

import matplotlib.pyplot as plt

THRESHOLD = 28

sizes = []
times = {}
with open("benchmark.csv") as file:
    for row in csv.DictReader(file):
        sizes.append(int(row["size"]))
        for name, value in row.items():
            if name != "size":
                times.setdefault(name, []).append(float(value))

panels = [
    ("Обратно упорядоченные массивы", "insertion_reversed", "quick_reversed"),
    ("Случайные массивы", "insertion_random", "quick_random"),
]

fig, axes = plt.subplots(1, 2, figsize=(12, 5))
for ax, (title, insertion, quick) in zip(axes, panels):
    ax.plot(sizes, times[insertion], color="#257de0", linewidth=2,
            label="Сортировка вставками")
    ax.plot(sizes, times[quick], color="#f47230", linewidth=2,
            label="QuickSort без вставок")
    ax.axvline(THRESHOLD, color="#666666", linewidth=1.5, linestyle=(0, (4, 3)))
    ax.annotate(f"порог = {THRESHOLD}", xy=(THRESHOLD, 1),
                xycoords=("data", "axes fraction"), xytext=(6, -14),
                textcoords="offset points", color="#666666")
    ax.set_title(title, color="#191919", loc="left")
    ax.set_xlabel("Размер массива, элементов", color="#666666")
    ax.set_ylabel("Время сортировки одного массива, нс", color="#666666")
    ax.set_xlim(0, sizes[-1])
    ax.set_ylim(bottom=0)
    ax.grid(color="#e7e7e7", linewidth=1)
    ax.set_axisbelow(True)
    ax.tick_params(colors="#666666")
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    for side in ("left", "bottom"):
        ax.spines[side].set_color("#c2c2c2")

axes[0].legend(frameon=False, loc="lower right", labelcolor="#191919")
fig.tight_layout()
fig.savefig("threshold.png", dpi=150)

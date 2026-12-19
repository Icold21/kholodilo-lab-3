import sys
import csv
import matplotlib.pyplot as plt


def find_crossover(sizes, bubble, heap):
    candidates = []
    n = len(sizes)

    for i in range(n - 1):
        d1 = heap[i] - bubble[i]
        d2 = heap[i + 1] - bubble[i + 1]

        if d1 > 0 and d2 <= 0:
            t = d1 / (d1 - d2)
            x_cross = sizes[i] + t * (sizes[i + 1] - sizes[i])
            y_cross = bubble[i] + t * (bubble[i + 1] - bubble[i])

            score_left = sum(1 for j in range(i + 1) if heap[j] > bubble[j])
            score_right = sum(1 for j in range(i + 1, n) if heap[j] <= bubble[j])
            candidates.append((score_left + score_right, x_cross, y_cross))

    if not candidates:
        return None

    best = max(candidates, key=lambda c: (c[0], c[1]))
    return best[1], best[2]


def generate_graph(data_path: str, filename: str = "results_chart.png"):
    try:
        sizes, bubble, heap = [], [], []

        with open(data_path, "r", encoding="utf-8") as f:
            reader = csv.reader(f, delimiter=";")
            next(reader)
            for row in reader:
                if len(row) == 3:
                    sizes.append(int(row[0]))
                    bubble.append(float(row[1]))
                    heap.append(float(row[2]))

        if not sizes:
            print("CSV файл пуст.")
            return

        plt.figure(figsize=(8.5, 5))
        plt.plot(sizes, bubble, marker="o", markersize=4.5, linewidth=1.8, label="Пузырьковая сортировка O(n^2)")
        plt.plot(sizes, heap, marker="D", markersize=4.5, linewidth=1.8, label="Пирамидальная сортировка O(n^2)")

        cross = find_crossover(sizes, bubble, heap)
        if cross is not None:
            x_c, y_c = cross
            print(f"Точка пересечения: N ≈ {x_c:.1f}, t ≈ {y_c:.4f} мс")
            plt.axvline(x=x_c, color="#dc2626", linestyle="--", linewidth=1.1, alpha=0.75)
            plt.scatter([x_c], [y_c], color="#dc2626", s=65, zorder=5, label=f"Пересечение (N ≈ {x_c:.0f})")
            plt.annotate(
                f"N ≈ {x_c:.0f}\nt ≈ {y_c:.3f} мс",
                xy=(x_c, y_c),
                xytext=(24, -36),
                textcoords="offset points",
                fontsize=8.5,
                fontweight="bold",
                color="#991b1b",
                bbox=dict(boxstyle="round,pad=0.3", fc="#fef2f2", ec="#fca5a5", lw=1),
                arrowprops=dict(arrowstyle="->", color="#dc2626", lw=1.2)
            )

        plt.title("Сравнение скорости сортировок на деке")
        plt.xlabel("Количество элементов (N)")
        plt.ylabel("Время выполнения (мс)")
        plt.grid(True, linestyle="--", alpha=0.5)
        plt.legend()
        plt.tight_layout()
        plt.savefig(filename, dpi=150)
        plt.close()
        print(f"Graph compiled to {filename}.")
    except Exception as exp:
        print(f"Graph compilation failed with error:\n  {exp}")


if __name__ == "__main__":
    if len(sys.argv) >= 2:
        data_path = sys.argv[1]
        filename = sys.argv[2] if len(sys.argv) >= 3 else "tests/bubble_vs_heap.png"
    else:
        data_path = input("Введите путь к csv: ")
        filename = input("Введите имя графика: ")
        if not filename.endswith(".png"):
            filename += ".png"

    generate_graph(data_path, filename)
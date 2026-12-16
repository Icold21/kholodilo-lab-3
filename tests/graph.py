import sys
import csv
import matplotlib.pyplot as plt

def generate_graph(data_path: str, filename: str = "results_chart.png"):
    try:
        sizes, bubble, heap = list(), list(), list()

        with open(data_path, "r", encoding="utf-8") as f:
            reader = csv.reader(f, delimiter=";")
            next(reader)
            for row in reader:
                if len(row) == 3:
                    sizes.append(int(row[0]))
                    bubble.append(float(row[1]))
                    heap.append(float(row[2]))

        plt.figure(figsize=(8, 5))
        plt.plot(sizes, bubble, marker="o", label="Пузырьковая сортировка O(n^2)")
        plt.plot(sizes, heap, marker="D", label="Пирамидальная сортировка O(n^2)")
        plt.title("Сравнение скорости сортировок на деке")
        plt.xlabel("Количество элементов (N)")
        plt.ylabel("Время выполнения (мс)")
        plt.grid(True)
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
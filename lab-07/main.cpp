#include <algorithm>  // sort создаёт эталон для проверки
#include <chrono>     // steady_clock измеряет время сортировки
#include <iostream>   // cout печатает отсортированные числа и замеры
#include <random>     // mt19937 наполняет тестовые массивы
#include <vector>     // vector хранит числа для сортировки

void quickSort(std::vector<int>& values, int left, int right) {
    // Пустой отрезок или одно число уже считаются отсортированными.
    if (left >= right)
        return;

    // Берём значение из середины отрезка как опорное.
    int pivot = values[left + (right - left) / 2];
    int less = left;      // Начало группы равных опорному.
    int current = left;   // Первый ещё не проверенный элемент.
    int greater = right;  // Последний ещё не проверенный элемент.

    // Собираем меньшие слева, равные в середине, большие справа.
    while (current <= greater) {
        if (values[current] < pivot) {
            // Ставим маленькое число сразу после уже собранных маленьких.
            std::swap(values[less], values[current]);
            ++less;
            ++current;
        } else if (values[current] > pivot) {
            // Переносим большое число на правый край непроверенного отрезка.
            std::swap(values[current], values[greater]);
            // На current пришло непроверенное число. В следующем круге проверим его.
            --greater;
        } else {
            // Равное число оставляем в средней группе и идём дальше.
            ++current;
        }
    }

    // Средняя группа готова. Рекурсивно сортируем только края.
    quickSort(values, left, less - 1);
    quickSort(values, greater + 1, right);
}

int main() {
    // На коротком примере видно, куда попадают повторяющиеся числа.
    std::vector<int> sample = {4, 2, 4, 1, 3, 4, 2};
    quickSort(sample, 0, static_cast<int>(sample.size()) - 1);
    std::cout << "Sorted: ";
    for (int value : sample)
        std::cout << value << ' ';

    std::mt19937 random(12);
    std::cout << "\nn random_us repeats_us\n";

    for (int n : {100, 1000, 10000}) {
        std::cout << n;
        // Во втором наборе только пять возможных значений, поэтому больше повторов.
        for (int distinct : {100000, 5}) {
            std::vector<int> values(n);
            for (int& value : values)
                value = static_cast<int>(random() % distinct);
            auto expected = values;
            std::sort(expected.begin(), expected.end());

            // Засекаем только quickSort. Подготовка и проверка идут отдельно.
            auto start = std::chrono::steady_clock::now();
            quickSort(values, 0, n - 1);
            auto elapsed = std::chrono::steady_clock::now() - start;
            if (values != expected)
                return 1;

            std::cout << ' ' << std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
        }
        std::cout << '\n';
    }
}

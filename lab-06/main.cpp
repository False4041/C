#include <iostream>   // cout печатает результаты и таблицу времени
#include <vector>     // vector хранит массивы и выбранные числа
#include <string>     // string хранит строки со скобками
#include <algorithm>  // sort даёт эталон для сравнения
#include <chrono>     // steady_clock замеряет время, duration_cast переводит его в микросекунды
#include <random>     // mt19937 создаёт числа для тестовых массивов
#include <stdexcept>  // out_of_range сообщает о числе вне допустимого диапазона
using namespace std;
unsigned long long factorial(int n) {
    if (n < 0 || n > 20)
        throw out_of_range("Range");
    // Для 0 и 1 ответ равен 1. Иначе умножаем n на факториал меньшего числа.
    return n < 2 ? 1 : n * factorial(n - 1);
}
unsigned long long fib(int n) {
    if (n < 0 || n > 40)
        throw out_of_range("Range");
    // Для 0 и 1 возвращаем само число, дальше складываем два предыдущих.
    return n < 2 ? n : fib(n - 1) + fib(n - 2);
}
// i хранит общую позицию чтения, end задаёт ожидаемую закрывающую скобку.
bool brackets(const string &s, size_t &i, char end = 0) {
    while (i < s.size()) {
        char c = s[i++];
        if (c == '(' || c == '[' || c == '{') {
            char close = c == '(' ? ')' : c == '[' ? ']' : '}';
            // Вложенный вызов читает содержимое до нужной закрывающей скобки.
            if (!brackets(s, i, close))
                return false;
        } else if (c == ')' || c == ']' || c == '}')
            return c == end;
    }
    // Конец строки допустим, когда закрывающую скобку не ждём.
    return end == 0;
}
void combinations(int n, int k, int start, vector<int> &v) {
    // k — сколько чисел осталось выбрать. При нуле печатаем набор.
    if (k == 0) {
        for (int x : v)
            cout << x << ' ';
        cout << '\n';
        return;
    }
    // Берём следующее число так, чтобы для оставшихся мест хватило чисел.
    for (int i = start; i <= n - k + 1; ++i) {
        v.push_back(i);
        combinations(n, k - 1, i + 1, v);
        // Убираем последнее число и пробуем другой вариант.
        v.pop_back();
    }
}
void bubble(vector<int> &a) {
    for (size_t n = a.size(); n > 1; --n) {
        bool changed = false;
        // Сравниваем соседей, чтобы наибольшее число дошло до конца отрезка.
        for (size_t i = 1; i < n; ++i)
            if (a[i - 1] > a[i]) {
                swap(a[i - 1], a[i]);
                changed = true;
            }
        // Проход без обменов означает, что весь массив уже отсортирован.
        if (!changed)
            break;
    }
}
void insertAt(vector<int> &a, size_t i) {
    int x = a[i];
    // Сохраняем x и сдвигаем вправо числа, которые больше него.
    while (i && a[i - 1] > x) {
        a[i] = a[i - 1];
        --i;
    }
    a[i] = x;
}
// По одному вставляем элементы в уже отсортированную часть слева.
void insertion(vector<int> &a) {
    for (size_t i = 1; i < a.size(); ++i)
        insertAt(a, i);
}
void selection(vector<int> &a) {
    for (size_t i = 0; i < a.size(); ++i) {
        // m хранит индекс минимума на оставшемся отрезке.
        size_t m = i;
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[j] < a[m])
                m = j;
        swap(a[i], a[m]);
    }
}
void recursiveInsertion(vector<int> &a, size_t n) {
    if (n < 2)
        return;
    // Сначала сортируем первые n − 1 элементов, затем вставляем последний.
    recursiveInsertion(a, n - 1);
    insertAt(a, n - 1);
}
void recursiveSort(vector<int> &a) {
    recursiveInsertion(a, a.size());
}
int main() {
    // Сначала показываем задачи на рекурсию.
    cout << "Factorial: " << factorial(5) << "\nFibonacci: " << fib(10) << '\n';
    cout << "Brackets:";
    for (string s : {"([]{})", "([)]", "(()"}) {
        size_t i = 0;
        cout << ' ' << brackets(s, i);
    }
    cout << "\nCombinations:\n";
    vector<int> chosen;
    combinations(4, 2, 1, chosen);

    // Храним четыре функции, чтобы запускать их в одном цикле.
    void (*algorithms[])(vector<int> &) = {bubble, insertion, selection, recursiveSort};
    mt19937 gen(12);
    cout << "n bubble_us insertion_us selection_us recursive_us\n";
    for (int n : {100, 500, 1000}) {
        vector<int> input(n);
        for (int &x : input)
            x = int(gen() % 1000);
        // Готовим ожидаемый результат через стандартную сортировку.
        auto expected = input;
        sort(expected.begin(), expected.end());
        cout << n;
        for (auto algorithm : algorithms) {
            // Каждая сортировка получает свою копию тех же чисел.
            auto a = input;
            auto start = chrono::steady_clock::now();
            algorithm(a);
            auto elapsed = chrono::steady_clock::now() - start;
            // При несовпадении останавливаем программу с кодом ошибки.
            if (a != expected)
                return 1;
            cout << ' ' << chrono::duration_cast<chrono::microseconds>(elapsed).count();
        }
        cout << '\n';
    }
}

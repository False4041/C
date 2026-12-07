#include <iostream>  // cin читает ввод, cout печатает результат
#include <string>  // string хранит текстовые строки
#include <vector>  // vector хранит массив переменного размера
#include <deque>  // deque хранит символы текста для циклического сдвига
#include <algorithm>  // max запоминает максимум, rotate сдвигает символы по кругу
using namespace std;
// p[i] хранит длину самого длинного совпадения начала и конца s[0..i].
// Совпадение должно быть короче всего отрезка.
vector<int> prefix(const string &s) {
    vector<int> p(s.size());
    for (int i = 1; i < int(s.size()); ++i) {
        int j = p[i - 1];
        // При несовпадении p[j − 1] даёт следующий более короткий кандидат.
        while (j && s[i] != s[j])
            j = p[j - 1];
        if (s[i] == s[j])
            ++j;
        p[i] = j;
    }
    return p;
}
int main() {
    // ввод текста и образца
    string text, pattern;
    cout << "Text:\n";
    if (!getline(cin, text))
        return 1;
    cout << "Pattern:\n";
    if (!getline(cin, pattern))
        return 1;
    if (pattern.empty()) {
        cerr << "Empty pattern\n";
        return 1;
    }
    auto p = prefix(pattern);
    cout << "Prefix ";
    for (int x : p)
        cout << x << ' ';
    cout << "\nPositions ";
    // j считает, сколько символов образца совпало с концом прочитанного текста.
    int j = 0, longest = 0, last = 0;
    for (int i = 0; i < int(text.size()); ++i) {
        while (j && text[i] != pattern[j])
            j = p[j - 1];
        if (text[i] == pattern[j])
            ++j;
        // longest обновляет максимум, last хранит совпадение у текущего конца.
        longest = max(longest, j);
        last = j;
        if (j == int(pattern.size())) {
            // i указывает на конец совпадения. Начало на j − 1 позиций левее.
            cout << i - j + 1 << ' ';
            // После полного совпадения сохраняем общий префикс, чтобы найти перекрытия.
            j = p[j - 1];
        }
    }
    cout << "\nBest prefix " << longest << "\nSuffix prefix " << last << '\n';
    // ввод циклического сдвига
    long long shift;
    cout << "Shift: ";
    if (!(cin >> shift)) {
        cerr << "Input\n";
        return 1;
    }
    deque<char> d(text.begin(), text.end());
    if (!d.empty()) {
        long long n = static_cast<long long>(d.size());
        // Остаток переводит любой сдвиг, даже отрицательный, в диапазон от 0 до n − 1.
        shift = (shift % n + n) % n;
        // rotate переносит первые shift символов в конец текста.
        rotate(d.begin(), d.begin() + shift, d.end());
    }
    cout << "Rotated ";
    for (char c : d)
        cout << c;
    cout << '\n';
}

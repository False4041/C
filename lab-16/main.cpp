#include <iostream>  // cin читает ввод, cout печатает результат
#include <vector>  // vector хранит массив переменного размера
#include <string>  // string хранит текстовые строки
#include <memory>  // unique_ptr владеет объектом и удаляет его автоматически
#include <fstream>  // ifstream читает файл, ofstream записывает
#include <sstream>  // istringstream позволяет читать поля из строки
#include <iomanip>  // quoted сохраняет строки с пробелами в кавычках
#include <stdexcept>  // классы исключений для неверных данных
using namespace std;
// Event задаёт общие поля встречи и напоминания. Сам Event абстрактный.
class Event {
  protected:
    string name;
    int day, minute;
    vector<string> people;

  public:
    Event(string n, int d, int m) : name(n), day(d), minute(m) {
        if (n.empty() || d < 1 || d > 31 || m < 0 || m >= 1440)
            throw invalid_argument("Event");
    }
    virtual ~Event() = default;
    // Каждый потомок определяет kind и extra. Напоминание также переопределяет due.
    virtual string kind() const = 0;
    virtual string extra() const = 0;
    virtual bool due(int, int) const {
        return false;
    }
    void add(string p) {
        if (p.empty())
            throw invalid_argument("Name");
        // Если имя уже есть, выходим без повторного добавления.
        for (auto &s : people)
            if (s == p)
                return;
        people.push_back(p);
    }
    virtual void print() const {
        cout << kind() << ' ' << name << ' ' << day << ' ' << minute << ' ' << extra();
        for (auto &p : people)
            cout << ' ' << p;
        cout << '\n';
    }
    // Сохраняем тип, время, дополнительные данные и список участников.
    void save(ostream &out) const {
        out << kind() << ' ' << quoted(name) << ' ' << day << ' ' << minute << ' '
            << quoted(extra()) << ' ' << people.size();
        for (auto &p : people)
            out << ' ' << quoted(p);
        out << '\n';
    }
};
// встреча хранит комнату
class Meeting : public Event {
    string room;

  public:
    Meeting(string n, int d, int m, string r) : Event(n, d, m), room(r) {
        if (r.empty())
            throw invalid_argument("Room");
    }
    string kind() const override {
        return "meeting";
    }
    string extra() const override {
        return room;
    }
    void print() const override {
        Event::print();
    }
};
// напоминание хранит опережение
class Reminder : public Event {
    int lead;

  public:
    Reminder(string n, int d, int m, int l) : Event(n, d, m), lead(l) {
        if (l < 0 || l > 1440)
            throw invalid_argument("Lead");
    }
    string kind() const override {
        return "reminder";
    }
    string extra() const override {
        return to_string(lead);
    }
    bool due(int d, int m) const override {
        // переводим дни в минуты
        int now = (d - 1) * 1440 + m, start = (day - 1) * 1440 + minute;
        // Напоминание активно от момента start − lead до начала события.
        return now >= start - lead && now <= start;
    }
    void print() const override {
        Event::print();
    }
};
// Читаем тип и поля записи, затем создаём Meeting или Reminder.
unique_ptr<Event> readEvent(istream &in) {
    string type, name, extra;
    int day, minute, count;
    if (!(in >> type >> quoted(name) >> day >> minute >> quoted(extra) >> count) || count < 0 ||
        count > 100)
        throw runtime_error("Data");
    unique_ptr<Event> e;
    if (type == "meeting")
        e = make_unique<Meeting>(name, day, minute, extra);
    else if (type == "reminder") {
        size_t used;
        int lead = stoi(extra, &used);
        if (used != extra.size())
            throw runtime_error("Lead");
        e = make_unique<Reminder>(name, day, minute, lead);
    } else
        throw runtime_error("Type");
    // читаем имена участников
    for (int i = 0; i < count; ++i) {
        string p;
        if (!(in >> quoted(p)))
            throw runtime_error("Person");
        e->add(p);
    }
    return e;
}
// Пропускаем пробелы. Если остались другие символы, это лишний ввод.
void endLine(istream &in) {
    in >> ws;
    if (!in.eof())
        throw runtime_error("Extra input");
}
int main() {
    // Один вектор указателей Event хранит встречи и напоминания.
    vector<unique_ptr<Event>> events;
    string line;
    cout << "1 Add 2 List 3 Remove 4 Save 5 Load 6 Due 7 Person 0 Exit\n";
    while (getline(cin, line)) {
        try {
            // Первое число выбирает действие, дальше читаем его аргументы.
            istringstream in(line);
            int cmd;
            if (!(in >> cmd))
                throw runtime_error("Input");
            if (cmd == 0) {
                endLine(in);
                break;
            }
            if (cmd == 1) {
                // добавляем новое событие
                auto e = readEvent(in);
                endLine(in);
                events.push_back(move(e));
                cout << "Added\n";
            } else if (cmd == 2) {
                // печатаем события с индексами
                endLine(in);
                for (size_t i = 0; i < events.size(); ++i) {
                    cout << i << ' ';
                    events[i]->print();
                }
            } else if (cmd == 3) {
                // удаляем событие по индексу
                size_t i;
                if (!(in >> i))
                    throw runtime_error("Index");
                endLine(in);
                if (i >= events.size())
                    throw out_of_range("Index");
                events.erase(events.begin() + i);
                cout << "Removed\n";
            } else if (cmd == 4 || cmd == 5) {
                string path;
                if (!(in >> quoted(path)))
                    throw runtime_error("Path");
                endLine(in);
                if (cmd == 4) {
                    // сохраняем список событий
                    ofstream f(path);
                    if (!f)
                        throw runtime_error("Open");
                    f << events.size() << '\n';
                    for (auto &e : events)
                        e->save(f);
                    f.close();
                    if (!f)
                        throw runtime_error("Write");
                    cout << "Saved\n";
                } else {
                    // Читаем все события отдельно и меняем текущий список только после проверки.
                    ifstream f(path);
                    int n;
                    if (!(f >> n) || n < 0 || n > 10000)
                        throw runtime_error("File");
                    vector<unique_ptr<Event>> loaded;
                    for (int i = 0; i < n; ++i)
                        loaded.push_back(readEvent(f));
                    endLine(f);
                    events.swap(loaded);
                    cout << "Loaded\n";
                }
            } else if (cmd == 6) {
                // Вызываем due у каждого события на введённое время.
                int d, m;
                if (!(in >> d >> m) || d < 1 || d > 31 || m < 0 || m >= 1440)
                    throw runtime_error("Time");
                endLine(in);
                for (auto &e : events)
                    if (e->due(d, m))
                        e->print();
            } else if (cmd == 7) {
                // добавляем участника события
                size_t i;
                string person;
                if (!(in >> i >> quoted(person)))
                    throw runtime_error("Input");
                endLine(in);
                if (i >= events.size())
                    throw out_of_range("Index");
                events[i]->add(person);
                cout << "Added\n";
            } else
                throw runtime_error("Command");
        } catch (const exception &e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}

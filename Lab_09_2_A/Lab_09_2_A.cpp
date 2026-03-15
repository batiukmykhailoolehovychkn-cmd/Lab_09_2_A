#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Specialnist { ME, TN, FI, INF, KN };
string specialnistStr[] = { "Мaт. та ек.", "Труд. навч.", "Фіз. та інф.", "Інформатика", "Комп. науки" };

struct Student {
    string prizv;
    unsigned kurs;
    Specialnist spec;
    int physics;
    int math;
    int inf;
   };

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void PhysicalSort(Student* s, const int N);
int* IndexSort(Student* s, const int N);
void PrintIndexSorted(Student* s, int* I, const int N);
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Specialnist spec);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів: "; cin >> N;
    Student* s = new Student[N];
    int* I = nullptr;

    int menuItem;
    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "[1] Введення даних\n";
        cout << "[2] Вивід таблиці (фізичний порядок)\n";
        cout << "[3] Фізичне впорядкування (Курс -> Спец. -> Прізвище)\n";
        cout << "[4] Індексне впорядкування та вивід\n";
        cout << "[5] Бінарний пошук\n";
        cout << "[0] Вихід\n";
        cout << "Вибір: "; cin >> menuItem;

        switch (menuItem) {
        case 1:
            Create(s, N);
            break;
        case 2:
            Print(s, N);
            break;
        case 3:
            PhysicalSort(s, N);
            cout << "Масив фізично впорядковано.\n";
            Print(s, N);
            break;
        case 4:
            if (I) delete[] I;
            I = IndexSort(s, N);
            PrintIndexSorted(s, I, N);
            break;
        case 5: {
            string pr; unsigned kr; int sp;
            cout << "Прізвище: "; cin >> pr;
            cout << "Курс: "; cin >> kr;
            cout << "Спец (0-ME, 1-TN, 2-FI, 3-IN, 4-KN): "; cin >> sp;
            int found = BinSearch(s, N, pr, kr, (Specialnist)sp);
            if (found != -1) cout << "Знайдено в позиції: " << found + 1 << endl;
            else cout << "Не знайдено.\n";
            break;
        }
        }
    } while (menuItem != 0);

    delete[] s;
    if (I) delete[] I;
    return 0;
}

void Create(Student* s, const int N) {
    int spec;
    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":\n";
        cin.get(); cin.sync();
        cout << " Прізвище: "; getline(cin, s[i].prizv);
        cout << " Курс: "; cin >> s[i].kurs;
        cout << " Спеціальність (0-ME, 1-TR, 2-FI, 3-IN, 4-KN): "; cin >> spec;
        s[i].spec = (Specialnist)spec;
        cout << " Оцінка з фізики: "; cin >> s[i].physics;
        cout << " Оцінка з математики: "; cin >> s[i].math;
        cout << " Оцінка з інформатики: "; cin >> s[i].inf;
    }
}

void Print(Student* s, const int N) {
    cout << "----------------------------------------------------------------------------\n";
    cout << "| № | Прізвище      | Курс | Спеціальність | Фіз | Мат | Інф |\n";
    cout << "----------------------------------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << i + 1 << " | " << setw(13) << left << s[i].prizv
            << " | " << setw(4) << right << s[i].kurs << " | " << setw(13) << left << specialnistStr[s[i].spec]
            << " | " << setw(3) << s[i].physics << " | " << setw(3) << s[i].math
            << " | " << setw(3) << s[i].inf << " |\n";
    }
    cout << "----------------------------------------------------------------------------\n";
}

// Фізичне впорядкування 
void PhysicalSort(Student* s, const int N) {
    Student tmp;
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            // Критерії: Курс (зрост.) Спец. (зрост.) Прізвище (спад.)
            if (s[j].kurs > s[j + 1].kurs ||
                (s[j].kurs == s[j + 1].kurs && s[j].spec > s[j + 1].spec) ||
                (s[j].kurs == s[j + 1].kurs && s[j].spec == s[j + 1].spec && s[j].prizv < s[j + 1].prizv)) {
                tmp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = tmp;
            }
        }
    }
}

// Індексне впорядкування методом вставки
int* IndexSort(Student* s, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;

    int i, j, value;
    for (i = 1; i < N; i++) {
        value = I[i];
        for (j = i - 1; j >= 0 && (
            s[I[j]].kurs > s[value].kurs ||
            (s[I[j]].kurs == s[value].kurs && s[I[j]].spec > s[value].spec) ||
            (s[I[j]].kurs == s[value].kurs && s[I[j]].spec == s[value].spec && s[I[j]].prizv < s[value].prizv)
            ); j--) {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }
    return I;
}

void PrintIndexSorted(Student* s, int* I, const int N) {
    cout << "Логічне (індексне) впорядкування:\n";
    // Вивід за допомогою індексного масиву I
    for (int i = 0; i < N; i++) {
        cout << i + 1 << ". " << s[I[i]].prizv << " (Курс: " << s[I[i]].kurs << ")\n";
    }
}

// Бінарний пошук
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Specialnist spec) {
    int L = 0, R = N - 1, m;
    do {
        m = (L + R) / 2;
        if (s[m].prizv == prizv && s[m].kurs == kurs && s[m].spec == spec) return m;
        if (s[m].kurs < kurs ||
            (s[m].kurs == kurs && s[m].spec < spec) ||
            (s[m].kurs == kurs && s[m].spec == spec && s[m].prizv > prizv)) {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    } while (L <= R);
    return -1;
}
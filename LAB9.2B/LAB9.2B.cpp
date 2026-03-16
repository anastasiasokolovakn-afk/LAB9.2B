#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Specialnist { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYSICS, HANDICRAFT };
string specStr[] = { "Комп. науки", "Інформатика", "Мат. та екон.", "Фізика", "Труд. навч." };

struct Student {
    string prizv;
    unsigned kurs;
    Specialnist spec;
    int math_grade;
    int phys_grade;
    union {
        int programing_grade;
        int numMetods_grade;
        int pedagogy_grade;
    };
};

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void Sort(Student* s, const int N);
int BinSearch(Student* s, const int N, const string prizv, const Specialnist spec, const int grade);
int* IndexSort(Student* s, const int N);
void PrintIndexSorted(Student* s, int* I, const int N);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;

    Student* s = new Student[N];
    int* I = nullptr;

    int menuItem;
    do {
        cout << "\n\n--- МЕНЮ ---\n";
        cout << "[1] - Введення даних\n";
        cout << "[2] - Вивід даних\n";
        cout << "[3] - Фізичне впорядкування (Спец. -> Мат. -> Прізв.)\n";
        cout << "[4] - Індексне впорядкування та вивід\n";
        cout << "[5] - Бінарний пошук студента\n";
        cout << "[0] - Вихід\n";
        cout << "Ваш вибір: "; cin >> menuItem;

        switch (menuItem) {
        case 1:
            Create(s, N);
            break;
        case 2:
            Print(s, N);
            break;
        case 3:
            Sort(s, N);
            cout << "Масив фізично впорядковано.\n";
            Print(s, N);
            break;
        case 4:
            if (I) delete[] I;
            I = IndexSort(s, N);
            cout << "Індексне впорядкування:\n";
            PrintIndexSorted(s, I, N);
            break;
        case 5: {
            string sPrizv;
            int sSpec, sGrade;
            cout << "Ключі пошуку:\n";
            cout << "Спеціальність (0-4): "; cin >> sSpec;
            cout << "Оцінка з математики: "; cin >> sGrade;
            cin.ignore();
            cout << "Прізвище: "; getline(cin, sPrizv);

            int found = BinSearch(s, N, sPrizv, (Specialnist)sSpec, sGrade);
            if (found != -1)
                cout << "Студент знайдений у позиції: " << found + 1 << endl;
            else
                cout << "Студента не знайдено (спробуйте спочатку відсортувати масив пункт [3]).\n";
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
    int grade;

    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":\n";
        cin.ignore();
        cout << "  Прізвище: "; getline(cin, s[i].prizv);

        do {
            cout << "  Курс (1-4): "; cin >> s[i].kurs;
            if (s[i].kurs < 1 || s[i].kurs > 4)
                cout << "Помилка! Введіть курс від 1 до 4.\n";
        } while (s[i].kurs < 1 || s[i].kurs > 4);

        do {
            cout << "  Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІЗ, 4-ТН): "; cin >> spec;
            if (spec < 0 || spec > 4)
                cout << "Помилка! Введіть значення від 0 до 4.\n";
        } while (spec < 0 || spec > 4);
        s[i].spec = (Specialnist)spec;

        do {
            cout << "  Оцінка з математики (1-5): "; cin >> s[i].math_grade;
            if (s[i].math_grade < 1 || s[i].math_grade > 5)
                cout << "Помилка! Введіть оцінку від 1 до 5.\n";
        } while (s[i].math_grade < 1 || s[i].math_grade > 5);

        do {
            cout << "  Оцінка з фізики (1-5): "; cin >> s[i].phys_grade;
            if (s[i].phys_grade < 1 || s[i].phys_grade > 5)
                cout << "Помилка! Введіть оцінку від 1 до 5.\n";
        } while (s[i].phys_grade < 1 || s[i].phys_grade > 5);

        switch (s[i].spec)
        {
          case COMPUTER_SCIENCE:
            do {
                cout << "  Оцінка з програмування: (1-5): "; cin >> s[i].programing_grade;
                if (s[i].programing_grade < 1 || s[i].programing_grade > 5)
                    cout << "Помилка! Введіть оцінку від 1 до 5.\n";
            } while (s[i].programing_grade < 1 || s[i].programing_grade > 5);
            break;

          case INFORMATICS:
            do {
                cout << "  Оцінка з чисельних методів: (1-5): "; cin >> s[i].numMetods_grade;
                if (s[i].numMetods_grade < 1 || s[i].numMetods_grade > 5)
                    cout << "Помилка! Введіть оцінку від 1 до 5.\n";
            } while (s[i].numMetods_grade < 1 || s[i].numMetods_grade > 5);
            break;
          case MATH_ECON:
              do {
                  cout << "  Оцінка з педагогіки: (1-5): "; cin >> s[i].pedagogy_grade;
                  if (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade> 5)
                      cout << "Помилка! Введіть оцінку від 1 до 5.\n";
              } while (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade > 5);
              break;
          case PHYSICS:
              do {
                  cout << "  Оцінка з педагогіки: (1-5): "; cin >> s[i].pedagogy_grade;
                  if (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade> 5)
                      cout << "Помилка! Введіть оцінку від 1 до 5.\n";
              } while (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade > 5);
              break;
          case HANDICRAFT:
            do {
                cout << "  Оцінка з педагогіки: (1-5): "; cin >> s[i].pedagogy_grade;
                if (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade> 5)
                    cout << "Помилка! Введіть оцінку від 1 до 5.\n";
            } while (s[i].pedagogy_grade < 1 || s[i].pedagogy_grade > 5);
            break;
        }
    }
}

void Print(Student* s, const int N) {
    cout << "---------------------------------------------------------------------------\n";
    cout << "| № | Прізвище     | Курс | Спеціальність | Мат | Фіз | Прог | Числ | Пед |\n";
    cout << "---------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << i + 1 << " | "
            << setw(12) << left << s[i].prizv << " | "
            << setw(4) << s[i].kurs << " | "
            << setw(13) << specStr[s[i].spec] << " | "
            << setw(3) << s[i].math_grade << " | "
            << setw(3) << s[i].phys_grade << " | ";

        
        switch (s[i].spec) {
        case COMPUTER_SCIENCE:
            cout << setw(4) << s[i].programing_grade << " | "
                << setw(5) << "-" << " | "
                << setw(3) << "-" << " |\n";
            break;
        case INFORMATICS:
            cout << setw(4) << "-" << " | "
                << setw(5) << s[i].numMetods_grade << " | "
                << setw(3) << "-" << " |\n";
            break;
        case MATH_ECON:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[i].pedagogy_grade << " |\n";
            break;
        case PHYSICS:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[i].pedagogy_grade << " |\n";
            break;
        case HANDICRAFT:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[i].pedagogy_grade << " |\n";
            break;
        }
    }
    cout << "---------------------------------------------------------------------------\n";
}

void Sort(Student* s, const int N) {
    Student tmp;
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {

            if ((s[j].spec > s[j + 1].spec) ||
                (s[j].spec == s[j + 1].spec && s[j].math_grade > s[j + 1].math_grade) ||
                (s[j].spec == s[j + 1].spec && s[j].math_grade == s[j + 1].math_grade && s[j].prizv > s[j + 1].prizv)) {
                tmp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = tmp;
            }
        }
    }
}

int* IndexSort(Student* s, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;

    for (int i = 1; i < N; i++) {
        int value = I[i];
        int j = i - 1;
        while (j >= 0 && (
            (s[I[j]].spec > s[value].spec) ||
            (s[I[j]].spec == s[value].spec && s[I[j]].math_grade > s[value].math_grade) ||
            (s[I[j]].spec == s[value].spec && s[I[j]].math_grade == s[value].math_grade && s[I[j]].prizv > s[value].prizv)
            )) {
            I[j + 1] = I[j];
            j--;
        }
        I[j + 1] = value;
    }
    return I;
}

void PrintIndexSorted(Student* s, int* I, const int N) {
    cout << "---------------------------------------------------------------------------\n";
    cout << "| № | Прізвище     | Курс | Спеціальність | Мат | Фіз | Прог | Числ | Пед |\n";
    cout << "---------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++) {
        int idx = I[i];
        cout << "| " << setw(1) << i + 1 << " | "
            << setw(12) << left << s[idx].prizv << " | "
            << setw(4) << s[idx].kurs << " | "
            << setw(13) << specStr[s[idx].spec] << " | "
            << setw(3) << s[idx].math_grade << " | "
            << setw(3) << s[idx].phys_grade << " | ";

        switch (s[idx].spec) {
        case COMPUTER_SCIENCE:
            cout << setw(4) << s[idx].programing_grade << " | "
                << setw(5) << "-" << " | "
                << setw(3) << "-" << " |\n";
            break;
        case INFORMATICS:
            cout << setw(4) << "-" << " | "
                << setw(5) << s[idx].numMetods_grade << " | "
                << setw(3) << "-" << " |\n";
            break;
        case MATH_ECON:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[idx].pedagogy_grade << " |\n";
            break;
        case PHYSICS:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[idx].pedagogy_grade << " |\n";
            break;
        case HANDICRAFT:
            cout << setw(4) << "-" << " | "
                << setw(5) << "-" << " | "
                << setw(3) << s[idx].pedagogy_grade << " |\n";
            break;
        }
    }
    cout << "--------------------------------------------------------------------------\n";
}

int BinSearch(Student* s, const int N, const string prizv, const Specialnist spec, const int grade) {
    int L = 0, R = N - 1, m;
    while (L <= R) {
        m = (L + R) / 2;
        if (s[m].prizv == prizv && s[m].spec == spec && s[m].math_grade == grade)
            return m;

        if ((s[m].spec < spec) ||
            (s[m].spec == spec && s[m].math_grade < grade) ||
            (s[m].spec == spec && s[m].math_grade == grade && s[m].prizv < prizv)) {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    }
    return -1;
}
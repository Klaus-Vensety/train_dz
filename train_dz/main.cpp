#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

void fillRandom(int train[18][36]);

void printTable(int train[18][36]);

void book(int train[18][36], int v, int m, int status);

int freeVagon(int train[18][36], int v);

int totalFree(int train[18][36]);





int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand(time(NULL));

    int train[18][36] = { 0 };

    int choose;

    cout << "Выберите режим заполнения\n";
    cout << "1 - Рандомно 2 - Все пусто\n";
    cout << "Ввод: ";
    cin >> choose;

    if (choose == 1) {

        fillRandom(train);
    }

    else if (choose == 2) {

        cout << "Всё пусто!" << endl;

    }

    printTable(train);

    int menu;

    while (true) {

        cout << "\nМеню: 1=Бронь 2=Свободно в вагоне 3=Общее 0=Выход: ";
        cin >> menu;

        if (menu == 0) break;

        if (menu == 1) {

            int v, m, s;
            cout << "Вагон (1-18): "; cin >> v;
            cout << "Место (1-36): "; cin >> m;
            cout << "Статус (1=бронь, 0=свободно): "; cin >> s;
            book(train, v, m, s);

        }


        else if (menu == 2) {

            int v;
            cout << "Вагон: "; cin >> v;
            cout << "Свободно: " << freeVagon(train, v) << endl;

        }

        else if (menu == 3) {

            cout << "Общее свободно: " << totalFree(train) << " из " << (18 * 36) << endl;

        }

        printTable(train);
    }

    return 0;
}

void fillRandom(int train[18][36]) {
    for (int i = 0; i < 18; i++) {
        for (int j = 0; j < 36; j++) {
            train[i][j] = rand() % 2;
        }
    }
    cout << "Заполнено рандомно!" << endl;
}

void printTable(int train[18][36]) {
    cout << "Таблица билетов:\n";
    for (int i = 0; i < 18; i++) {
        cout << "Вагон " << (i + 1) << ": ";
        for (int j = 0; j < 36; j++) {
            cout << train[i][j] << " ";
        }
        cout << endl;
    }
}

void book(int train[18][36], int v, int m, int status) {
    if (v >= 1 && v <= 18 && m >= 1 && m <= 36) {
        train[v - 1][m - 1] = status;
        cout << "Место " << m << " в вагоне " << v << " " << (status ? "забронировано!" : "освобождено!") << endl;
    }
    else {
        cout << "Неверный вагон/место!" << endl;
    }
}

int freeVagon(int train[18][36], int v) {
    int cnt = 0;
    for (int j = 0; j < 36; j++) {
        if (train[v - 1][j] == 0) cnt++;
    }
    return cnt;
}

int totalFree(int train[18][36]) {
    int tot = 0;
    for (int i = 0; i < 18; i++) {
        tot += freeVagon(train, i + 1);
    }
    return tot;
}

#include <iostream>
#include "1lab.h" 
#include "2lab.h"
#include "3lab.h"
#include "4lab.h"
#include "5lab.h"
#include "6lab.h"
#include "embedded_data.h"
using namespace std;

int main() {
    ensureEmbeddedDataFiles();

    int n;
    do {
        cout << "\n=====================Меню====================\n\n";
        cout << "1. «Использование потоков ввода/вывода данных»\n";
        cout << "2. «Использование потоков файлового ввода / вывода данных» \n";
        cout << "3. «Последовательные классы контейнеры и классы - итераторы библиотеки STL» \n";
        cout << "4. «Ассоциативные классы контейнеры и классы - итераторы библиотеки STL» \n";
        cout << "5. «Адаптеры контейнеров библиотеки STL» \n";
        cout << "6. «Особенности использования ООПиП и паттернов проектирования» \n";
        cout << "0. Выход\n\n";
        cout << "=============================================\n";
        do {
            cout << "Ваш выбор: ";
            cin >> n;
            if (cin.good()) {
                if (n >= 0 && n <= 6)
                    break;
            }
            cin.clear();
            cout << "\nНеправильный ввод данных\n";
            cin.ignore(1000, '\n');


        } while (true);

        switch (n) {
        case 1: lab1(); break;
        case 2: lab2();  break;
        case 3: lab3();  break;
        case 4: lab4();  break;
        case 5: lab5();  break;
        case 6: lab6();  break;
        case 0: break;
        }
    } while (n!=0);

}
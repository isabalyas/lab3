#include <iostream>
#include <limits>
using namespace std;

void runTask1();
void runTask2();
void runTask3();
void runTask4();

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    int choice = 0;
    
    do {
        cout << "\n========== ЛАБОРАТОРНАЯ РАБОТА №3 ==========\n";
        cout << "1. Задание 1 - График функции\n";
        cout << "2. Задание 2 - Тесты на простоту\n";
        cout << "3. Задание 3 - Сумма бесконечного ряда\n";
        cout << "4. Задание 4 - Увлекательная игра\n";
        cout << "0. Выход\n";
        cout << "Выберите задание: ";
        
        cin >> choice;
        
        if (cin.fail()) {
            clearInput();
            choice = -1;
        }
        
        switch (choice) {
            case 1: runTask1(); break;
            case 2: runTask2(); break;
            case 3: runTask3(); break;
            case 4: runTask4(); break;
            case 0: cout << "Программа завершена.\n"; break;
            default: cout << "Неверный выбор!\n"; break;
        }
        
    } while (choice != 0);
    
    return 0;
}
/**
 * @file main.cpp
 * @brief Главный модуль программы шифрования табличной маршрутной перестановки
 * @details Реализует пользовательский интерфейс для зашифрования
 *          и расшифрования текста методом маршрутной перестановки.
 */

#include <iostream>
#include <locale>
#include <limits>
#include <string>
#include <stdexcept>
#include "modeBetaCipher.h"

using namespace std;

/**
 * @brief Установка UTF-8 локали
 * @param name Имя локали (например, "ru_RU.UTF-8")
 * @return true если локаль установлена успешно, иначе false
 */
static bool setLocale(const char* name) {
    try {
        locale loc(name);
        locale::global(loc);
        wcout.imbue(loc);
        wcin.imbue(loc);
        return true;
    } catch (const runtime_error&) {
        return false;
    }
}

/**
 * @brief Точка входа в программу
 * @return 0 при успешном завершении, 1 при ошибке
 * @details Программа запрашивает ключ (количество столбцов),
 *          затем в цикле позволяет выполнять зашифрование
 *          и расшифрование текста.
 */
int main() {
    if (!setLocale("ru_RU.UTF-8") && !setLocale("C.UTF-8") && !setLocale("")) {
        cerr << "Ошибка: в системе нет UTF-8 локали\n";
        return 1;
    }

    wcout << L"Шифр табличной маршрутной перестановки\n";
    wcout << L"Введите ключ (количество столбцов, 2-100): ";
    int key;
    if (!(wcin >> key)) {
        cerr << "Ошибка: ключ должен быть целым числом\n";
        return 1;
    }
    if (key < 0) {
        cerr << "Ошибка: ключ не может быть отрицательным\n";
        return 1;
    }

    try {
        modeBetaCipher cipher(static_cast<unsigned>(key));
        wcout << L"Ключ принят\n";

        while (true) {
            wcout << L"\nВыберите действие (0-выход, 1-шифрование, 2-дешифрование): ";
            unsigned op;
            if (!(wcin >> op)) {
                if (wcin.eof()) { wcout << L"\n"; break; }
                wcin.clear();
                wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
                cerr << "Ошибка: нужно ввести число 0, 1 или 2\n";
                continue;
            }
            if (op == 0) break;
            if (op > 2) {
                cerr << "Ошибка: недопустимая операция\n";
                continue;
            }
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            wcout << L"Введите текст (русскими буквами): ";
            wstring text;
            getline(wcin, text);

            try {
                if (op == 1)
                    wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << L"\n";
                else
                    wcout << L"Расшифрованный текст: " << cipher.decrypt(text) << L"\n";
            } catch (const cipher_error& e) {
                cerr << "Ошибка: " << e.what() << '\n';
            }
        }
    } catch (const cipher_error& e) {
        cerr << "Ошибка ключа: " << e.what() << '\n';
        return 1;
    } catch (const exception& e) {
        cerr << "Непредвиденная ошибка: " << e.what() << '\n';
        return 1;
    }

    return 0;
}

/**
 * @file modeBetaCipher.cpp
 * @brief Реализация модуля шифрования табличной маршрутной перестановки
 * @details Содержит реализацию всех методов класса modeBetaCipher.
 *          Маршрут записи: по горизонтали слева направо, сверху вниз.
 *          Маршрут считывания: сверху вниз, справа налево.
 */

#include "modeBetaCipher.h"
#include <vector>

namespace {
/**
 * @brief Перевод русской буквы в верхний регистр
 * @param c Символ для преобразования
 * @return Символ в верхнем регистре
 */
wchar_t ruUpper(wchar_t c) {
    if (c >= L'а' && c <= L'я') return static_cast<wchar_t>(c - L'а' + L'А');
    if (c == L'ё') return L'Ё';
    return c;
}

/**
 * @brief Проверка, является ли символ прописной русской буквой
 * @param c Символ для проверки
 * @return true если символ — прописная русская буква (включая Ё)
 */
bool isRuUpper(wchar_t c) {
    return (c >= L'А' && c <= L'Я') || c == L'Ё';
}

/// Заполнитель пустых клеток таблицы: в алфавит не входит, в текст попасть не может
const wchar_t EMPTY = L'_';
}

modeBetaCipher::modeBetaCipher(unsigned key) {
    if (key < MIN_KEY)
        throw cipher_error("Ключ (число столбцов) должен быть не меньше "
                           + std::to_string(MIN_KEY));
    if (key > MAX_KEY)
        throw cipher_error("Слишком большой ключ: максимум "
                           + std::to_string(MAX_KEY) + " столбцов");
    cols = key;
}

std::wstring modeBetaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (wchar_t ch : s) {
        wchar_t c = ruUpper(ch);
        if (isRuUpper(c))
            tmp.push_back(c);
    }
    if (tmp.empty())
        throw cipher_error("Пустой открытый текст: в сообщении нет русских букв");
    return tmp;
}

std::wstring modeBetaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Пустой шифротекст");
    for (unsigned i = 0; i < s.size(); i++) {
        if (!isRuUpper(s[i]))
            throw cipher_error("Недопустимый символ в шифротексте (позиция "
                               + std::to_string(i + 1)
                               + "): ожидаются только прописные русские буквы");
    }
    return s;
}

void modeBetaCipher::checkUsefulPermutation(unsigned n) const {
    if (n < cols)
        throw cipher_error("Текст короче ключа: длина текста " + std::to_string(n)
                           + ", столбцов " + std::to_string(cols)
                           + " — перестановка вырождается в переворот строки");
}

std::wstring modeBetaCipher::encrypt(const std::wstring& text) {
    const std::wstring t = getValidOpenText(text);
    const unsigned n = static_cast<unsigned>(t.size());
    checkUsefulPermutation(n);

    const unsigned rows = (n + cols - 1) / cols;

    // Запись по горизонтали: слева направо, сверху вниз
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, EMPTY));
    unsigned k = 0;
    for (unsigned r = 0; r < rows; r++)
        for (unsigned c = 0; c < cols; c++)
            if (k < n) table[r][c] = t[k++];

    // Считывание: сверху вниз, справа налево
    std::wstring result;
    result.reserve(n);
    for (unsigned c = cols; c-- > 0; )
        for (unsigned r = 0; r < rows; r++)
            if (table[r][c] != EMPTY) result.push_back(table[r][c]);
    return result;
}

std::wstring modeBetaCipher::decrypt(const std::wstring& text) {
    const std::wstring t = getValidCipherText(text);
    const unsigned n = static_cast<unsigned>(t.size());
    checkUsefulPermutation(n);

    const unsigned rows = (n + cols - 1) / cols;

    // Незаполненные клетки могут быть только в последней строке справа,
    // поэтому правые столбцы короче на одну клетку
    const unsigned shortCols = rows * cols - n;
    std::vector<unsigned> height(cols, rows);
    for (unsigned i = 0; i < shortCols; i++)
        height[cols - 1 - i] = rows - 1;

    // Восстановление таблицы: заполняем столбцы справа налево, сверху вниз
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, EMPTY));
    unsigned k = 0;
    for (unsigned c = cols; c-- > 0; )
        for (unsigned r = 0; r < height[c]; r++)
            table[r][c] = t[k++];

    // Чтение по горизонтали: слева направо, сверху вниз
    std::wstring result;
    result.reserve(n);
    for (unsigned r = 0; r < rows; r++)
        for (unsigned c = 0; c < cols; c++)
            if (table[r][c] != EMPTY) result.push_back(table[r][c]);
    return result;
}

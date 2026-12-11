/**
 * @file modAlphaCipher.cpp
 * @brief Реализация модуля шифрования Гронсфельда для русского алфавита
 * @details Содержит реализацию всех методов класса modAlphaCipher.
 *          Алфавит: АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ (33 буквы).
 *          Зашифрование: (текст + ключ) mod 33.
 *          Расшифрование: (текст + 33 - ключ) mod 33.
 */

#include "modAlphaCipher.h"

namespace {
/**
 * @brief Перевод русской буквы в верхний регистр
 * @param c Символ для преобразования
 * @return Символ в верхнем регистре. Символы, не являющиеся
 *         строчными русскими буквами, возвращаются без изменений.
 * @details Буква ё находится вне диапазона а..я, поэтому
 *          обрабатывается отдельным условием.
 */
wchar_t ruUpper(wchar_t c) {
    if (c >= L'а' && c <= L'я') return static_cast<wchar_t>(c - L'а' + L'А');
    if (c == L'ё') return L'Ё';
    return c;
}
}

modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (unsigned i = 0; i < numAlpha.size(); i++)
        alphaNum[numAlpha[i]] = i;

    key = convert(getValidKey(skey));   // валидация ключа до конвертации
}

std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Пустой ключ");
    if (s.size() > MAX_KEY_LEN)
        throw cipher_error("Слишком длинный ключ (максимум "
                           + std::to_string(MAX_KEY_LEN) + " символов)");
    std::wstring tmp;
    for (unsigned i = 0; i < s.size(); i++) {
        wchar_t c = ruUpper(s[i]);
        if (alphaNum.find(c) == alphaNum.end())
            throw cipher_error("Недопустимый символ в ключе (позиция "
                               + std::to_string(i + 1) + ")");
        tmp.push_back(c);
    }

    // Проверка вырожденного ключа: буква А имеет номер 0 и не меняет текст
    unsigned zeros = 0;
    for (wchar_t c : tmp) {
        if (c == L'А')
            ++zeros;
    }
    if (2 * zeros > static_cast<unsigned>(tmp.size()))
        throw cipher_error("Вырожденный ключ: более половины символов ключа равны А");

    return tmp;
}

std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (wchar_t ch : s) {
        wchar_t c = ruUpper(ch);
        if (alphaNum.find(c) != alphaNum.end())
            tmp.push_back(c);
    }
    if (tmp.empty())
        throw cipher_error("Пустой открытый текст: в сообщении нет русских букв");
    return tmp;
}

std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Пустой шифротекст");
    for (unsigned i = 0; i < s.size(); i++) {
        if (alphaNum.find(s[i]) == alphaNum.end())
            throw cipher_error("Недопустимый символ в шифротексте (позиция "
                               + std::to_string(i + 1)
                               + "): ожидаются только прописные русские буквы");
    }
    return s;
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<unsigned> work = convert(getValidOpenText(open_text));
    const unsigned N = static_cast<unsigned>(alphaNum.size());
    for (unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + key[i % key.size()]) % N;
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<unsigned> work = convert(getValidCipherText(cipher_text));
    const unsigned N = static_cast<unsigned>(alphaNum.size());
    for (unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + N - key[i % key.size()]) % N;
    return convert(work);
}

std::vector<unsigned> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<unsigned> result;
    result.reserve(s.size());
    for (wchar_t c : s)
        result.push_back(alphaNum.at(c));
    return result;
}

std::wstring modAlphaCipher::convert(const std::vector<unsigned>& v) {
    std::wstring result;
    result.reserve(v.size());
    for (unsigned i : v)
        result.push_back(numAlpha[i]);
    return result;
}

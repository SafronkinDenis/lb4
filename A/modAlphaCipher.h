/**
 * @file modAlphaCipher.h
 * @author Студент группы 25ПИ1
 * @version 1.0
 * @date 11.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл модуля шифрования Гронсфельда
 * @details Модуль реализует шифрование русскоязычных сообщений
 *          методом Гронсфельда для русского алфавита из 33 букв.
 */

#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

/**
 * @brief Класс-исключение для ошибок модуля шифрования Гронсфельда
 * @details Наследуется от std::invalid_argument. Возбуждается при
 *          некорректном ключе, пустом тексте или недопустимых символах.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения из строки
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор исключения из C-строки
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg) {}
};

/**
 * @brief Шифрование русскоязычных сообщений методом Гронсфельда
 * @details Ключ устанавливается в конструкторе. Методы encrypt() и decrypt()
 *          многократно работают с одним и тем же ключом. Алфавит — 33 русские
 *          буквы включая Ё. Каждая буква имеет номер от 0 до 32.
 *          Зашифрование: сложение номера символа текста с номером символа ключа
 *          по модулю 33. Расшифрование: вычитание ключа по модулю 33.
 * @warning Реализация только для русского языка
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит по порядку (33 буквы)
    std::map<wchar_t, unsigned> alphaNum;   ///< Ассоциативный массив «номер по символу»
    std::vector<unsigned> key;              ///< Ключ в числовом виде
    static constexpr unsigned MAX_KEY_LEN = 100; ///< Максимальная длина ключа

    /**
     * @brief Преобразование строки в числовой вектор
     * @param s Строка из прописных русских букв
     * @return Вектор номеров символов в алфавите
     */
    std::vector<unsigned> convert(const std::wstring& s);

    /**
     * @brief Преобразование числового вектора в строку
     * @param v Вектор номеров символов
     * @return Строка из прописных русских букв
     */
    std::wstring convert(const std::vector<unsigned>& v);

    /**
     * @brief Валидация и нормализация ключа
     * @param s Исходная строка ключа
     * @return Ключ из прописных русских букв
     * @throw cipher_error если ключ пустой
     * @throw cipher_error если ключ длиннее 100 символов
     * @throw cipher_error если в ключе есть недопустимые символы
     * @throw cipher_error если ключ вырожденный (более половины символов А)
     */
    std::wstring getValidKey(const std::wstring& s);

    /**
     * @brief Валидация и нормализация открытого текста
     * @param s Исходный открытый текст
     * @return Текст из прописных русских букв без не-букв
     * @throw cipher_error если после удаления не-букв текст пустой
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /**
     * @brief Валидация зашифрованного текста
     * @param s Исходный зашифрованный текст
     * @return Тот же текст без изменений
     * @throw cipher_error если текст пустой
     * @throw cipher_error если есть символы, отличные от прописных русских букв
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modAlphaCipher() = delete; ///< Запрет конструктора без ключа

    /**
     * @brief Конструктор для установки ключа
     * @param skey Строка ключа из русских букв
     * @throw cipher_error если ключ некорректен
     */
    explicit modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифрование открытого текста
     * @param open_text Открытый текст. Строчные символы автоматически
     *        преобразуются к прописным. Все не-буквы удаляются.
     * @return Зашифрованная строка из прописных русских букв
     * @throw cipher_error если текст пустой или не содержит русских букв
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифрование зашифрованного текста
     * @param cipher_text Зашифрованный текст. Должен содержать только
     *        прописные русские буквы.
     * @return Расшифрованная строка из прописных русских букв
     * @throw cipher_error если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};v

/**
 * @file modeBetaCipher.h
 * @author Студент группы 25ПИ1
 * @version 1.0
 * @date 11.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл модуля шифрования табличной маршрутной перестановки
 * @details Модуль реализует шифрование русскоязычных сообщений методом
 *          табличной маршрутной перестановки. Ключ — количество столбцов таблицы.
 */

#pragma once
#include <string>
#include <stdexcept>

/**
 * @brief Класс-исключение для ошибок модуля маршрутной перестановки
 * @details Наследуется от std::invalid_argument. Возбуждается при
 *          некорректном ключе, пустом тексте, недопустимых символах
 *          или вырожденной перестановке.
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
 * @brief Шифр табличной маршрутной перестановки
 * @details Ключ — количество столбцов таблицы (от 2 до 100).
 *          Маршрут записи: по горизонтали слева направо, сверху вниз.
 *          Маршрут считывания: сверху вниз, справа налево.
 *          Открытый текст нормализуется: строчные буквы переводятся
 *          в прописные, все не-буквы удаляются.
 * @warning Реализация только для русского языка
 */
class modeBetaCipher {
private:
    unsigned cols;                                  ///< Количество столбцов таблицы (ключ)
    static constexpr unsigned MIN_KEY = 2;          ///< Минимально допустимый ключ
    static constexpr unsigned MAX_KEY = 100;        ///< Максимально допустимый ключ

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

    /**
     * @brief Проверка невырожденности перестановки
     * @param n Длина текста
     * @throw cipher_error если текст короче ключа (перестановка вырождается
     *        в переворот строки)
     */
    void checkUsefulPermutation(unsigned n) const;

public:
    modeBetaCipher() = delete; ///< Запрет конструктора без ключа

    /**
     * @brief Конструктор для установки ключа
     * @param key Количество столбцов таблицы (от 2 до 100)
     * @throw cipher_error если ключ меньше 2 или больше 100
     */
    explicit modeBetaCipher(unsigned key);

    /**
     * @brief Зашифрование открытого текста
     * @param text Открытый текст. Строчные символы автоматически
     *        преобразуются к прописным. Все не-буквы удаляются.
     * @return Зашифрованная строка из прописных русских букв
     * @throw cipher_error если текст пустой, не содержит русских букв
     *        или короче ключа
     */
    std::wstring encrypt(const std::wstring& text);

    /**
     * @brief Расшифрование зашифрованного текста
     * @param text Зашифрованный текст. Должен содержать только
     *        прописные русские буквы.
     * @return Расшифрованная строка из прописных русских букв
     * @throw cipher_error если текст пустой, содержит недопустимые символы
     *        или короче ключа
     */
    std::wstring decrypt(const std::wstring& text);
};

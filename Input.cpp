#include "Input.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <chrono>

using namespace std;

bool readInt(const string& prompt, int& value,
             int minValue, int maxValue)
{
    string line;

    while (true)
    {
        cout << prompt;

        if (!getline(cin, line))
        {
            return false;
        }

        istringstream stream(line);
        char extra;

        if (stream >> value && !(stream >> extra) &&
            value >= minValue && value <= maxValue)
        {
            return true;
        }

        cout << "Ошибка: введите целое число от "
             << minValue << " до " << maxValue << "." << endl;
    }
}

bool readPrice(const string& prompt, string& value)
{
    while (true)
    {
        cout << prompt;

        if (!getline(cin, value))
        {
            return false;
        }

        replace(value.begin(), value.end(), ',', '.');

        int integerDigits = 0;
        int fractionalDigits = 0;
        bool hasPoint = false;
        bool valid = true;
        bool positive = false;

        // Проверяем формат денежного значения
        for (char symbol : value)
        {
            if (symbol >= '0' && symbol <= '9')
            {
                if (hasPoint)
                {
                    fractionalDigits++;
                }
                else
                {
                    integerDigits++;
                }

                if (symbol != '0')
                {
                    positive = true;
                }
            }
            else if (symbol == '.' && !hasPoint)
            {
                hasPoint = true;
            }
            else
            {
                valid = false;
                break;
            }
        }

        if (valid && integerDigits >= 1 &&
            integerDigits <= 8 && fractionalDigits <= 2 &&
            (!hasPoint || fractionalDigits > 0) && positive)
        {
            return true;
        }

        cout << "Ошибка: введите положительную цену "
             << "не более 99999999.99 с точностью "
             << "до двух знаков после запятой." << endl;
    }
}

bool readString(const string& prompt, string& value)
{
    while (true)
    {
        cout << prompt;

        if (!getline(cin, value))
        {
            return false;
        }

        size_t first = value.find_first_not_of(" \t\r\n");

        if (first != string::npos)
        {
            size_t last = value.find_last_not_of(" \t\r\n");
            value = value.substr(first, last - first + 1);
            return true;
        }

        cout << "Ошибка: строка не должна быть пустой." << endl;
    }
}

bool readPhone(const string& prompt, string& phone)
{
    while (true)
    {
        if (!readString(prompt, phone))
        {
            return false;
        }

        bool valid = phone.size() == 12 && phone[0] == '+';

        if (valid)
        {
            for (size_t i = 1; i < phone.size(); i++)
            {
                if (phone[i] < '0' || phone[i] > '9')
                {
                    valid = false;
                    break;
                }
            }
        }

        if (valid)
        {
            return true;
        }

        cout << "Ошибка: введите номер телефона "
             << "в формате +79130000000." << endl;
    }
}

bool readDate(const string& prompt, string& date)
{
    while (true)
    {
        cout << prompt;

        if (!getline(cin, date))
        {
            return false;
        }

        bool valid = date.size() == 10 &&
                     date[4] == '-' && date[7] == '-';

        if (valid)
        {
            for (size_t i = 0; i < date.size(); i++)
            {
                if (i == 4 || i == 7)
                {
                    continue;
                }

                if (date[i] < '0' || date[i] > '9')
                {
                    valid = false;
                    break;
                }
            }
	    }

        if (valid)
        {
            int year = stoi(date.substr(0, 4));
            int month = stoi(date.substr(5, 2));
            int day = stoi(date.substr(8, 2));

            chrono::year_month_day calendarDate{
                chrono::year(year),
                chrono::month(static_cast<unsigned int>(month)),
                chrono::day(static_cast<unsigned int>(day))
            };

            if (year >= 1 && calendarDate.ok())
            {
                return true;
            }
        }

        cout << "Ошибка: введите существующую дату "
             << "в формате ГГГГ-ММ-ДД." << endl;
    }
}

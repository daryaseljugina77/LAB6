#include "Database.h"
#include "Input.h"
#include "Queries.h"

#include <iostream>
#include <string>

using namespace std;

void printMenu() {
    cout << "\n===== Цветочный магазин =====\n";
    cout << "1. Просмотр ассортимента\n";
    cout << "2. Поиск цветов по цене\n";
    cout << "3. Покупатели и их покупки\n";
    cout << "4. Количество видов цветов по категориям\n";
    cout << "5. Покупатели с несколькими покупками\n";
    cout << "6. Выручка за заданный период\n";
    cout << "7. Цветы дороже средней цены\n";
    cout << "8. Добавление покупателя\n";
    cout << "9. Изменение цены цветка\n";
    cout << "10. Удаление покупателя без покупок\n";
    cout << "0. Выход\n";
}

int main() {
    string password;

    cout << "Введите пароль для подключения к БД: ";
    if (!getline(cin, password)) {
        return 0;
    }

    Database db(password);

    if (!db.isConnected()) {
        return 1;
    }

    cout << "Подключение к базе данных выполнено успешно.\n";

    while (true) {
        printMenu();

        int choice;

        if (!readInt("Выберите пункт меню: ", choice, 0, 10)) {
            break;
        }

        if (choice == 0) {
            break;
        }

        executeQuery(db, choice);
    }

    cout << "Работа программы завершена.\n";

    return 0;
}

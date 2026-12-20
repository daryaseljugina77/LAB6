#include "Queries.h"
#include "Input.h"

#include <iostream>
#include <string>
#include <climits>

using namespace std;

void executeQuery(const Database& db, int choice) {
    switch (choice) {
        case 1:
            db.execute(R"(
                SELECT f.flower_id AS "Код",
                       f.name AS "Цветок",
                       f.color AS "Цвет",
                       c.name AS "Категория",
                       s.name AS "Поставщик",
                       f.price AS "Цена"
                FROM flowers f
                INNER JOIN categories c
                    ON f.category_id = c.category_id
                INNER JOIN suppliers s
                    ON f.supplier_id = s.supplier_id
                ORDER BY f.flower_id;
            )");
            break;

        case 2: {
            string minPrice, maxPrice;

            if (!readPrice("Минимальная цена: ", minPrice) ||
                !readPrice("Максимальная цена: ", maxPrice)) {
                return;
            }

            if (stod(minPrice) > stod(maxPrice)) {
                cout << "Ошибка: минимальная цена больше максимальной.\n";
                return;
            }

            db.execute(R"(
                SELECT flower_id AS "Код",
                       name AS "Цветок",
                       color AS "Цвет",
                       price AS "Цена"
                FROM flowers
                WHERE price BETWEEN $1 AND $2
                ORDER BY price;
            )", {minPrice, maxPrice});
            break;
        }

        case 3:
            db.execute(R"(
                SELECT c.customer_id AS "Код покупателя",
                       c.full_name AS "Покупатель",
                       f.name AS "Цветок",
                       s.quantity AS "Количество",
                       s.sale_date AS "Дата продажи"
                FROM customers c
                LEFT JOIN sales s
                    ON c.customer_id = s.customer_id
                LEFT JOIN flowers f
                    ON s.flower_id = f.flower_id
                ORDER BY c.customer_id, s.sale_date;
            )");
            break;

        case 4:
            db.execute(R"(
                SELECT c.name AS "Категория",
                       COUNT(f.flower_id) AS "Количество видов"
                FROM flowers f
                RIGHT JOIN categories c
                    ON f.category_id = c.category_id
                GROUP BY c.category_id, c.name
                ORDER BY c.name;
            )");
            break;

        case 5:
            db.execute(R"(
                SELECT c.full_name AS "Покупатель",
                       COUNT(s.sale_id) AS "Количество покупок"
                FROM customers c
                INNER JOIN sales s
                    ON c.customer_id = s.customer_id
                GROUP BY c.customer_id, c.full_name
                HAVING COUNT(s.sale_id) > 1
                ORDER BY COUNT(s.sale_id) DESC;
            )");
            break;

        case 6: {
            string startDate, endDate;

            if (!readDate("Начальная дата (ГГГГ-ММ-ДД): ", startDate) ||
                !readDate("Конечная дата (ГГГГ-ММ-ДД): ", endDate)) {
                return;
            }

            if (startDate > endDate) {
                cout << "Ошибка: начальная дата позже конечной.\n";
                return;
            }

            db.execute(R"(
                SELECT f.name AS "Цветок",
                       SUM(s.quantity) AS "Продано",
                       SUM(s.quantity * s.unit_price) AS "Выручка"
                FROM sales s
                INNER JOIN flowers f
                    ON s.flower_id = f.flower_id
                WHERE s.sale_date BETWEEN $1 AND $2
                GROUP BY f.flower_id, f.name
                ORDER BY SUM(s.quantity * s.unit_price) DESC;
            )", {startDate, endDate});
            break;
        }

        case 7:
            db.execute(R"(SELECT flower_id AS "Код",
                       name AS "Цветок",
                       price AS "Цена"
                FROM flowers
                WHERE price > (
                    SELECT AVG(price)
                    FROM flowers
                )
                ORDER BY price DESC;
            )");
            break;

        case 8: {
            string fullName, phone;

            if (!readString("ФИО покупателя: ", fullName) ||
                !readPhone("Номер телефона: ", phone)) {
                return;
            }

            db.execute(R"(
                INSERT INTO customers (full_name, phone)
                VALUES ($1, $2)
                RETURNING customer_id AS "Код",
                          full_name AS "Покупатель",
                          phone AS "Телефон";
            )", {fullName, phone});
            break;
        }

        case 9: {
            int id;
            string price;

            if (!readInt("Код цветка: ", id, 1, INT_MAX) ||
                !readPrice("Новая цена: ", price)) {
                return;
            }

            db.execute(R"(
                UPDATE flowers
                SET price = $1
                WHERE flower_id = $2
                RETURNING flower_id AS "Код",
                          name AS "Цветок",
                          price AS "Новая цена";
            )", {price, to_string(id)});
            break;
        }

        case 10: {
            int id;

            if (!readInt("Код покупателя: ", id, 1, INT_MAX)) {
                return;
            }

            db.execute(R"(
                DELETE FROM customers
                WHERE customer_id = $1
                  AND NOT EXISTS (
                      SELECT 1
                      FROM sales
                      WHERE sales.customer_id = customers.customer_id
                  )
                RETURNING customer_id AS "Код",
                          full_name AS "Удалённый покупатель";
            )", {to_string(id)});
            break;
        }

        default:
            cout << "Ошибка: неверный номер запроса.\n";
    }
}

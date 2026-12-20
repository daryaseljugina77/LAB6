#include "Database.h"
#include <iostream>

using namespace std;

Database::Database(const string& password)
    : connection(nullptr)
{
    const char* keywords[] = {
        "host", "port", "dbname", "user",
        "password", "connect_timeout", nullptr
    };

    const char* values[] = {
        "localhost", "5432", "flower_shop", "flower_user",
        password.c_str(), "5", nullptr
    };

    connection = PQconnectdbParams(keywords, values, 0);

    if (!isConnected())
    {
        cerr << "Ошибка подключения к базе данных." << endl;
        return;
    }

    if (PQsetClientEncoding(connection, "UTF8") != 0)
    {
        cerr << "Ошибка установки кодировки UTF8." << endl;
        PQfinish(connection);
        connection = nullptr;
    }
}

Database::~Database()
{
    if (connection != nullptr)
    {
        PQfinish(connection);
    }
}

bool Database::isConnected() const
{
    return connection != nullptr &&
           PQstatus(connection) == CONNECTION_OK;
}

bool Database::execute(
    const string& query,
    const vector<string>& params
) const
{
    if (!isConnected())
    {
        cerr << "Нет соединения с базой данных." << endl;
        return false;
    }

    // Передаём параметры отдельно от текста запроса
    vector<const char*> values;

    for (const string& param : params)
    {
        values.push_back(param.c_str());
    }

    PGresult* result = PQexecParams(
        connection,
        query.c_str(),
        static_cast<int>(values.size()),
        nullptr,
        values.empty() ? nullptr : values.data(),
        nullptr,
        nullptr,
        0
    );

    if (result == nullptr)
    {
        cerr << "Не удалось выполнить запрос." << endl;
        return false;
    }

    ExecStatusType status = PQresultStatus(result);

    if (status == PGRES_TUPLES_OK)
    {
        printResult(result);
    }
    else if (status == PGRES_COMMAND_OK)
    {
        cout << "Запрос успешно выполнен." << endl;
        cout << "Количество изменённых записей: "
             << PQcmdTuples(result) << endl;
    }
    else
    {
        const char* errorCode = PQresultErrorField(
            result, PG_DIAG_SQLSTATE
        );

        string code = errorCode != nullptr ? errorCode : "";

        cerr << "Ошибка выполнения запроса: ";

        if (code == "23505")
        {
            cerr << "такая запись уже существует.";
        }
        else if (code == "23503")
        {
            cerr << "нарушена связь между таблицами.";
        }
        else if (code == "23514")
        {
            cerr << "значение не соответствует ограничениям.";
        }
        else if (code == "23502")
        {
            cerr << "обязательное поле не заполнено.";
        }
        else if (code == "22001")
        {
            cerr << "превышена допустимая длина строки.";
        }
        else if (code == "22003")
        {
            cerr << "число выходит за допустимые пределы.";
        }
        else if (code == "22P02")
        {
            cerr << "некорректное значение.";
        }
        else if (code == "22007" || code == "22008")
        {
            cerr << "некорректная дата.";
        }
        else
        {
            cerr << "ошибка базы данных.";

            if (!code.empty())
            {
                cerr << " Код ошибки: " << code;
            }
        }

        cerr << endl;

        PQclear(result);
        return false;
    }

    PQclear(result);
    return true;
}

void Database::printResult(PGresult* result) const
{
    int rows = PQntuples(result);
    int columns = PQnfields(result);

    if (rows == 0)
    {
        cout << "Записи не найдены." << endl;
        return;
    }

    for (int i = 0; i < rows; i++)
    {
        cout << "\nЗапись " << i + 1 << ":" << endl;

        for (int j = 0; j < columns; j++)
        {
            cout << PQfname(result, j) << ": ";

            if (PQgetisnull(result, i, j))
            {
                cout << "Нет данных";
            }
	    else
            {
                cout << PQgetvalue(result, i, j);
            }

            cout << endl;
        }
    }

    cout << "\nКоличество записей: " << rows << endl;
}

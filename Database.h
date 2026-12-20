#ifndef DATABASE_H
#define DATABASE_H

#include <libpq-fe.h>
#include <string>
#include <vector>

class Database
{
private:
    PGconn* connection;

    void printResult(PGresult* result) const;

public:
    explicit Database(const std::string& password);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool isConnected() const;

    bool execute(
        const std::string& query,
        const std::vector<std::string>& params = {}
    ) const;
};

#endif

#ifndef CODECOACH_PROBLEM_REPOSITORY_H
#define CODECOACH_PROBLEM_REPOSITORY_H

#include <vector>
#include <optional>
#include <string>

// Headers del driver C++ de MongoDB
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>
#include <mongocxx/database.hpp>
#include <mongocxx/collection.hpp>

#include "Problem.h"

class ProblemRepository {
public:
    ProblemRepository(const std::string& uri,
                      const std::string& dbName,
                      const std::string& collName);

    Problem insert(const Problem& p);

    std::optional<Problem> findById(const std::string& id);
    std::vector<Problem>   findAll(int limit = 50);

    // NUEVOS:
    std::vector<Problem>   findByCategory(const std::string& category, int limit = 50);
    std::optional<Problem> randomByCategory(const std::string& category);

private:
    mongocxx::client     client_;
    mongocxx::database   db_;
    mongocxx::collection coll_;
};

#endif // CODECOACH_PROBLEM_REPOSITORY_H

#include "ProblemRepository.h"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/array.hpp>
#include <bsoncxx/types.hpp>
#include <bsoncxx/oid.hpp>
#include <mongocxx/options/find.hpp>

#include <random>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;
using bsoncxx::builder::basic::array;

ProblemRepository::ProblemRepository(const std::string& uri,
                                     const std::string& dbName,
                                     const std::string& collName)
    : client_{ mongocxx::uri{uri} }
{
    db_   = client_[dbName];
    coll_ = db_[collName];
}

Problem ProblemRepository::insert(const Problem& p) {
    auto doc = problemToBson(p);
    auto result = coll_.insert_one(doc.view());

    Problem stored = p;

    if (result && result->inserted_id().type() == bsoncxx::type::k_oid) {
        stored.id = result->inserted_id().get_oid().value.to_string();
    }
    return stored;
}

std::optional<Problem> ProblemRepository::findById(const std::string& id) {
    auto filter = make_document(kvp("_id", bsoncxx::oid{id}));

    auto maybe_doc = coll_.find_one(filter.view());
    if (!maybe_doc) return std::nullopt;

    return bsonToProblem(maybe_doc->view());
}

std::vector<Problem> ProblemRepository::findAll(int limit) {
    std::vector<Problem> out;

    mongocxx::options::find opts;
    opts.limit(limit);

    auto cursor = coll_.find({}, opts);
    for (auto&& doc : cursor) {
        out.push_back(bsonToProblem(doc));
    }
    return out;
}

// Buscar problemas donde categories contiene "category"
std::vector<Problem> ProblemRepository::findByCategory(const std::string& category, int limit) {
    std::vector<Problem> out;

    // Construimos el array [$category]
    array arr;
    arr.append(category);

    auto filter = make_document(
        kvp("categories",
            make_document(
                kvp("$in", arr)
            ))
    );

    mongocxx::options::find opts;
    opts.limit(limit);

    auto cursor = coll_.find(filter.view(), opts);
    for (auto&& doc : cursor) {
        out.push_back(bsonToProblem(doc));
    }
    return out;
}

// Elegir uno al azar de esa categoría
std::optional<Problem> ProblemRepository::randomByCategory(const std::string& category) {
    auto list = findByCategory(category, 100); // hasta 100 problemas de esa categoría

    if (list.empty()) return std::nullopt;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<std::size_t> dist(0, list.size() - 1);

    return list[dist(gen)];
}

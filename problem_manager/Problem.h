#ifndef CODECOACH_PROBLEM_H
#define CODECOACH_PROBLEM_H

#include <string>
#include <vector>

// --- BSON / BSONCXX ---
#include <bsoncxx/document/view.hpp>
#include <bsoncxx/document/value.hpp>
#include <bsoncxx/document/element.hpp>
#include <bsoncxx/array/element.hpp>
#include <bsoncxx/array/view.hpp>
#include <bsoncxx/types.hpp>
#include <bsoncxx/oid.hpp>

// Builders básicos (document + array + kvp)
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/array.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>

struct TestCase {
    std::string input;
    std::string expectedOutput;
};

struct Problem {
    std::string id;          // _id de Mongo (ObjectId en string)
    std::string title;
    std::string statement;
    std::string difficulty;  // "Easy", "Medium", "Hard"
    std::vector<std::string> tags;
    std::vector<std::string> categories;
    std::vector<TestCase>    tests;
};

// =====================================================
//  Problem -> BSON
// =====================================================

inline bsoncxx::document::value problemToBson(const Problem& p) {
    using bsoncxx::builder::basic::kvp;
    using bsoncxx::builder::basic::make_document;
    using bsoncxx::builder::basic::array;

    array tags_arr;
    for (const auto& t : p.tags) {
        tags_arr.append(t);
    }

    array cats_arr;
    for (const auto& c : p.categories) {
        cats_arr.append(c);
    }

    array tests_arr;
    for (const auto& t : p.tests) {
        tests_arr.append(
            make_document(
                kvp("input", t.input),
                kvp("expectedOutput", t.expectedOutput)
            )
        );
    }

    if (p.id.empty()) {
        return make_document(
            kvp("title", p.title),
            kvp("statement", p.statement),
            kvp("difficulty", p.difficulty),
            kvp("tags", tags_arr),
            kvp("categories", cats_arr),
            kvp("tests", tests_arr)
        );
    } else {
        return make_document(
            kvp("_id", bsoncxx::oid{p.id}),
            kvp("title", p.title),
            kvp("statement", p.statement),
            kvp("difficulty", p.difficulty),
            kvp("tags", tags_arr),
            kvp("categories", cats_arr),
            kvp("tests", tests_arr)
        );
    }
}

// =====================================================
//  BSON -> Problem
// =====================================================

inline Problem bsonToProblem(const bsoncxx::document::view& v) {
    Problem p;

    auto get_string_field = [&](const char* key, std::string& out) {
        auto e = v[key];
        if (e && e.type() == bsoncxx::type::k_string) {
            // value es string_view → lo convertimos a std::string
            out = std::string(e.get_string().value);
        }
    };

    // id
    if (auto id_elem = v["_id"]) {
        if (id_elem.type() == bsoncxx::type::k_oid) {
            p.id = id_elem.get_oid().value.to_string();
        }
    }

    get_string_field("title", p.title);
    get_string_field("statement", p.statement);
    get_string_field("difficulty", p.difficulty);

    // tags
    if (auto e = v["tags"]; e && e.type() == bsoncxx::type::k_array) {
        bsoncxx::array::view av = e.get_array().value;
        for (auto&& t : av) {
            if (t.type() == bsoncxx::type::k_string) {
                p.tags.push_back(std::string(t.get_string().value));
            }
        }
    }

    // categories
    if (auto e = v["categories"]; e && e.type() == bsoncxx::type::k_array) {
        bsoncxx::array::view av = e.get_array().value;
        for (auto&& c : av) {
            if (c.type() == bsoncxx::type::k_string) {
                p.categories.push_back(std::string(c.get_string().value));
            }
        }
    }

    // tests
    if (auto e = v["tests"]; e && e.type() == bsoncxx::type::k_array) {
        bsoncxx::array::view av = e.get_array().value;
        for (auto&& tdoc : av) {
            if (tdoc.type() == bsoncxx::type::k_document) {
                TestCase tc;
                auto tv = tdoc.get_document().view();

                if (auto ie = tv["input"]; ie && ie.type() == bsoncxx::type::k_string) {
                    tc.input = std::string(ie.get_string().value);
                }
                if (auto oe = tv["expectedOutput"]; oe && oe.type() == bsoncxx::type::k_string) {
                    tc.expectedOutput = std::string(oe.get_string().value);
                }

                p.tests.push_back(std::move(tc));
            }
        }
    }

    return p;
}

#endif // CODECOACH_PROBLEM_H

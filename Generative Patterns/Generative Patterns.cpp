#include <string>
#include <vector>
#include <utility>
#include <cassert>
#include <iostream>

class SqlSelectQueryBuilder {
private:
    std::vector<std::string> columns;
    std::string table;
    std::vector<std::pair<std::string, std::string>> whereConditions;

public:
    SqlSelectQueryBuilder() = default;

    SqlSelectQueryBuilder& AddColumn(const std::string& column) {
        columns.push_back(column);
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& table) {
        this->table = table;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& column, const std::string& value) {
        whereConditions.emplace_back(column, value);
        return *this;
    }

    std::string BuildQuery() const {
        std::string query = "SELECT ";

        
        if (columns.empty()) {
            query += "*";
        }
        else {
            for (size_t i = 0; i < columns.size(); ++i) {
                if (i > 0) query += ", ";
                query += columns[i];
            }
        }

        
        if (!table.empty()) {
            query += " FROM " + table;
        }

        
        if (!whereConditions.empty()) {
            query += " WHERE ";
            for (size_t i = 0; i < whereConditions.size(); ++i) {
                if (i > 0) query += " AND ";
                query += whereConditions[i].first + "=" + whereConditions[i].second;
            }
        }

        query += ";";
        return query;
    }
};

int main() {
    // Тест 1: Проверка базового функционала
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name").AddColumn("phone");
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42").AddWhere("name", "John");

    std::string expected = "SELECT name, phone FROM students WHERE id=42 AND name=John;";
    assert(query_builder.BuildQuery() == expected);

    // Тест 2: Проверка порядка вызовов
    SqlSelectQueryBuilder query_builder2;
    query_builder2.AddFrom("users");
    query_builder2.AddWhere("age", "25");
    query_builder2.AddColumn("login");

    std::string expected2 = "SELECT login FROM users WHERE age=25;";
    assert(query_builder2.BuildQuery() == expected2);

    // Тест 3: Проверка отсутствия столбцов (должен быть *)
    SqlSelectQueryBuilder query_builder3;
    query_builder3.AddFrom("products");
    query_builder3.AddWhere("available", "true");

    std::string expected3 = "SELECT * FROM products WHERE available=true;";
    assert(query_builder3.BuildQuery() == expected3);

    // Тест 4: Проверка перезаписи таблицы
    SqlSelectQueryBuilder query_builder4;
    query_builder4.AddFrom("old_table");
    query_builder4.AddFrom("new_table");

    std::string expected4 = "SELECT * FROM new_table;";
    assert(query_builder4.BuildQuery() == expected4);

    // Тест 5: Проверка запроса без условий WHERE
    SqlSelectQueryBuilder query_builder5;
    query_builder5.AddColumn("*");
    query_builder5.AddFrom("test_table");

    std::string expected5 = "SELECT * FROM test_table;";
    assert(query_builder5.BuildQuery() == expected5);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}
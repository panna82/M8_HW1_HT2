#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

class SqlSelectQueryBuilder
{
private:
    std::string table_name;
    std::vector<std::string> column_name;
    std::map<std::string, std::string> condition;

public:
    SqlSelectQueryBuilder() : table_name(""), column_name({}), condition({}) {}

    SqlSelectQueryBuilder& AddColumn(const std::string& column) {
        column_name.push_back(column);
        return *this;
    }

    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept {
        for (const auto& column : columns) {
            this->column_name.push_back(column);
        }
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& table) {
        table_name = (table);
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& column, const std::string& value) {
        condition[(column)] = (value);
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept {
        for (const auto& pair : kv) {
            condition[(pair.first)] = (pair.second);
        }
        return *this;
    }

    std::string BuildQuery() const {
        std::ostringstream query_txt;

        query_txt << "SELECT ";
        if (column_name.empty()) {
            query_txt << "*";
        }
        else {
            for (size_t i = 0; i < column_name.size(); ++i) {
                if (i != 0) {
                    query_txt << ", ";
                }
                query_txt << column_name[i];
            }
        }

        if (!table_name.empty()) {
            query_txt << " FROM " << table_name;
        }
        else {
            throw std::runtime_error("Table name is not specified.");
        }

        if (!condition.empty()) {
            query_txt << " WHERE ";
            size_t i = 0;
            for (const auto& con : condition) {
                if (i != 0) {
                    query_txt << " AND ";
                }
                query_txt << con.first << "=" << con.second;
                ++i;
            }
        }

        query_txt << ";";
        return query_txt.str();
    }
};


int main() {
    SqlSelectQueryBuilder query_builder;

    query_builder.AddColumns({ "name", "phone", "email" });

    query_builder.AddFrom("student");

    std::map<std::string, std::string> whereConditions = {
        {"id", "42"},
        {"name", "John"},
        {"age", "20"}
    };

    query_builder.AddWhere(whereConditions);

    std::string query = query_builder.BuildQuery();
    std::cout << query << std::endl;

    return 0;
}

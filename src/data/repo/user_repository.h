#pragma once

#include "../entities/user.h"
#include <vector>
#include <optional>
#include <string>

// Forward declaration for SQLite::Database
namespace SQLite
{
    class Database;
}

namespace Aura::Data
{
    class UserRepository
    {
    public:
        explicit UserRepository(SQLite::Database& db);

        bool create(const Aura::User& user);
        std::optional<Aura::User> getById(int userId);
        std::optional<Aura::User> getByUsername(const std::string& username);
        bool update(const Aura::User& user);
        bool remove(int userId);
        std::vector<Aura::User> getAll();

    private:
        SQLite::Database& m_db;
        void setupSchema(); // To create the Users table if it doesn't exist
    };
} // namespace Aura::Data

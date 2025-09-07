#pragma once

#include "../entities/role.h"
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
    class RoleRepository
    {
    public:
        explicit RoleRepository(SQLite::Database& db);

        bool create(const Aura::Role& role);
        std::optional<Aura::Role> getById(int roleId);
        std::optional<Aura::Role> getByName(const std::string& roleName);
        bool update(const Aura::Role& role);
        bool remove(int roleId);
        std::vector<Aura::Role> getAll();

    private:
        SQLite::Database& m_db;
        void setupSchema();
    };
} // namespace Aura::Data

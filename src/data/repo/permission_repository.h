#pragma once

#include "../entities/permission.h"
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
    class PermissionRepository
    {
    public:
        explicit PermissionRepository(SQLite::Database& db);

        bool create(const Aura::Permission& permission);
        std::optional<Aura::Permission> getById(int permissionId);
        std::optional<Aura::Permission> getByKey(const std::string& permissionKey);
        std::vector<Aura::Permission> getAll();

    private:
        SQLite::Database& m_db;
        void setupSchema();
    };
} // namespace Aura::Data

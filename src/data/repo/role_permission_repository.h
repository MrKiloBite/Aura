#pragma once

#include "../entities/permission.h" // For getPermissionsForRole
#include <vector>
#include <string>

// Forward declaration for SQLite::Database
namespace SQLite
{
    class Database;
}

namespace Aura::Data
{
    class RolePermissionRepository
    {
    public:
        explicit RolePermissionRepository(SQLite::Database& db);

        bool addPermissionToRole(int roleId, int permissionId);
        bool removePermissionFromRole(int roleId, int permissionId);
        std::vector<Aura::Permission> getPermissionsForRole(int roleId);
        bool roleHasPermission(int roleId, int permissionId);

    private:
        SQLite::Database& m_db;
        void setupSchema();
    };
} // namespace Aura::Data

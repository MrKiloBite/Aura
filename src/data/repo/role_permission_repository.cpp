#include "role_permission_repository.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace Aura::Data
{

    // Helper to get current time as string
    static std::string getCurrentTimestamp() {
        const auto now = std::chrono::system_clock::now();
        const auto time_t_now = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf;
        #ifdef _WIN32
            localtime_s(&tm_buf, &time_t_now);
        #else
            localtime_r(&time_t_now, &tm_buf);
        #endif
        std::stringstream ss;
        ss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }

    RolePermissionRepository::RolePermissionRepository(SQLite::Database& db)
        : m_db(db)
    {
        setupSchema();
    }

    void RolePermissionRepository::setupSchema()
    {
        const char* sql = R"(
            CREATE TABLE IF NOT EXISTS RolePermissions (
                RolePermissionID INTEGER PRIMARY KEY AUTOINCREMENT,
                RoleID INTEGER NOT NULL,
                PermissionID INTEGER NOT NULL,
                CreatedAt TEXT NOT NULL,
                FOREIGN KEY (RoleID) REFERENCES Roles(RoleID) ON DELETE CASCADE,
                FOREIGN KEY (PermissionID) REFERENCES Permissions(PermissionID) ON DELETE CASCADE,
                UNIQUE(RoleID, PermissionID)
            );
        )";
        m_db.exec(sql);
    }

    bool RolePermissionRepository::addPermissionToRole(int roleId, int permissionId)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                INSERT INTO RolePermissions (RoleID, PermissionID, CreatedAt)
                VALUES (?, ?, ?);
            )");
            query.bind(1, roleId);
            query.bind(2, permissionId);
            query.bind(3, getCurrentTimestamp());
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            // This will fail if the UNIQUE constraint is violated, which is expected.
            std::cerr << "Error adding permission to role: " << e.what() << std::endl;
            return false;
        }
    }

    bool RolePermissionRepository::removePermissionFromRole(int roleId, int permissionId)
    {
        try
        {
            SQLite::Statement query(m_db, "DELETE FROM RolePermissions WHERE RoleID = ? AND PermissionID = ?;");
            query.bind(1, roleId);
            query.bind(2, permissionId);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error removing permission from role: " << e.what() << std::endl;
            return false;
        }
    }

    std::vector<Aura::Permission> RolePermissionRepository::getPermissionsForRole(int roleId)
    {
        std::vector<Aura::Permission> permissions;
        try
        {
            SQLite::Statement query(m_db, R"(
                SELECT p.PermissionID, p.PermissionKey, p.Description, p.CreatedAt
                FROM Permissions p
                JOIN RolePermissions rp ON p.PermissionID = rp.PermissionID
                WHERE rp.RoleID = ?;
            )");
            query.bind(1, roleId);
            while (query.executeStep())
            {
                Aura::Permission permission;
                permission.PermissionID = query.getColumn("PermissionID").getInt();
                permission.PermissionKey = query.getColumn("PermissionKey").getString();
                permission.Description = query.getColumn("Description").getString();
                permission.CreatedAt = query.getColumn("CreatedAt").getString();
                permissions.push_back(permission);
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting permissions for role: " << e.what() << std::endl;
        }
        return permissions;
    }

    bool RolePermissionRepository::roleHasPermission(int roleId, int permissionId)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT 1 FROM RolePermissions WHERE RoleID = ? AND PermissionID = ?;");
            query.bind(1, roleId);
            query.bind(2, permissionId);
            return query.executeStep(); // Returns true if a row is found, false otherwise
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error checking role permission: " << e.what() << std::endl;
            return false;
        }
    }

} // namespace Aura::Data

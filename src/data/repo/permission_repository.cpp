#include "permission_repository.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <iostream>

namespace Aura::Data
{

    PermissionRepository::PermissionRepository(SQLite::Database& db)
        : m_db(db)
    {
        setupSchema();
    }

    void PermissionRepository::setupSchema()
    {
        const char* sql = R"(
            CREATE TABLE IF NOT EXISTS Permissions (
                PermissionID INTEGER PRIMARY KEY AUTOINCREMENT,
                PermissionKey TEXT UNIQUE NOT NULL,
                Description TEXT NOT NULL,
                CreatedAt TEXT NOT NULL
            );
        )";
        m_db.exec(sql);
    }

    bool PermissionRepository::create(const Aura::Permission& permission)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                INSERT INTO Permissions (PermissionKey, Description, CreatedAt)
                VALUES (?, ?, ?);
            )");
            query.bind(1, permission.PermissionKey);
            query.bind(2, permission.Description);
            query.bind(3, permission.CreatedAt);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error creating permission: " << e.what() << std::endl;
            return false;
        }
    }

    std::optional<Aura::Permission> PermissionRepository::getById(int permissionId)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Permissions WHERE PermissionID = ?;");
            query.bind(1, permissionId);

            if (query.executeStep())
            {
                Aura::Permission permission;
                permission.PermissionID = query.getColumn("PermissionID").getInt();
                permission.PermissionKey = query.getColumn("PermissionKey").getString();
                permission.Description = query.getColumn("Description").getString();
                permission.CreatedAt = query.getColumn("CreatedAt").getString();
                return permission;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting permission by ID: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    std::optional<Aura::Permission> PermissionRepository::getByKey(const std::string& permissionKey)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Permissions WHERE PermissionKey = ?;");
            query.bind(1, permissionKey);

            if (query.executeStep())
            {
                Aura::Permission permission;
                permission.PermissionID = query.getColumn("PermissionID").getInt();
                permission.PermissionKey = query.getColumn("PermissionKey").getString();
                permission.Description = query.getColumn("Description").getString();
                permission.CreatedAt = query.getColumn("CreatedAt").getString();
                return permission;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting permission by key: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    std::vector<Aura::Permission> PermissionRepository::getAll()
    {
        std::vector<Aura::Permission> permissions;
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Permissions;");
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
            std::cerr << "Error getting all permissions: " << e.what() << std::endl;
        }
        return permissions;
    }

} // namespace Aura::Data

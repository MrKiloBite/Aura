#include "role_repository.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <iostream>

namespace Aura::Data
{

    RoleRepository::RoleRepository(SQLite::Database& db)
        : m_db(db)
    {
        setupSchema();
    }

    void RoleRepository::setupSchema()
    {
        const char* sql = R"(
            CREATE TABLE IF NOT EXISTS Roles (
                RoleID INTEGER PRIMARY KEY AUTOINCREMENT,
                RoleName TEXT UNIQUE NOT NULL,
                Description TEXT,
                CreatedAt TEXT NOT NULL,
                UpdatedAt TEXT NOT NULL
            );
        )";
        m_db.exec(sql);
    }

    bool RoleRepository::create(const Aura::Role& role)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                INSERT INTO Roles (RoleName, Description, CreatedAt, UpdatedAt)
                VALUES (?, ?, ?, ?);
            )");
            query.bind(1, role.RoleName);
            if (role.Description.has_value()) {
                query.bind(2, role.Description.value());
            } else {
                query.bind(2); // Bind null
            }
            query.bind(3, role.CreatedAt);
            query.bind(4, role.UpdatedAt);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error creating role: " << e.what() << std::endl;
            return false;
        }
    }

    std::optional<Aura::Role> RoleRepository::getById(int roleId)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Roles WHERE RoleID = ?;");
            query.bind(1, roleId);

            if (query.executeStep())
            {
                Aura::Role role;
                role.RoleID = query.getColumn("RoleID").getInt();
                role.RoleName = query.getColumn("RoleName").getString();
                if (!query.getColumn("Description").isNull()) {
                    role.Description = query.getColumn("Description").getString();
                }
                role.CreatedAt = query.getColumn("CreatedAt").getString();
                role.UpdatedAt = query.getColumn("UpdatedAt").getString();
                return role;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting role by ID: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    std::optional<Aura::Role> RoleRepository::getByName(const std::string& roleName)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Roles WHERE RoleName = ?;");
            query.bind(1, roleName);

            if (query.executeStep())
            {
                Aura::Role role;
                role.RoleID = query.getColumn("RoleID").getInt();
                role.RoleName = query.getColumn("RoleName").getString();
                if (!query.getColumn("Description").isNull()) {
                    role.Description = query.getColumn("Description").getString();
                }
                role.CreatedAt = query.getColumn("CreatedAt").getString();
                role.UpdatedAt = query.getColumn("UpdatedAt").getString();
                return role;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting role by name: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    bool RoleRepository::update(const Aura::Role& role)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                UPDATE Roles SET
                    RoleName = ?, Description = ?, UpdatedAt = ?
                WHERE RoleID = ?;
            )");
            query.bind(1, role.RoleName);
            if (role.Description.has_value()) {
                query.bind(2, role.Description.value());
            } else {
                query.bind(2); // Bind null
            }
            query.bind(3, role.UpdatedAt);
            query.bind(4, role.RoleID);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error updating role: " << e.what() << std::endl;
            return false;
        }
    }

    bool RoleRepository::remove(int roleId)
    {
        try
        {
            SQLite::Statement query(m_db, "DELETE FROM Roles WHERE RoleID = ?;");
            query.bind(1, roleId);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error removing role: " << e.what() << std::endl;
            return false;
        }
    }

    std::vector<Aura::Role> RoleRepository::getAll()
    {
        std::vector<Aura::Role> roles;
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Roles;");
            while (query.executeStep())
            {
                Aura::Role role;
                role.RoleID = query.getColumn("RoleID").getInt();
                role.RoleName = query.getColumn("RoleName").getString();
                if (!query.getColumn("Description").isNull()) {
                    role.Description = query.getColumn("Description").getString();
                }
                role.CreatedAt = query.getColumn("CreatedAt").getString();
                role.UpdatedAt = query.getColumn("UpdatedAt").getString();
                roles.push_back(role);
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting all roles: " << e.what() << std::endl;
        }
        return roles;
    }

} // namespace Aura::Data

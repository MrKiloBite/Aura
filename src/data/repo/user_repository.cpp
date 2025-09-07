#include "user_repository.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <iostream> // For error logging placeholder

namespace Aura::Data
{

    UserRepository::UserRepository(SQLite::Database& db)
        : m_db(db)
    {
        setupSchema();
    }

    void UserRepository::setupSchema()
    {
        // SQL to create the Users table
        const char* sql = R"(
            CREATE TABLE IF NOT EXISTS Users (
                UserID INTEGER PRIMARY KEY AUTOINCREMENT,
                Username TEXT UNIQUE NOT NULL,
                PasswordHash TEXT NOT NULL,
                PasswordSalt TEXT NOT NULL,
                FullName TEXT NOT NULL,
                Email TEXT UNIQUE,
                RoleID INTEGER NOT NULL,
                IsActive INTEGER NOT NULL DEFAULT 1,
                CreatedAt TEXT NOT NULL,
                UpdatedAt TEXT NOT NULL
            );
        )";
        m_db.exec(sql);
    }

    bool UserRepository::create(const Aura::User& user)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                INSERT INTO Users (Username, PasswordHash, PasswordSalt, FullName, Email, RoleID, IsActive, CreatedAt, UpdatedAt)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);
            )");
            query.bind(1, user.Username);
            query.bind(2, user.PasswordHash);
            query.bind(3, user.PasswordSalt);
            query.bind(4, user.FullName);
            if (user.Email.has_value()) {
                query.bind(5, user.Email.value());
            } else {
                query.bind(5); // Bind null
            }
            query.bind(6, user.RoleID);
            query.bind(7, user.IsActive);
            query.bind(8, user.CreatedAt);
            query.bind(9, user.UpdatedAt);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error creating user: " << e.what() << std::endl;
            return false;
        }
    }

    std::optional<Aura::User> UserRepository::getById(int userId)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Users WHERE UserID = ?;");
            query.bind(1, userId);

            if (query.executeStep())
            {
                Aura::User user;
                user.UserID = query.getColumn("UserID").getInt();
                user.Username = query.getColumn("Username").getString();
                user.PasswordHash = query.getColumn("PasswordHash").getString();
                user.PasswordSalt = query.getColumn("PasswordSalt").getString();
                user.FullName = query.getColumn("FullName").getString();
                if (!query.getColumn("Email").isNull()) {
                    user.Email = query.getColumn("Email").getString();
                }
                user.RoleID = query.getColumn("RoleID").getInt();
                user.IsActive = query.getColumn("IsActive").getInt();
                user.CreatedAt = query.getColumn("CreatedAt").getString();
                user.UpdatedAt = query.getColumn("UpdatedAt").getString();
                return user;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting user by ID: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    std::optional<Aura::User> UserRepository::getByUsername(const std::string& username)
    {
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Users WHERE Username = ?;");
            query.bind(1, username);

            if (query.executeStep())
            {
                Aura::User user;
                user.UserID = query.getColumn("UserID").getInt();
                user.Username = query.getColumn("Username").getString();
                user.PasswordHash = query.getColumn("PasswordHash").getString();
                user.PasswordSalt = query.getColumn("PasswordSalt").getString();
                user.FullName = query.getColumn("FullName").getString();
                if (!query.getColumn("Email").isNull()) {
                    user.Email = query.getColumn("Email").getString();
                }
                user.RoleID = query.getColumn("RoleID").getInt();
                user.IsActive = query.getColumn("IsActive").getInt();
                user.CreatedAt = query.getColumn("CreatedAt").getString();
                user.UpdatedAt = query.getColumn("UpdatedAt").getString();
                return user;
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting user by username: " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    bool UserRepository::update(const Aura::User& user)
    {
        try
        {
            SQLite::Statement query(m_db, R"(
                UPDATE Users SET
                    Username = ?, PasswordHash = ?, PasswordSalt = ?, FullName = ?,
                    Email = ?, RoleID = ?, IsActive = ?, UpdatedAt = ?
                WHERE UserID = ?;
            )");
            query.bind(1, user.Username);
            query.bind(2, user.PasswordHash);
            query.bind(3, user.PasswordSalt);
            query.bind(4, user.FullName);
            if (user.Email.has_value()) {
                query.bind(5, user.Email.value());
            } else {
                query.bind(5); // Bind null
            }
            query.bind(6, user.RoleID);
            query.bind(7, user.IsActive);
            query.bind(8, user.UpdatedAt);
            query.bind(9, user.UserID);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error updating user: " << e.what() << std::endl;
            return false;
        }
    }

    bool UserRepository::remove(int userId)
    {
        try
        {
            SQLite::Statement query(m_db, "DELETE FROM Users WHERE UserID = ?;");
            query.bind(1, userId);
            return query.exec() > 0;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error removing user: " << e.what() << std::endl;
            return false;
        }
    }

    std::vector<Aura::User> UserRepository::getAll()
    {
        std::vector<Aura::User> users;
        try
        {
            SQLite::Statement query(m_db, "SELECT * FROM Users;");
            while (query.executeStep())
            {
                Aura::User user;
                user.UserID = query.getColumn("UserID").getInt();
                user.Username = query.getColumn("Username").getString();
                user.PasswordHash = query.getColumn("PasswordHash").getString();
                user.PasswordSalt = query.getColumn("PasswordSalt").getString();
                user.FullName = query.getColumn("FullName").getString();
                if (!query.getColumn("Email").isNull()) {
                    user.Email = query.getColumn("Email").getString();
                }
                user.RoleID = query.getColumn("RoleID").getInt();
                user.IsActive = query.getColumn("IsActive").getInt();
                user.CreatedAt = query.getColumn("CreatedAt").getString();
                user.UpdatedAt = query.getColumn("UpdatedAt").getString();
                users.push_back(user);
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error getting all users: " << e.what() << std::endl;
        }
        return users;
    }

} // namespace Aura::Data

#pragma once

#include <string>
#include <optional>

namespace Aura
{
    struct User
    {
        int UserID;
        std::string Username;
        std::string PasswordHash;
        std::string PasswordSalt;
        std::string FullName;
        std::optional<std::string> Email;
        int RoleID;
        bool IsActive;
        std::string CreatedAt;
        std::string UpdatedAt;
    };
} // namespace Aura

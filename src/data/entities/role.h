#pragma once

#include <string>
#include <optional>

namespace Aura
{
    struct Role
    {
        int RoleID;
        std::string RoleName;
        std::optional<std::string> Description;
        std::string CreatedAt;
        std::string UpdatedAt;
    };
} // namespace Aura

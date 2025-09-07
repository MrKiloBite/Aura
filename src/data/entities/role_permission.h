#pragma once

#include <string>

namespace Aura
{
    struct RolePermission
    {
        int RolePermissionID;
        int RoleID;
        int PermissionID;
        std::string CreatedAt;
    };
} // namespace Aura

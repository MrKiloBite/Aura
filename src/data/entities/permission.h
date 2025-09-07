#pragma once

#include <string>

namespace Aura
{
    struct Permission
    {
        int PermissionID;
        std::string PermissionKey;
        std::string Description;
        std::string CreatedAt;
    };
} // namespace Aura

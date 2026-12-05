#pragma once

#include <string>

inline std::string projectPath(const std::string& relativePath)
{
    return std::string(PROJECT_ROOT) + "/" + relativePath;
}

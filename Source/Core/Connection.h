#pragma once

#include <string>

namespace gtic {

struct Connection {
    std::string id;
    std::string fromNodeId;
    int         fromPortIndex = 0;
    std::string toNodeId;
    int         toPortIndex   = 0;
};

} // namespace gtic

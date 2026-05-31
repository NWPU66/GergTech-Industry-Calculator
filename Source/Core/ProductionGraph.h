#pragma once

#include "RecipeNode.h"
#include "Connection.h"
#include <unordered_map>
#include <vector>
#include <string>

namespace gtic {

class ProductionGraph {
public:
    const RecipeNode* AddNode(std::string name, std::string type);
    bool              RemoveNode(const std::string& id);
    RecipeNode*       GetNode(const std::string& id);
    const RecipeNode* GetNode(const std::string& id) const;

    const Connection* AddConnection(std::string fromNodeId, int fromPort,
                                    std::string toNodeId,   int toPort);
    void              RemoveConnection(const std::string& id);

    auto& GetNodes()                   { return m_nodes; }
    const auto& GetConnections() const { return m_connections; }

private:
    std::unordered_map<std::string, RecipeNode> m_nodes;
    std::vector<Connection>                     m_connections;
    int m_nextNodeId = 0;
    int m_nextConnId = 0;
};

} // namespace gtic

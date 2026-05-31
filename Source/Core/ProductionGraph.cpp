#include "Core/ProductionGraph.h"

#include <set>
#include <algorithm>

namespace gtic {

const RecipeNode* ProductionGraph::AddNode(std::string name, std::string type) {
    RecipeNode node;
    node.id   = "node_" + std::to_string(m_nextNodeId++);
    node.name = std::move(name);
    node.type = std::move(type);

    auto [it, ok] = m_nodes.emplace(node.id, std::move(node));
    return &it->second;
}

bool ProductionGraph::RemoveNode(const std::string& id) {
    auto it = m_nodes.find(id);
    if (it == m_nodes.end()) return false;

    // Remove all connections involving this node
    std::erase_if(m_connections, [&](const Connection& c) {
        return c.fromNodeId == id || c.toNodeId == id;
    });

    m_nodes.erase(it);
    return true;
}

RecipeNode* ProductionGraph::GetNode(const std::string& id) {
    auto it = m_nodes.find(id);
    return it != m_nodes.end() ? &it->second : nullptr;
}

const RecipeNode* ProductionGraph::GetNode(const std::string& id) const {
    auto it = m_nodes.find(id);
    return it != m_nodes.end() ? &it->second : nullptr;
}

const Connection* ProductionGraph::AddConnection(
    std::string fromNodeId, int fromPort,
    std::string toNodeId,   int toPort)
{
    Connection conn;
    conn.id           = "conn_" + std::to_string(m_nextConnId++);
    conn.fromNodeId   = std::move(fromNodeId);
    conn.fromPortIndex = fromPort;
    conn.toNodeId     = std::move(toNodeId);
    conn.toPortIndex  = toPort;

    m_connections.push_back(std::move(conn));
    return &m_connections.back();
}

void ProductionGraph::RemoveConnection(const std::string& id) {
    std::erase_if(m_connections, [&](const Connection& c) {
        return c.id == id;
    });
}

} // namespace gtic

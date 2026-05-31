#pragma once

#include "Core/ProductionGraph.h"

#include <string>

namespace gtic {

struct PendingConnection {
    std::string fromNodeId;
    int         fromPortIndex = -1;
    bool        active        = false;
};

class Application {
public:
    static Application& Instance();

    // Sigleton
    Application(Application&) = delete;
    Application& operator=(Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

    ProductionGraph&       GetGraph()       { return m_graph; }
    const ProductionGraph& GetGraph() const { return m_graph; }

    void        SetSelectedNode(const std::string& id) { m_selectedNodeId = id; }
    const auto& GetSelectedNodeId() const              { return m_selectedNodeId; }
    RecipeNode* GetSelectedNode();

    const RecipeNode* AddNode(const std::string& name, const std::string& type);
    void              RemoveSelectedNode();

    const Connection* AddConnection(const std::string& fromNode, int fromPort,
                                    const std::string& toNode,   int toPort);
    void              RemoveConnection(const std::string& id);

    PendingConnection& GetPendingConnection() { return m_pending; }

private:
    Application() = default;
    ~Application() = default;

    ProductionGraph    m_graph;
    std::string        m_selectedNodeId;
    PendingConnection  m_pending;
};

} // namespace gtic

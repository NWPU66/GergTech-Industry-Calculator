#include "App/Application.h"

namespace gtic {

Application& Application::Instance() {
    static Application app;
    return app;
}

RecipeNode* Application::GetSelectedNode() {
    return m_graph.GetNode(m_selectedNodeId);
}

const RecipeNode* Application::AddNode(const std::string& name, const std::string& type) {
    return m_graph.AddNode(name, type);
}

void Application::RemoveSelectedNode() {
    if (m_selectedNodeId.empty()) return;
    m_graph.RemoveNode(m_selectedNodeId);
    m_selectedNodeId.clear();
}

const Connection* Application::AddConnection(
    const std::string& fromNode, int fromPort,
    const std::string& toNode,   int toPort)
{
    return m_graph.AddConnection(fromNode, fromPort, toNode, toPort);
}

void Application::RemoveConnection(const std::string& id) {
    m_graph.RemoveConnection(id);
}

} // namespace gtic

/*
 * Unit tests for DependencyGraph from DependencyInjectionSystem.h.
 *
 * The DependencyGraph manages service-to-service relationships and provides
 * circular dependency detection and topological sort for initialization order.
 */
#include "test_framework.h"

#include <algorithm>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

// ---- Extracted from SourcePath/DependencyInjectionSystem.h ----
class DependencyGraph {
private:
    std::unordered_map<std::string, std::vector<std::string>> m_dependencies;
    std::unordered_map<std::string, std::vector<std::string>> m_dependents;
    mutable std::mutex m_mutex;

public:
    void AddDependency(const std::string& service, const std::string& dependency) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_dependencies[service].push_back(dependency);
        m_dependents[dependency].push_back(service);
    }

    void RemoveDependency(const std::string& service, const std::string& dependency) {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto& deps = m_dependencies[service];
        deps.erase(std::remove(deps.begin(), deps.end(), dependency), deps.end());
        auto& dependents = m_dependents[dependency];
        dependents.erase(std::remove(dependents.begin(), dependents.end(), service),
                         dependents.end());
    }

    std::vector<std::string> GetDependencies(const std::string& service) const {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_dependencies.find(service);
        return (it != m_dependencies.end()) ? it->second : std::vector<std::string>();
    }

    std::vector<std::string> GetDependents(const std::string& service) const {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_dependents.find(service);
        return (it != m_dependents.end()) ? it->second : std::vector<std::string>();
    }

    bool HasCircularDependency() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::unordered_map<std::string, int> visited;
        std::unordered_map<std::string, int> recursionStack;
        for (const auto& pair : m_dependencies) {
            if (HasCircularDependencyUtil(pair.first, visited, recursionStack))
                return true;
        }
        return false;
    }

    std::vector<std::string> GetInitializationOrder() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::vector<std::string> result;
        std::unordered_map<std::string, int> visited;
        std::unordered_map<std::string, int> recursionStack;
        for (const auto& pair : m_dependencies) {
            if (visited[pair.first] == 0)
                TopologicalSortUtil(pair.first, visited, recursionStack, result);
        }
        return result;
    }

private:
    bool HasCircularDependencyUtil(const std::string& service,
                                   std::unordered_map<std::string, int>& visited,
                                   std::unordered_map<std::string, int>& recursionStack) const {
        visited[service] = 1;
        recursionStack[service] = 1;
        auto it = m_dependencies.find(service);
        if (it != m_dependencies.end()) {
            for (const auto& dep : it->second) {
                if (recursionStack[dep] == 1) return true;
                if (visited[dep] == 0) {
                    if (HasCircularDependencyUtil(dep, visited, recursionStack))
                        return true;
                }
            }
        }
        recursionStack[service] = 0;
        return false;
    }

    void TopologicalSortUtil(const std::string& service,
                             std::unordered_map<std::string, int>& visited,
                             std::unordered_map<std::string, int>& recursionStack,
                             std::vector<std::string>& result) const {
        visited[service] = 1;
        recursionStack[service] = 1;
        auto it = m_dependencies.find(service);
        if (it != m_dependencies.end()) {
            for (const auto& dep : it->second) {
                if (visited[dep] == 0)
                    TopologicalSortUtil(dep, visited, recursionStack, result);
            }
        }
        recursionStack[service] = 0;
        result.push_back(service);
    }
};

// helper
static bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}
static int indexOf(const std::vector<std::string>& v, const std::string& s) {
    auto it = std::find(v.begin(), v.end(), s);
    return (it != v.end()) ? static_cast<int>(it - v.begin()) : -1;
}

// ==================================================================
// Tests
// ==================================================================

TEST(DependencyGraph, empty_graph_no_circular) {
    DependencyGraph g;
    ASSERT_FALSE(g.HasCircularDependency());
}

TEST(DependencyGraph, empty_graph_no_deps) {
    DependencyGraph g;
    auto deps = g.GetDependencies("A");
    ASSERT_EQ(deps.size(), 0u);
}

TEST(DependencyGraph, add_single_dependency) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    auto deps = g.GetDependencies("A");
    ASSERT_EQ(deps.size(), 1u);
    ASSERT_EQ(deps[0], std::string("B"));
}

TEST(DependencyGraph, dependents_tracked) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    auto dependents = g.GetDependents("B");
    ASSERT_EQ(dependents.size(), 1u);
    ASSERT_EQ(dependents[0], std::string("A"));
}

TEST(DependencyGraph, multiple_dependencies) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("A", "C");
    auto deps = g.GetDependencies("A");
    ASSERT_EQ(deps.size(), 2u);
    ASSERT_TRUE(contains(deps, "B"));
    ASSERT_TRUE(contains(deps, "C"));
}

TEST(DependencyGraph, no_circular_in_linear_chain) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("B", "C");
    g.AddDependency("C", "D");
    ASSERT_FALSE(g.HasCircularDependency());
}

TEST(DependencyGraph, detects_direct_circular) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("B", "A");
    ASSERT_TRUE(g.HasCircularDependency());
}

TEST(DependencyGraph, detects_indirect_circular) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("B", "C");
    g.AddDependency("C", "A");
    ASSERT_TRUE(g.HasCircularDependency());
}

TEST(DependencyGraph, detects_self_loop) {
    DependencyGraph g;
    g.AddDependency("A", "A");
    ASSERT_TRUE(g.HasCircularDependency());
}

TEST(DependencyGraph, remove_dependency) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.RemoveDependency("A", "B");
    auto deps = g.GetDependencies("A");
    ASSERT_EQ(deps.size(), 0u);
    auto dependents = g.GetDependents("B");
    ASSERT_EQ(dependents.size(), 0u);
}

TEST(DependencyGraph, remove_breaks_circular) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("B", "A");
    ASSERT_TRUE(g.HasCircularDependency());
    g.RemoveDependency("B", "A");
    ASSERT_FALSE(g.HasCircularDependency());
}

TEST(DependencyGraph, topological_order_linear) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("B", "C");
    auto order = g.GetInitializationOrder();
    // C must come before B, B before A
    int idxA = indexOf(order, "A");
    int idxB = indexOf(order, "B");
    int idxC = indexOf(order, "C");
    ASSERT_NE(idxA, -1);
    ASSERT_NE(idxB, -1);
    ASSERT_NE(idxC, -1);
    ASSERT_GT(idxA, idxB);
    ASSERT_GT(idxB, idxC);
}

TEST(DependencyGraph, topological_order_diamond) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.AddDependency("A", "C");
    g.AddDependency("B", "D");
    g.AddDependency("C", "D");
    auto order = g.GetInitializationOrder();
    int idxA = indexOf(order, "A");
    int idxD = indexOf(order, "D");
    ASSERT_GT(idxA, idxD);
}

TEST(DependencyGraph, multiple_roots) {
    DependencyGraph g;
    g.AddDependency("X", "Z");
    g.AddDependency("Y", "Z");
    auto order = g.GetInitializationOrder();
    int idxX = indexOf(order, "X");
    int idxY = indexOf(order, "Y");
    int idxZ = indexOf(order, "Z");
    ASSERT_GT(idxX, idxZ);
    ASSERT_GT(idxY, idxZ);
}

TEST(DependencyGraph, no_dependencies_returns_empty_order) {
    DependencyGraph g;
    auto order = g.GetInitializationOrder();
    ASSERT_EQ(order.size(), 0u);
}

TEST(DependencyGraph, remove_nonexistent_is_safe) {
    DependencyGraph g;
    g.AddDependency("A", "B");
    g.RemoveDependency("A", "Z"); // Z was never added
    auto deps = g.GetDependencies("A");
    ASSERT_EQ(deps.size(), 1u);
}

int main() { return test::run_all(); }

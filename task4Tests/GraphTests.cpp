#include "pch.h"
#include "CppUnitTest.h"
#include "../task4/Graph.h"
#include <fstream>
#include <filesystem>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace task4Tests {

    // Вспомогательная функция: создаёт временный граф-файл
    static std::wstring CreateTempGraphFile(const std::string& content)
    {
        std::wstring path = L"test_graph_tmp.txt";
        std::ofstream f(path);
        f << content;
        return path;
    }

    TEST_CLASS(GraphTests) {
public:

    TEST_METHOD(LoadGraph_ValidFile_CorrectVertexCount)
    {
        auto path = CreateTempGraphFile("5\n0 1 2\n1 0 3\n2 0\n3 1 4\n4 3\n");
        Graph g;
        g.LoadFromFile(path);
        Assert::AreEqual(5, g.VertexCount());
    }

    TEST_METHOD(BfsLayers_FromVertex0_CorrectLayers)
    {
        // Граф: 0-1-2-3, цепочка
        auto path = CreateTempGraphFile("4\n0 1\n1 0 2\n2 1 3\n3 2\n");
        Graph g;
        g.LoadFromFile(path);

        auto layers = g.BfsLayers(0);

        Assert::AreEqual(4, static_cast<int>(layers.size()));
        Assert::AreEqual(1, static_cast<int>(layers[0].size())); // {0}
        Assert::AreEqual(1, static_cast<int>(layers[1].size())); // {1}
        Assert::AreEqual(1, static_cast<int>(layers[2].size())); // {2}
        Assert::AreEqual(1, static_cast<int>(layers[3].size())); // {3}
    }

    TEST_METHOD(BfsLayers_StarGraph_OneLayer)
    {
        // Звезда: 0 соединён с 1,2,3,4
        auto path = CreateTempGraphFile("5\n0 1 2 3 4\n1 0\n2 0\n3 0\n4 0\n");
        Graph g;
        g.LoadFromFile(path);

        auto layers = g.BfsLayers(0);

        Assert::AreEqual(2, static_cast<int>(layers.size()));
        Assert::AreEqual(4, static_cast<int>(layers[1].size()));
    }

    TEST_METHOD(BfsLayers_InvalidVertex_Throws)
    {
        auto path = CreateTempGraphFile("3\n0 1\n1 0 2\n2 1\n");
        Graph g;
        g.LoadFromFile(path);

        auto fn = [&g]() { g.BfsLayers(99); };
        Assert::ExpectException<std::out_of_range>(fn);
    }

    TEST_METHOD(LoadGraph_InvalidFile_Throws)
    {
        Graph g;
        auto fn = [&g]() { g.LoadFromFile(L"nonexistent_file.txt"); };
        Assert::ExpectException<std::runtime_error>(fn);
    }

    TEST_METHOD(BfsLayers_DisconnectedGraph_NotAllVisited)
    {
        // 0-1, 2-3 — две компоненты
        auto path = CreateTempGraphFile("4\n0 1\n1 0\n2 3\n3 2\n");
        Graph g;
        g.LoadFromFile(path);

        auto layers = g.BfsLayers(0);
        // Вершины 2 и 3 недостижимы — их не будет в слоях
        int total = 0;
        for (auto& l : layers) total += static_cast<int>(l.size());
        Assert::AreEqual(2, total); // только 0 и 1
    }
    };

} // namespace task4Tests
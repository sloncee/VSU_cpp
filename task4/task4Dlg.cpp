#include "pch.h"
#include "task4.h"
#include "task4Dlg.h"
#include "Logger.h"
#include "afxdialogex.h"
#include <stdexcept>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

Ctask4Dlg::Ctask4Dlg(CWnd* pParent)
    : CDialogEx(IDD_TASK4_DIALOG, pParent)
{
}

void Ctask4Dlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_RESULT, m_listResult);
    DDX_Control(pDX, IDC_EDIT_VERTEX, m_editVertex);
    DDX_Control(pDX, IDC_STATIC_STATUS, m_staticStatus);
}

BEGIN_MESSAGE_MAP(Ctask4Dlg, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_LOAD, &Ctask4Dlg::OnBnClickedBtnLoad)
    ON_BN_CLICKED(IDC_BTN_RUN, &Ctask4Dlg::OnBnClickedBtnRun)
    ON_BN_CLICKED(IDC_BTN_SAVE, &Ctask4Dlg::OnBnClickedBtnSave)
END_MESSAGE_MAP()

BOOL Ctask4Dlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    try {
        Logger::Instance().Init(L"task4.log");
        Logger::Instance().Log(LogLevel::INFO, L"Application started");
    }
    catch (const std::exception& e) {
    }

    m_listResult.InsertColumn(0, L"Layer", LVCFMT_LEFT, 80);
    m_listResult.InsertColumn(1, L"Vertices", LVCFMT_LEFT, 400);

    SetStatus(L"Ready. Load a graph file.");
    return TRUE;
}

void Ctask4Dlg::OnBnClickedBtnLoad()
{
    CFileDialog dlg(TRUE, L"txt", nullptr,
        OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
        L"Text Files (*.txt)|*.txt|All Files (*.*)|*.*||");

    if (dlg.DoModal() != IDOK) return;

    m_loadedFilePath = dlg.GetPathName().GetString();

    try {
        m_graph.LoadFromFile(m_loadedFilePath);
        Logger::Instance().Log(LogLevel::INFO,
            L"Graph loaded from: " + m_loadedFilePath +
            L" | Vertices: " + std::to_wstring(m_graph.VertexCount()));

        SetStatus(L"Graph loaded. Vertices: " +
            std::to_wstring(m_graph.VertexCount()));

        m_layers.clear();
        m_listResult.DeleteAllItems();
    }
    catch (const std::exception& e) {
        std::wstring msg(e.what(), e.what() + strlen(e.what()));
        Logger::Instance().Log(LogLevel::ERR, L"Load error: " + msg);
        MessageBox((L"Error loading file:\n" + msg).c_str(),
            L"Error", MB_ICONERROR);
        SetStatus(L"Load failed.");
    }
}

void Ctask4Dlg::OnBnClickedBtnRun()
{
    if (m_graph.VertexCount() == 0) {
        MessageBox(L"Load a graph first.", L"Warning", MB_ICONWARNING);
        return;
    }

    CString vertexStr;
    m_editVertex.GetWindowText(vertexStr);

    if (vertexStr.IsEmpty()) {
        MessageBox(L"Enter start vertex number.", L"Warning", MB_ICONWARNING);
        return;
    }

    int startVertex = 0;
    try {
        startVertex = std::stoi(vertexStr.GetString());
    }
    catch (...) {
        MessageBox(L"Invalid vertex number.", L"Error", MB_ICONERROR);
        return;
    }

    try {
        m_layers = m_graph.BfsLayers(startVertex);
        Logger::Instance().Log(LogLevel::INFO,
            L"BFS run from vertex " + std::to_wstring(startVertex) +
            L" | Layers: " + std::to_wstring(m_layers.size()));

        PopulateList();
        SetStatus(L"BFS done. Layers: " + std::to_wstring(m_layers.size()));
    }
    catch (const std::exception& e) {
        std::wstring msg(e.what(), e.what() + strlen(e.what()));
        Logger::Instance().Log(LogLevel::ERR, L"BFS error: " + msg);
        MessageBox((L"BFS error:\n" + msg).c_str(), L"Error", MB_ICONERROR);
    }
}

void Ctask4Dlg::OnBnClickedBtnSave()
{
    if (m_layers.empty()) {
        MessageBox(L"Run BFS first.", L"Warning", MB_ICONWARNING);
        return;
    }

    CFileDialog dlg(FALSE, L"txt", L"result.txt",
        OFN_OVERWRITEPROMPT,
        L"Text Files (*.txt)|*.txt||");

    if (dlg.DoModal() != IDOK) return;

    std::wstring savePath = dlg.GetPathName().GetString();

    try {
        m_graph.SaveLayersToFile(savePath, m_layers);
        Logger::Instance().Log(LogLevel::INFO,
            L"Result saved to: " + savePath);
        SetStatus(L"Saved to: " + savePath);
    }
    catch (const std::exception& e) {
        std::wstring msg(e.what(), e.what() + strlen(e.what()));
        Logger::Instance().Log(LogLevel::ERR, L"Save error: " + msg);
        MessageBox((L"Save error:\n" + msg).c_str(), L"Error", MB_ICONERROR);
    }
}

void Ctask4Dlg::SetStatus(const std::wstring& msg)
{
    m_staticStatus.SetWindowText(msg.c_str());
}

void Ctask4Dlg::PopulateList()
{
    m_listResult.DeleteAllItems();

    for (int i = 0; i < static_cast<int>(m_layers.size()); ++i) {
        std::wstring vertices;
        for (Graph::Vertex v : m_layers[i])
            vertices += std::to_wstring(v) + L" ";

        CString layerStr;
        layerStr.Format(L"%d", i);

        int row = m_listResult.InsertItem(i, layerStr);
        m_listResult.SetItemText(row, 1, vertices.c_str());
    }
}
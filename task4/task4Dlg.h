#pragma once
#include "Graph.h"
#include <vector>
#include <string>

class Ctask4Dlg : public CDialogEx {
public:
    Ctask4Dlg(CWnd* pParent = nullptr);

    enum { IDD = IDD_TASK4_DIALOG };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    DECLARE_MESSAGE_MAP()

    CListCtrl   m_listResult;
    CEdit       m_editVertex;
    CStatic     m_staticStatus;

    Graph        m_graph;
    std::vector<std::vector<Graph::Vertex>> m_layers;
    std::wstring m_loadedFilePath;

    afx_msg void OnBnClickedBtnLoad();
    afx_msg void OnBnClickedBtnRun();
    afx_msg void OnBnClickedBtnSave();

private:
    void SetStatus(const std::wstring& msg);
    void PopulateList();
};
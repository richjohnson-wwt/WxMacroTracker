#pragma once

#include <wx/wx.h>
#include <wx/notebook.h>
#include "database.h"
#include "diarytab.h"

class FoodsTab; // Forward declaration

class MyFrame : public wxFrame {
public:
    MyFrame(const wxString& title, const wxPoint& pos, const wxSize& size);

    void SwitchToDiaryAndRefresh();
    wxDateTime GetDiaryCurrentDate() const { return diaryTab->GetCurrentDate(); }

private:
    void OnRefresh(wxCommandEvent& event);

    wxNotebook* notebook;
    DiaryTab* diaryTab;
    FoodsTab* foodsTab;
    Database db;

    wxDECLARE_EVENT_TABLE();
};

enum {
    ID_Refresh = 1
};

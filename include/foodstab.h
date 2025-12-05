#pragma once

#include <wx/wx.h>
#include <wx/listctrl.h>
#include "database.h"
#include "dialogs.h"
#include "mainframe.h"

class FoodsTab : public wxPanel {
public:
    FoodsTab(wxWindow* parent, Database& db, MyFrame* mainFrame);

    void RefreshFoodsList();

private:
    void OnAddFood(wxCommandEvent& event);
    void OnEditFood(wxCommandEvent& event);
    void OnDeleteFood(wxCommandEvent& event);
    void OnLogIt(wxCommandEvent& event);

    wxListCtrl* foodsList;
    Database& db;
    MyFrame* mainFrame;

    enum {
        ID_AddFood = wxID_HIGHEST + 2,
        ID_EditFood,
        ID_DeleteFood,
        ID_LogIt
    };

    wxDECLARE_EVENT_TABLE();
};

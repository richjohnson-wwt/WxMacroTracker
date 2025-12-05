#pragma once

#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/datectrl.h>
#include <wx/dateevt.h>
#include "database.h"
#include "piechart.h"

class DiaryTab : public wxPanel {
public:
    DiaryTab(wxWindow* parent, Database& db);

    void RefreshMealsList();
    void UpdateDailyTotals();
    wxDateTime GetCurrentDate() const { return currentDate; }

private:
    void OnDeleteMeal(wxCommandEvent& event);
    void OnDateChanged(wxDateEvent& event);

    wxDatePickerCtrl* datePicker;
    wxDateTime currentDate;
    wxListCtrl* mealsList;
    wxStaticText* carbsText;
    wxStaticText* proteinText;
    wxStaticText* fatText;
    wxStaticText* caloriesText;
    MacroPieChart* pieChart;
    Database& db;

    enum {
        ID_DeleteMeal = wxID_HIGHEST + 1
    };

    wxDECLARE_EVENT_TABLE();
};

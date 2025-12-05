#include "diarytab.h"
#include <wx/datetime.h>

wxBEGIN_EVENT_TABLE(DiaryTab, wxPanel)
    EVT_BUTTON(ID_DeleteMeal, DiaryTab::OnDeleteMeal)
    EVT_DATE_CHANGED(wxID_ANY, DiaryTab::OnDateChanged)
wxEND_EVENT_TABLE()

DiaryTab::DiaryTab(wxWindow* parent, Database& db)
    : wxPanel(parent, wxID_ANY), db(db) {

    // Initialize current date to today
    currentDate = wxDateTime::Now();

    wxBoxSizer* diarySizer = new wxBoxSizer(wxVERTICAL);

    // Date picker and buttons for diary tab
    wxStaticText* dateLabel = new wxStaticText(this, wxID_ANY, "Date:");
    datePicker = new wxDatePickerCtrl(this, wxID_ANY, currentDate, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT | wxDP_SHOWCENTURY);

    wxButton* deleteMealBtn = new wxButton(this, ID_DeleteMeal, "Delete Meal");

    wxBoxSizer* diaryButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    diaryButtonSizer->Add(dateLabel, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    diaryButtonSizer->Add(datePicker, 0, wxALL, 5);
    diaryButtonSizer->Add(deleteMealBtn, 0, wxALL, 5);

    // Meals list
    wxStaticText* mealsLabel = new wxStaticText(this, wxID_ANY, "Meals:");
    mealsList = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxSize(700, 300), wxLC_REPORT);
    mealsList->InsertColumn(0, "Meal", wxLIST_FORMAT_LEFT, 150);
    mealsList->InsertColumn(1, "Servings", wxLIST_FORMAT_LEFT, 80);
    mealsList->InsertColumn(2, "Net Carbs", wxLIST_FORMAT_LEFT, 80);
    mealsList->InsertColumn(3, "Protein", wxLIST_FORMAT_LEFT, 80);
    mealsList->InsertColumn(4, "Fat", wxLIST_FORMAT_LEFT, 80);
    mealsList->InsertColumn(5, "Calories", wxLIST_FORMAT_LEFT, 100);

    // Daily totals and pie chart
    wxBoxSizer* topSizer = new wxBoxSizer(wxHORIZONTAL);

    // Pie chart
    pieChart = new MacroPieChart(this, wxID_ANY, wxDefaultPosition, wxSize(250, 200));

    // Daily totals
    wxStaticBox* totalsBox = new wxStaticBox(this, wxID_ANY, "Daily Totals");
    wxStaticBoxSizer* totalsSizer = new wxStaticBoxSizer(totalsBox, wxVERTICAL);

    carbsText = new wxStaticText(this, wxID_ANY, "Net Carbs: 0.0g");
    proteinText = new wxStaticText(this, wxID_ANY, "Protein: 0.0g");
    fatText = new wxStaticText(this, wxID_ANY, "Fat: 0.0g");
    caloriesText = new wxStaticText(this, wxID_ANY, "Calories: 0.0");

    totalsSizer->Add(carbsText, 0, wxALL, 5);
    totalsSizer->Add(proteinText, 0, wxALL, 5);
    totalsSizer->Add(fatText, 0, wxALL, 5);
    totalsSizer->Add(caloriesText, 0, wxALL, 5);

    topSizer->Add(pieChart, 0, wxALL, 10);
    topSizer->Add(totalsSizer, 0, wxALL, 10);

    diarySizer->Add(diaryButtonSizer, 0, wxEXPAND | wxALL, 10);
    diarySizer->Add(topSizer, 0, wxEXPAND);
    diarySizer->Add(mealsLabel, 0, wxALL, 5);
    diarySizer->Add(mealsList, 1, wxEXPAND | wxALL, 5);

    SetSizer(diarySizer);
}

void DiaryTab::RefreshMealsList() {
    mealsList->DeleteAllItems();
    std::string dateStr = currentDate.FormatISODate().ToStdString();
    auto meals = db.getMealsByDate(dateStr);

    for (const auto& meal : meals) {
        long index = mealsList->InsertItem(mealsList->GetItemCount(), meal.name);

        // Calculate total servings for this meal
        double totalServings = 0.0;
        for (const auto& [food, quantity, servingSize] : meal.foods) {
            totalServings += servingSize;
        }

        mealsList->SetItem(index, 1, wxString::Format("%.1f", totalServings));
        mealsList->SetItem(index, 2, wxString::Format("%.1f", meal.getNetCarbs()));
        mealsList->SetItem(index, 3, wxString::Format("%.1f", meal.getTotalProtein()));
        mealsList->SetItem(index, 4, wxString::Format("%.1f", meal.getTotalFat()));
        mealsList->SetItem(index, 5, wxString::Format("%.0f", meal.getTotalCalories()));
    }
}

void DiaryTab::UpdateDailyTotals() {
    std::string dateStr = currentDate.FormatISODate().ToStdString();
    auto meals = db.getMealsByDate(dateStr);

    double totalNetCarbs = 0.0;
    double totalProtein = 0.0;
    double totalFat = 0.0;
    double totalCalories = 0.0;

    for (const auto& meal : meals) {
        totalNetCarbs += meal.getNetCarbs();
        totalProtein += meal.getTotalProtein();
        totalFat += meal.getTotalFat();
        totalCalories += meal.getTotalCalories();
    }

    carbsText->SetLabel(wxString::Format("Net Carbs: %.1fg", totalNetCarbs));
    proteinText->SetLabel(wxString::Format("Protein: %.1fg", totalProtein));
    fatText->SetLabel(wxString::Format("Fat: %.1fg", totalFat));
    caloriesText->SetLabel(wxString::Format("Calories: %.0f", totalCalories));

    // Update pie chart with macro percentages
    pieChart->SetMacros(totalNetCarbs, totalProtein, totalFat);
}

void DiaryTab::OnDateChanged(wxDateEvent& event) {
    currentDate = event.GetDate();
    RefreshMealsList();
    UpdateDailyTotals();
}

void DiaryTab::OnDeleteMeal(wxCommandEvent& event) {
    long selectedIndex = mealsList->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (selectedIndex == -1) {
        wxMessageBox("Please select a meal to delete.", "No Selection", wxOK | wxICON_WARNING);
        return;
    }

    wxString mealName = mealsList->GetItemText(selectedIndex);
    wxString message = wxString::Format("Are you sure you want to delete '%s'?", mealName);

    if (wxMessageBox(message, "Confirm Delete", wxYES_NO | wxICON_QUESTION) == wxYES) {
        // Get the current selected date
        std::string dateStr = currentDate.FormatISODate().ToStdString();

        // Get all meals for the selected date to find the one to delete
        auto meals = db.getMealsByDate(dateStr);

        if (selectedIndex >= 0 && selectedIndex < static_cast<long>(meals.size())) {
            int mealId = meals[selectedIndex].id;

            if (db.deleteMeal(mealId)) {
                RefreshMealsList();
                UpdateDailyTotals();
                wxMessageBox("Meal deleted successfully!", "Success", wxOK | wxICON_INFORMATION);
            } else {
                wxMessageBox("Failed to delete meal!", "Error", wxOK | wxICON_ERROR);
            }
        } else {
            wxMessageBox("Could not find the selected meal.", "Error", wxOK | wxICON_ERROR);
        }
    }
}

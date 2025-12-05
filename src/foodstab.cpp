#include "foodstab.h"
#include <wx/datetime.h>

wxBEGIN_EVENT_TABLE(FoodsTab, wxPanel)
    EVT_BUTTON(ID_AddFood, FoodsTab::OnAddFood)
    EVT_BUTTON(ID_EditFood, FoodsTab::OnEditFood)
    EVT_BUTTON(ID_DeleteFood, FoodsTab::OnDeleteFood)
    EVT_BUTTON(ID_LogIt, FoodsTab::OnLogIt)
wxEND_EVENT_TABLE()

FoodsTab::FoodsTab(wxWindow* parent, Database& db, MyFrame* mainFrame)
    : wxPanel(parent, wxID_ANY), db(db), mainFrame(mainFrame) {

    wxBoxSizer* foodsSizer = new wxBoxSizer(wxVERTICAL);

    // Buttons for foods tab
    wxButton* addFoodBtn = new wxButton(this, ID_AddFood, "Add Food");
    wxButton* editFoodBtn = new wxButton(this, ID_EditFood, "Edit");
    wxButton* deleteFoodBtn = new wxButton(this, ID_DeleteFood, "Delete");
    wxButton* logItBtn = new wxButton(this, ID_LogIt, "Log It");

    wxBoxSizer* foodsButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    foodsButtonSizer->Add(addFoodBtn, 0, wxALL, 5);
    foodsButtonSizer->Add(editFoodBtn, 0, wxALL, 5);
    foodsButtonSizer->Add(deleteFoodBtn, 0, wxALL, 5);
    foodsButtonSizer->Add(logItBtn, 0, wxALL, 5);

    // Foods list
    wxStaticText* foodsLabel = new wxStaticText(this, wxID_ANY, "Foods Database:");
    foodsList = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxSize(700, 400), wxLC_REPORT);
    foodsList->InsertColumn(0, "Name", wxLIST_FORMAT_LEFT, 200);
    foodsList->InsertColumn(1, "Serving", wxLIST_FORMAT_LEFT, 80);
    foodsList->InsertColumn(2, "Net Carbs", wxLIST_FORMAT_LEFT, 80);
    foodsList->InsertColumn(3, "Protein", wxLIST_FORMAT_LEFT, 80);
    foodsList->InsertColumn(4, "Fat", wxLIST_FORMAT_LEFT, 80);
    foodsList->InsertColumn(5, "Calories", wxLIST_FORMAT_LEFT, 100);

    foodsSizer->Add(foodsButtonSizer, 0, wxEXPAND | wxALL, 10);
    foodsSizer->Add(foodsLabel, 0, wxALL, 5);
    foodsSizer->Add(foodsList, 1, wxEXPAND | wxALL, 5);

    SetSizer(foodsSizer);
}

void FoodsTab::RefreshFoodsList() {
    foodsList->DeleteAllItems();
    auto foods = db.getAllFoods();
    for (const auto& food : foods) {
        long index = foodsList->InsertItem(foodsList->GetItemCount(), food.name);

        // Display serving size (quantity + unit)
        wxString servingText = wxString::Format("%.0f%s", food.quantity, food.unit);
        foodsList->SetItem(index, 1, servingText);

        double netCarbs = food.carbs - food.fiber;
        if (netCarbs < 0) netCarbs = 0;
        foodsList->SetItem(index, 2, wxString::Format("%.1f", netCarbs));
        foodsList->SetItem(index, 3, wxString::Format("%.1f", food.protein));
        foodsList->SetItem(index, 4, wxString::Format("%.1f", food.fat));
        foodsList->SetItem(index, 5, wxString::Format("%.0f", food.calories));

        // Store food ID in item data for reliable retrieval
        foodsList->SetItemData(index, food.id);
    }
}

void FoodsTab::OnAddFood(wxCommandEvent& event) {
    AddFoodDialog dialog(this);
    Food food;

    if (dialog.ShowModalAndGetFood(food)) {
        if (db.addFood(food)) {
            RefreshFoodsList();
            wxMessageBox("Food added successfully!", "Success", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Failed to add food!", "Error", wxOK | wxICON_ERROR);
        }
    }
}

void FoodsTab::OnEditFood(wxCommandEvent& event) {
    long selectedIndex = foodsList->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (selectedIndex == -1) {
        wxMessageBox("Please select a food to edit.", "No Selection", wxOK | wxICON_WARNING);
        return;
    }

    // Get food ID from item data
    long foodId = foodsList->GetItemData(selectedIndex);
    Food food = db.getFoodById(foodId);

    if (food.id == 0) {
        wxMessageBox("Could not find the selected food.", "Error", wxOK | wxICON_ERROR);
        return;
    }

    EditFoodDialog dialog(this, food);
    Food updatedFood;

    if (dialog.ShowModalAndGetFood(updatedFood)) {
        if (db.updateFood(updatedFood)) {
            RefreshFoodsList();
            wxMessageBox("Food updated successfully!", "Success", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Failed to update food!", "Error", wxOK | wxICON_ERROR);
        }
    }
}

void FoodsTab::OnDeleteFood(wxCommandEvent& event) {
    long selectedIndex = foodsList->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (selectedIndex == -1) {
        wxMessageBox("Please select a food to delete.", "No Selection", wxOK | wxICON_WARNING);
        return;
    }

    // Get food ID from item data
    long foodId = foodsList->GetItemData(selectedIndex);
    wxString foodName = foodsList->GetItemText(selectedIndex);
    wxString message = wxString::Format("Are you sure you want to delete '%s'?", foodName);

    if (wxMessageBox(message, "Confirm Delete", wxYES_NO | wxICON_QUESTION) == wxYES) {
        if (db.deleteFood(foodId)) {
            RefreshFoodsList();
            wxMessageBox("Food deleted successfully!", "Success", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Failed to delete food!", "Error", wxOK | wxICON_ERROR);
        }
    }
}

void FoodsTab::OnLogIt(wxCommandEvent& event) {
    long selectedIndex = foodsList->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (selectedIndex == -1) {
        wxMessageBox("Please select a food to log.", "No Selection", wxOK | wxICON_WARNING);
        return;
    }

    // Get food ID from item data (more reliable than index calculation)
    long foodId = foodsList->GetItemData(selectedIndex);
    Food food = db.getFoodById(foodId);
    if (food.id == 0) {
        wxMessageBox("Could not find the selected food.", "Error", wxOK | wxICON_ERROR);
        return;
    }

    LogFoodDialog dialog(this, food);
    double servings;

    if (dialog.ShowModalAndGetServingSize(servings)) {
        double quantity = servings * 100.0; // Convert servings to grams

        // Create a quick meal with just this food
        Meal meal;
        meal.name = wxString::Format("%s %.0f%s", food.name, food.quantity, food.unit).ToStdString();
        wxDateTime diaryDate = mainFrame->GetDiaryCurrentDate();
        meal.date = diaryDate.FormatISODate().ToStdString();
        meal.foods.emplace_back(food, quantity, servings);

        if (db.addMeal(meal)) {
            // Switch to diary tab and refresh it
            mainFrame->SwitchToDiaryAndRefresh();
        } else {
            wxMessageBox("Failed to log food!", "Error", wxOK | wxICON_ERROR);
        }
    }
}

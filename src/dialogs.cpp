#include "dialogs.h"

AddFoodDialog::AddFoodDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "Add Food", wxDefaultPosition, wxSize(400, 350)),
      doubleValidator(2), intValidator() {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* gridSizer = new wxFlexGridSizer(2, 10, 10);
    gridSizer->AddGrowableCol(1);

    // Food name
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Food Name:"), 0, wxALIGN_CENTER_VERTICAL);
    nameCtrl = new wxTextCtrl(this, wxID_ANY);
    gridSizer->Add(nameCtrl, 1, wxEXPAND);

    // Serving size
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Serving Size:"), 0, wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* servingSizer = new wxBoxSizer(wxHORIZONTAL);
    quantityCtrl = new wxTextCtrl(this, wxID_ANY, "100", wxDefaultPosition, wxSize(60, -1));
    unitChoice = new wxChoice(this, wxID_ANY);
    unitChoice->Append("g");
    unitChoice->Append("mL");
    unitChoice->Append("each");
    unitChoice->Append("tbsp");
    unitChoice->Append("tsp");
    unitChoice->Append("cup");
    unitChoice->Append("oz");
    unitChoice->SetSelection(0); // Default to "g"
    servingSizer->Add(quantityCtrl, 0, wxRIGHT, 5);
    servingSizer->Add(unitChoice, 0);
    gridSizer->Add(servingSizer, 1, wxEXPAND);

    // Carbs
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Carbs (g/serving):"), 0, wxALIGN_CENTER_VERTICAL);
    carbsCtrl = new wxTextCtrl(this, wxID_ANY, "0.0");
    gridSizer->Add(carbsCtrl, 1, wxEXPAND);

    // Fiber
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Fiber (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    fiberCtrl = new wxTextCtrl(this, wxID_ANY, "0.0");
    gridSizer->Add(fiberCtrl, 1, wxEXPAND);

    // Protein
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Protein (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    proteinCtrl = new wxTextCtrl(this, wxID_ANY, "0.0");
    gridSizer->Add(proteinCtrl, 1, wxEXPAND);

    // Fat
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Fat (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    fatCtrl = new wxTextCtrl(this, wxID_ANY, "0.0");
    gridSizer->Add(fatCtrl, 1, wxEXPAND);

    // Calories
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Calories (/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    caloriesCtrl = new wxTextCtrl(this, wxID_ANY, "0");
    gridSizer->Add(caloriesCtrl, 1, wxEXPAND);

    mainSizer->Add(gridSizer, 1, wxEXPAND | wxALL, 20);

    // Buttons
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* okButton = new wxButton(this, wxID_OK, "Add Food");
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, "Cancel");
    buttonSizer->Add(cancelButton, 0, wxRIGHT, 10);
    buttonSizer->Add(okButton, 0);

    mainSizer->Add(buttonSizer, 0, wxALIGN_RIGHT | wxRIGHT | wxBOTTOM, 20);

    SetSizer(mainSizer);
    Layout();

    // Set focus to name field
    nameCtrl->SetFocus();
}

bool AddFoodDialog::ShowModalAndGetFood(Food& food) {
    if (ShowModal() == wxID_OK) {
        try {
            food.name = nameCtrl->GetValue().ToStdString();
            food.quantity = std::stod(quantityCtrl->GetValue().ToStdString());
            food.unit = unitChoice->GetStringSelection().ToStdString();
            food.carbs = std::stod(carbsCtrl->GetValue().ToStdString());
            food.fiber = std::stod(fiberCtrl->GetValue().ToStdString());
            food.protein = std::stod(proteinCtrl->GetValue().ToStdString());
            food.fat = std::stod(fatCtrl->GetValue().ToStdString());
            food.calories = std::stod(caloriesCtrl->GetValue().ToStdString());
            return true;
        } catch (const std::exception& e) {
            wxMessageBox("Invalid input! Please enter valid numbers.", "Error", wxOK | wxICON_ERROR);
            return false;
        }
    }
    return false;
}

EditFoodDialog::EditFoodDialog(wxWindow* parent, const Food& foodToEdit)
    : wxDialog(parent, wxID_ANY, "Edit Food", wxDefaultPosition, wxSize(400, 350)),
      originalFood(foodToEdit) {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* gridSizer = new wxFlexGridSizer(2, 10, 10);
    gridSizer->AddGrowableCol(1);

    // Food name
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Food Name:"), 0, wxALIGN_CENTER_VERTICAL);
    nameCtrl = new wxTextCtrl(this, wxID_ANY, foodToEdit.name);
    gridSizer->Add(nameCtrl, 1, wxEXPAND);

    // Carbs
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Carbs (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    carbsCtrl = new wxTextCtrl(this, wxID_ANY, wxString::Format("%.1f", foodToEdit.carbs));
    gridSizer->Add(carbsCtrl, 1, wxEXPAND);

    // Fiber
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Fiber (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    fiberCtrl = new wxTextCtrl(this, wxID_ANY, wxString::Format("%.1f", foodToEdit.fiber));
    gridSizer->Add(fiberCtrl, 1, wxEXPAND);

    // Protein
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Protein (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    proteinCtrl = new wxTextCtrl(this, wxID_ANY, wxString::Format("%.1f", foodToEdit.protein));
    gridSizer->Add(proteinCtrl, 1, wxEXPAND);

    // Fat
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Fat (g/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    fatCtrl = new wxTextCtrl(this, wxID_ANY, wxString::Format("%.1f", foodToEdit.fat));
    gridSizer->Add(fatCtrl, 1, wxEXPAND);

    // Calories
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Calories (/100g):"), 0, wxALIGN_CENTER_VERTICAL);
    caloriesCtrl = new wxTextCtrl(this, wxID_ANY, wxString::Format("%.0f", foodToEdit.calories));
    gridSizer->Add(caloriesCtrl, 1, wxEXPAND);

    mainSizer->Add(gridSizer, 1, wxEXPAND | wxALL, 20);

    // Buttons
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* okButton = new wxButton(this, wxID_OK, "Update Food");
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, "Cancel");
    buttonSizer->Add(cancelButton, 0, wxRIGHT, 10);
    buttonSizer->Add(okButton, 0);

    mainSizer->Add(buttonSizer, 0, wxALIGN_RIGHT | wxRIGHT | wxBOTTOM, 20);

    SetSizer(mainSizer);
    Layout();

    // Set focus to name field
    nameCtrl->SetFocus();
}

bool EditFoodDialog::ShowModalAndGetFood(Food& food) {
    if (ShowModal() == wxID_OK) {
        try {
            food = originalFood; // Start with original data
            food.name = nameCtrl->GetValue().ToStdString();
            food.carbs = std::stod(carbsCtrl->GetValue().ToStdString());
            food.fiber = std::stod(fiberCtrl->GetValue().ToStdString());
            food.protein = std::stod(proteinCtrl->GetValue().ToStdString());
            food.fat = std::stod(fatCtrl->GetValue().ToStdString());
            food.calories = std::stod(caloriesCtrl->GetValue().ToStdString());
            return true;
        } catch (const std::exception& e) {
            wxMessageBox("Invalid input! Please enter valid numbers.", "Error", wxOK | wxICON_ERROR);
            return false;
        }
    }
    return false;
}

LogFoodDialog::LogFoodDialog(wxWindow* parent, const Food& foodToLog)
    : wxDialog(parent, wxID_ANY, wxString::Format("Log %s", foodToLog.name), wxDefaultPosition, wxSize(300, 200)),
      food(foodToLog) {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    // Food info
    double netCarbs = food.carbs - food.fiber;
    if (netCarbs < 0) netCarbs = 0;
    wxString foodInfo = wxString::Format("%s\nNet Carbs: %.1fg, Protein: %.1fg, Fat: %.1fg per 100g",
        food.name, netCarbs, food.protein, food.fat);
    wxStaticText* infoLabel = new wxStaticText(this, wxID_ANY, foodInfo);
    mainSizer->Add(infoLabel, 0, wxALL, 20);

    // Serving size input
    wxBoxSizer* servingSizer = new wxBoxSizer(wxHORIZONTAL);
    servingSizer->Add(new wxStaticText(this, wxID_ANY, "Serving size:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
    servingCtrl = new wxTextCtrl(this, wxID_ANY, "1.0", wxDefaultPosition, wxSize(60, -1));
    servingSizer->Add(servingCtrl, 0, wxALIGN_CENTER_VERTICAL);
    servingSizer->Add(new wxStaticText(this, wxID_ANY, "servings (100g each)"), 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 10);
    mainSizer->Add(servingSizer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);

    // Buttons
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* okButton = new wxButton(this, wxID_OK, "Log Food");
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, "Cancel");
    buttonSizer->Add(cancelButton, 0, wxRIGHT, 10);
    buttonSizer->Add(okButton, 0);

    mainSizer->Add(buttonSizer, 0, wxALIGN_RIGHT | wxRIGHT | wxBOTTOM, 20);

    SetSizer(mainSizer);
    Layout();

    servingCtrl->SetFocus();
}

bool LogFoodDialog::ShowModalAndGetServingSize(double& servingSize) {
    if (ShowModal() == wxID_OK) {
        try {
            servingSize = std::stod(servingCtrl->GetValue().ToStdString());
            return true;
        } catch (const std::exception& e) {
            wxMessageBox("Invalid serving size! Please enter a valid number.", "Error", wxOK | wxICON_ERROR);
            return false;
        }
    }
    return false;
}

#pragma once

#include <wx/wx.h>
#include <wx/valnum.h>
#include "database.h"

// Dialog for adding new foods to the database
class AddFoodDialog : public wxDialog {
public:
    AddFoodDialog(wxWindow* parent);

    // Shows the dialog and returns true if user clicked OK and food was successfully created
    // The food parameter is filled with the entered data
    bool ShowModalAndGetFood(Food& food);

private:
    // Form controls
    wxTextCtrl* nameCtrl;
    wxTextCtrl* quantityCtrl;
    wxChoice* unitChoice;
    wxTextCtrl* carbsCtrl;
    wxTextCtrl* fiberCtrl;
    wxTextCtrl* proteinCtrl;
    wxTextCtrl* fatCtrl;
    wxTextCtrl* caloriesCtrl;

    // Validation
    wxFloatingPointValidator<double> doubleValidator;
    wxIntegerValidator<int> intValidator;
};

// Dialog for editing existing foods in the database
class EditFoodDialog : public wxDialog {
public:
    EditFoodDialog(wxWindow* parent, const Food& foodToEdit);

    // Shows the dialog and returns true if user clicked OK and food was successfully updated
    // The food parameter is filled with the updated data
    bool ShowModalAndGetFood(Food& food);

private:
    // Form controls
    wxTextCtrl* nameCtrl;
    wxTextCtrl* carbsCtrl;
    wxTextCtrl* fiberCtrl;
    wxTextCtrl* proteinCtrl;
    wxTextCtrl* fatCtrl;
    wxTextCtrl* caloriesCtrl;

    // Original food data
    Food originalFood;
};

// Dialog for logging a food with serving size
class LogFoodDialog : public wxDialog {
public:
    LogFoodDialog(wxWindow* parent, const Food& foodToLog);

    // Shows the dialog and returns true if user clicked OK
    // The servingSize parameter is filled with the entered serving size
    bool ShowModalAndGetServingSize(double& servingSize);

private:
    // Form controls
    wxTextCtrl* servingCtrl;

    // Food data for display
    Food food;
};

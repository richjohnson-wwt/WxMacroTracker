#include "mainframe.h"
#include "foodstab.h"

wxBEGIN_EVENT_TABLE(MyFrame, wxFrame)
    EVT_BUTTON(ID_Refresh, MyFrame::OnRefresh)
wxEND_EVENT_TABLE()

MyFrame::MyFrame(const wxString& title, const wxPoint& pos, const wxSize& size)
        : wxFrame(NULL, wxID_ANY, title, pos, size), db("macros.db") {

    // Create notebook (tabbed interface)
    notebook = new wxNotebook(this, wxID_ANY);

    // ===== MY DIARY TAB =====
    DiaryTab* diaryTab = new DiaryTab(notebook, db);

    // ===== FOODS TAB =====
    FoodsTab* foodsTab = new FoodsTab(notebook, db, this);

    // ===== RECIPES TAB =====
    wxPanel* recipesPanel = new wxPanel(notebook, wxID_ANY);
    wxBoxSizer* recipesSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* recipesLabel = new wxStaticText(recipesPanel, wxID_ANY,
        "Recipes feature coming soon!\n\n"
        "This tab will allow you to:\n"
        "• Create meal templates\n"
        "• Save favorite combinations\n"
        "• Quickly add common meals\n"
        "• Share recipes with others");

    recipesSizer->Add(recipesLabel, 1, wxEXPAND | wxALL, 20);
    recipesPanel->SetSizer(recipesSizer);

    // Add tabs to notebook
    notebook->AddPage(diaryTab, "My Diary");
    notebook->AddPage(foodsTab, "Foods");
    notebook->AddPage(recipesPanel, "Recipes");

    // Store tab references for refresh operations
    this->diaryTab = diaryTab;
    this->foodsTab = foodsTab;

    // Initial refresh
    foodsTab->RefreshFoodsList();
    diaryTab->RefreshMealsList();
    diaryTab->UpdateDailyTotals();
}


void MyFrame::OnRefresh(wxCommandEvent& event) {
    foodsTab->RefreshFoodsList();
    diaryTab->RefreshMealsList();
    diaryTab->UpdateDailyTotals();
}

void MyFrame::SwitchToDiaryAndRefresh() {
    // Switch to diary tab (index 0)
    notebook->SetSelection(0);
    // Refresh the diary
    diaryTab->RefreshMealsList();
    diaryTab->UpdateDailyTotals();
}

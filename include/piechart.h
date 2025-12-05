#pragma once

#include <wx/wx.h>
#include <wx/dcclient.h>
#include <wx/dcmemory.h>
#include <wx/colour.h>
#include <cmath>

// Custom pie chart control for macro percentages
class MacroPieChart : public wxPanel {
public:
    MacroPieChart(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize)
        : wxPanel(parent, id, pos, size) {
        Bind(wxEVT_PAINT, &MacroPieChart::OnPaint, this);
        Bind(wxEVT_SIZE, &MacroPieChart::OnSize, this);
    }

    void SetMacros(double carbs, double protein, double fat) {
        carbsPercent = carbs;
        proteinPercent = protein;
        fatPercent = fat;
        Refresh();
    }

private:
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);

    double carbsPercent = 0.0;
    double proteinPercent = 0.0;
    double fatPercent = 0.0;
};

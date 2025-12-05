#include "piechart.h"

void MacroPieChart::OnPaint(wxPaintEvent& event) {
    wxPaintDC dc(this);
    wxSize size = GetClientSize();

    // Calculate total for percentages
    double total = carbsPercent + proteinPercent + fatPercent;
    if (total == 0) {
        // Draw empty chart
        dc.SetBrush(*wxLIGHT_GREY_BRUSH);
        dc.DrawCircle(size.GetWidth() / 2, size.GetHeight() / 2, std::min(size.GetWidth(), size.GetHeight()) / 4);
        dc.DrawText("No data", size.GetWidth() / 2 - 20, size.GetHeight() / 2 - 10);
        return;
    }

    // Calculate angles (convert to radians)
    double carbsAngle = (carbsPercent / total) * 2 * M_PI;
    double proteinAngle = (proteinPercent / total) * 2 * M_PI;
    double fatAngle = (fatPercent / total) * 2 * M_PI;

    // Chart dimensions
    int centerX = size.GetWidth() / 2;
    int centerY = size.GetHeight() / 2;
    int radius = std::min(size.GetWidth(), size.GetHeight()) / 3;

    // Draw pie slices
    double startAngle = 0;

    // Carbs slice (red)
    if (carbsPercent > 0) {
        dc.SetBrush(wxBrush(wxColour(255, 0, 0)));
        dc.SetPen(wxPen(wxColour(70, 130, 180), 2));
        dc.DrawEllipticArc(centerX - radius, centerY - radius, radius * 2, radius * 2,
                         startAngle * 180 / M_PI, (startAngle + carbsAngle) * 180 / M_PI);
        startAngle += carbsAngle;
    }

    // Protein slice (green)
    if (proteinPercent > 0) {
        dc.SetBrush(wxBrush(wxColour(0, 255, 0)));
        dc.SetPen(wxPen(wxColour(34, 139, 34), 2));
        dc.DrawEllipticArc(centerX - radius, centerY - radius, radius * 2, radius * 2,
                         startAngle * 180 / M_PI, (startAngle + proteinAngle) * 180 / M_PI);
        startAngle += proteinAngle;
    }

    // Fat slice (blue)
    if (fatPercent > 0) {
        dc.SetBrush(wxBrush(wxColour(0, 0, 255)));
        dc.SetPen(wxPen(wxColour(255, 69, 0), 2));
        dc.DrawEllipticArc(centerX - radius, centerY - radius, radius * 2, radius * 2,
                         startAngle * 180 / M_PI, (startAngle + fatAngle) * 180 / M_PI);
    }

    // Draw legend
    int legendX = 10;
    int legendY = 10;
    int legendSpacing = 20;

    dc.SetFont(wxFont(9, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

    // Carbs legend
    dc.SetBrush(wxBrush(wxColour(255, 0, 0)));
    dc.SetPen(wxPen(wxColour(255, 0, 0))); // Same color as brush to remove border
    dc.DrawRectangle(legendX, legendY, 15, 15);
    dc.DrawText(wxString::Format("Net Carbs: %.1f%%", (carbsPercent / total) * 100),
               legendX + 20, legendY);

    // Protein legend
    dc.SetBrush(wxBrush(wxColour(0, 255, 0)));
    dc.SetPen(wxPen(wxColour(0, 255, 0))); // Same color as brush to remove border
    dc.DrawRectangle(legendX, legendY + legendSpacing, 15, 15);
    dc.DrawText(wxString::Format("Protein: %.1f%%", (proteinPercent / total) * 100),
               legendX + 20, legendY + legendSpacing);

    // Fat legend
    dc.SetBrush(wxBrush(wxColour(0, 0, 255)));
    dc.SetPen(wxPen(wxColour(0, 0, 255))); // Same color as brush to remove border
    dc.DrawRectangle(legendX, legendY + legendSpacing * 2, 15, 15);
    dc.DrawText(wxString::Format("Fat: %.1f%%", (fatPercent / total) * 100),
               legendX + 20, legendY + legendSpacing * 2);
}

void MacroPieChart::OnSize(wxSizeEvent& event) {
    Refresh();
    event.Skip();
}

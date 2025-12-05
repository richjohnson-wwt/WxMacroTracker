#include <wx/wx.h>
#include "mainframe.h"

class MyApp : public wxApp {
public:
    virtual bool OnInit();
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {
    MyFrame *frame = new MyFrame("MyWxMacros - Keto Macro Tracker", wxPoint(50, 50), wxSize(800, 600));
    frame->Show(true);
    return true;
}

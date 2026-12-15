#include <wx/wx.h>
#include <wx/image.h>
#include "MainFrame.h"

class App : public wxApp {
public:
    bool OnInit() override {
        wxImage::AddHandler(new wxPNGHandler());
        MainFrame* frame = new MainFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(App);

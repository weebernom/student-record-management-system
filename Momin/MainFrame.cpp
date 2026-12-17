#include "MainFrame.h"
#include <wx/image.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>
#include <wx/dcbuffer.h>
#include <wx/filedlg.h>
#include <wx/popupwin.h>

static wxString exeDir() {
    return wxFileName(wxStandardPaths::Get().GetExecutablePath()).GetPath();
}

static wxColour appBg(10, 10, 12);
static wxColour sidebarBg(6, 6, 8);
static wxColour pageBg(10, 10, 12);
static wxColour cardBg(23, 23, 26);
static wxColour cardBorder(36, 36, 40);
static wxColour gold(201, 162, 77);
static wxColour fieldBg(32, 32, 36);
static wxColour fieldText(238, 236, 230);
static wxColour addColor(176, 139, 69);
static wxColour deleteColor(168, 75, 75);
static wxColour neutralColor(44, 44, 49);
static wxColour stripeColor(29, 29, 33);
static wxColour navActiveBg(52, 44, 27);
static wxColour navHoverBg(16, 16, 19);
static wxColour navMutedText(150, 148, 146);

static wxFont displayFont(int size) {
    return wxFont(size, wxFONTFAMILY_ROMAN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Bodoni MT");
}

class PillButton : public wxPanel {
public:
    PillButton(wxWindow* parent, wxString labelText, wxColour bg)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE), label(labelText), bgColor(bg), hovering(false) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
        wxClientDC dc(this);
        dc.SetFont(GetFont());
        wxSize textSize = dc.GetTextExtent(label);
        SetMinSize(wxSize(textSize.GetWidth() + 44, textSize.GetHeight() + 22));
        Bind(wxEVT_PAINT, &PillButton::onPaint, this);
        Bind(wxEVT_LEFT_UP, &PillButton::onClick, this);
        Bind(wxEVT_ENTER_WINDOW, &PillButton::onEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &PillButton::onLeave, this);
    }

private:
    wxString label;
    wxColour bgColor;
    bool hovering;

    void onPaint(wxPaintEvent& evt) {
        wxAutoBufferedPaintDC dc(this);
        wxSize size = GetClientSize();
        dc.SetBackground(wxBrush(GetParent()->GetBackgroundColour()));
        dc.Clear();

        wxColour fill = bgColor;
        if (!IsThisEnabled()) {
            fill = fill.ChangeLightness(55);
        } else if (hovering) {
            fill = fill.ChangeLightness(115);
        }
        dc.SetBrush(wxBrush(fill));
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.DrawRoundedRectangle(0, 0, size.GetWidth(), size.GetHeight(), 6);

        dc.SetTextForeground(fieldText);
        dc.SetFont(GetFont());
        wxSize textSize = dc.GetTextExtent(label);
        dc.DrawText(label, (size.GetWidth() - textSize.GetWidth()) / 2, (size.GetHeight() - textSize.GetHeight()) / 2);
    }

    void onClick(wxMouseEvent& evt) {
        if (!IsThisEnabled()) return;
        wxCommandEvent clickEvent(wxEVT_BUTTON, GetId());
        clickEvent.SetEventObject(this);
        ProcessWindowEvent(clickEvent);
    }

    void onEnter(wxMouseEvent& evt) { hovering = true; Refresh(); }
    void onLeave(wxMouseEvent& evt) { hovering = false; Refresh(); }
};

static PillButton* makeButton(wxWindow* parent, wxString label, wxColour color) {
    return new PillButton(parent, label, color);
}

class NavItem : public wxPanel {
public:
    NavItem(wxWindow* parent, wxString labelText)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(-1, 46), wxBORDER_NONE),
          label(labelText), active(false), hovering(false) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
        Bind(wxEVT_PAINT, &NavItem::onPaint, this);
        Bind(wxEVT_LEFT_UP, &NavItem::onClick, this);
        Bind(wxEVT_ENTER_WINDOW, &NavItem::onEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &NavItem::onLeave, this);
    }

    void setActive(bool a) {
        active = a;
        Refresh();
    }

private:
    wxString label;
    bool active;
    bool hovering;

    void onPaint(wxPaintEvent& evt) {
        wxAutoBufferedPaintDC dc(this);
        wxSize size = GetClientSize();
        dc.SetBackground(wxBrush(GetParent()->GetBackgroundColour()));
        dc.Clear();

        if (active || hovering) {
            dc.SetBrush(wxBrush(active ? navActiveBg : navHoverBg));
            dc.SetPen(*wxTRANSPARENT_PEN);
            dc.DrawRoundedRectangle(10, 4, size.GetWidth() - 20, size.GetHeight() - 8, 8);
        }

        dc.SetTextForeground(active ? gold : navMutedText);
        dc.SetFont(GetFont());
        wxSize textSize = dc.GetTextExtent(label);
        dc.DrawText(label, 28, (size.GetHeight() - textSize.GetHeight()) / 2);
    }

    void onClick(wxMouseEvent& evt) {
        wxCommandEvent clickEvent(wxEVT_BUTTON, GetId());
        clickEvent.SetEventObject(this);
        ProcessWindowEvent(clickEvent);
    }

    void onEnter(wxMouseEvent& evt) { hovering = true; Refresh(); }
    void onLeave(wxMouseEvent& evt) { hovering = false; Refresh(); }
};

static wxPanel* makeCard(wxWindow* parent) {
    wxPanel* frame = new wxPanel(parent);
    frame->SetBackgroundColour(cardBorder);
    wxPanel* inner = new wxPanel(frame);
    inner->SetBackgroundColour(cardBg);
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(inner, 1, wxEXPAND | wxALL, 1);
    frame->SetSizer(sizer);
    return inner;
}

static wxStaticText* cardTitle(wxPanel* card, wxString text) {
    wxStaticText* title = new wxStaticText(card, wxID_ANY, text);
    title->SetForegroundColour(gold);
    title->SetFont(wxFont(11, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
    return title;
}

class RoleDropdownPopup;

class RoleOptionRow : public wxPanel {
public:
    RoleOptionRow(wxWindow* parent, wxString labelText, int index, RoleDropdownPopup* owningPopup)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(-1, 32), wxBORDER_NONE),
          label(labelText), idx(index), popup(owningPopup), hovering(false) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, "Segoe UI"));
        Bind(wxEVT_PAINT, &RoleOptionRow::onPaint, this);
        Bind(wxEVT_LEFT_UP, &RoleOptionRow::onClick, this);
        Bind(wxEVT_ENTER_WINDOW, &RoleOptionRow::onEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &RoleOptionRow::onLeave, this);
    }

private:
    wxString label;
    int idx;
    RoleDropdownPopup* popup;
    bool hovering;

    void onPaint(wxPaintEvent& evt) {
        wxAutoBufferedPaintDC dc(this);
        wxSize size = GetClientSize();
        dc.SetBackground(wxBrush(GetParent()->GetBackgroundColour()));
        dc.Clear();

        if (hovering) {
            dc.SetBrush(wxBrush(navActiveBg));
            dc.SetPen(*wxTRANSPARENT_PEN);
            dc.DrawRectangle(0, 0, size.GetWidth(), size.GetHeight());
        }

        dc.SetTextForeground(hovering ? gold : fieldText);
        dc.SetFont(GetFont());
        wxSize textSize = dc.GetTextExtent(label);
        dc.DrawText(label, 14, (size.GetHeight() - textSize.GetHeight()) / 2);
    }

    void onClick(wxMouseEvent& evt);
    void onEnter(wxMouseEvent& evt) { hovering = true; Refresh(); }
    void onLeave(wxMouseEvent& evt) { hovering = false; Refresh(); }
};

class RoleDropdown : public wxPanel {
public:
    RoleDropdown(wxWindow* parent)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(140, 34), wxBORDER_NONE), selection(0), hovering(false) {
        options[0] = "Admin";
        options[1] = "Faculty";
        options[2] = "Student";
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
        Bind(wxEVT_PAINT, &RoleDropdown::onPaint, this);
        Bind(wxEVT_LEFT_DOWN, &RoleDropdown::onClick, this);
        Bind(wxEVT_ENTER_WINDOW, &RoleDropdown::onEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &RoleDropdown::onLeave, this);
    }

    int GetSelection() const { return selection; }
    void SetSelection(int index) { selection = index; Refresh(); }
    wxString GetOption(int index) const { return options[index]; }

private:
    friend class RoleDropdownPopup;

    wxString options[3];
    int selection;
    bool hovering;

    void onPaint(wxPaintEvent& evt) {
        wxAutoBufferedPaintDC dc(this);
        wxSize size = GetClientSize();
        dc.SetBackground(wxBrush(GetParent()->GetBackgroundColour()));
        dc.Clear();

        dc.SetBrush(wxBrush(hovering ? fieldBg.ChangeLightness(115) : fieldBg));
        dc.SetPen(wxPen(gold, 1));
        dc.DrawRoundedRectangle(0, 0, size.GetWidth() - 1, size.GetHeight() - 1, 6);

        dc.SetFont(GetFont());
        dc.SetTextForeground(fieldText);
        wxSize textSize = dc.GetTextExtent(options[selection]);
        dc.DrawText(options[selection], 14, (size.GetHeight() - textSize.GetHeight()) / 2);

        dc.SetTextForeground(gold);
        wxSize arrowSize = dc.GetTextExtent("v");
        dc.DrawText("v", size.GetWidth() - 22, (size.GetHeight() - arrowSize.GetHeight()) / 2);
    }

    void choose(int index) {
        selection = index;
        Refresh();
        wxCommandEvent clickEvent(wxEVT_CHOICE, GetId());
        clickEvent.SetEventObject(this);
        ProcessWindowEvent(clickEvent);
    }

    void onClick(wxMouseEvent& evt);
    void onEnter(wxMouseEvent& evt) { hovering = true; Refresh(); }
    void onLeave(wxMouseEvent& evt) { hovering = false; Refresh(); }

    void showPopup();
};

class RoleDropdownPopup : public wxPopupTransientWindow {
public:
    RoleDropdownPopup(RoleDropdown* owningDropdown)
        : wxPopupTransientWindow(owningDropdown, wxBORDER_NONE), owner(owningDropdown) {
        wxPanel* inner = makeCard(this);
        wxBoxSizer* innerSizer = new wxBoxSizer(wxVERTICAL);
        for (int i = 0; i < 3; i++) {
            innerSizer->Add(new RoleOptionRow(inner, owner->GetOption(i), i, this), 0, wxEXPAND);
        }
        inner->SetSizer(innerSizer);

        wxBoxSizer* outerSizer = new wxBoxSizer(wxVERTICAL);
        outerSizer->Add(inner->GetParent(), 1, wxEXPAND);
        SetSizer(outerSizer);
        Fit();
    }

    void choose(int index) {
        owner->choose(index);
        Dismiss();
    }

private:
    RoleDropdown* owner;
};

void RoleOptionRow::onClick(wxMouseEvent& evt) {
    popup->choose(idx);
}

void RoleDropdown::onClick(wxMouseEvent& evt) {
    CallAfter(&RoleDropdown::showPopup);
}

void RoleDropdown::showPopup() {
    RoleDropdownPopup* popup = new RoleDropdownPopup(this);
    popup->SetSize(GetSize().GetWidth(), popup->GetSize().GetHeight());
    popup->Layout();

    wxPoint below = ClientToScreen(wxPoint(0, GetSize().GetHeight() + 4));
    popup->Position(below, wxSize(0, 0));
    popup->Popup();
}

static void styleField(wxTextCtrl* field) {
    field->SetBackgroundColour(fieldBg);
    field->SetForegroundColour(fieldText);
}

static void addFormRow(wxPanel* panel, wxFlexGridSizer* sizer, wxString label, wxTextCtrl* field) {
    wxStaticText* text = new wxStaticText(panel, wxID_ANY, label);
    text->SetForegroundColour(gold);
    styleField(field);
    sizer->Add(text, 0, wxALIGN_CENTER_VERTICAL);
    sizer->Add(field);
}

MainFrame::MainFrame() : wxFrame(NULL, wxID_ANY, "Student Record Management System", wxDefaultPosition, wxSize(1100, 720)) {
    dataFile = (exeDir() + "/students.txt").ToStdString();
    currentRole = ADMIN;

    SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, "Segoe UI"));

    buildUi();

    FileManager::load(repo, dataFile);
    refreshList();
    refreshPendingLabel();
    updateButtonStates();

    Bind(wxEVT_CLOSE_WINDOW, &MainFrame::onClose, this);
}

void MainFrame::buildUi() {
    wxPanel* panel = new wxPanel(this);
    panel->SetBackgroundColour(appBg);
    wxBoxSizer* rootSizer = new wxBoxSizer(wxHORIZONTAL);

    wxPanel* sidebar = new wxPanel(panel);
    sidebar->SetBackgroundColour(sidebarBg);
    sidebar->SetMinSize(wxSize(210, -1));
    wxBoxSizer* sidebarSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* logoCard = makeCard(sidebar);
    wxBoxSizer* logoCardSizer = new wxBoxSizer(wxVERTICAL);
    wxImage logoImage(exeDir() + "/assets/giki_logo.png", wxBITMAP_TYPE_PNG);
    if (logoImage.IsOk()) {
        logoImage.Rescale(48, 48, wxIMAGE_QUALITY_HIGH);
        wxStaticBitmap* logo = new wxStaticBitmap(logoCard, wxID_ANY, wxBitmap(logoImage));
        logoCardSizer->Add(logo, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, 14);
    }
    wxStaticText* brand = new wxStaticText(logoCard, wxID_ANY, "Kuwaiti SRMS");
    brand->SetForegroundColour(gold);
    brand->SetFont(wxFont(13, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
    logoCardSizer->Add(brand, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, 8);
    wxStaticText* instituteText = new wxStaticText(logoCard, wxID_ANY, "GIKI");
    instituteText->SetForegroundColour(navMutedText);
    logoCardSizer->Add(instituteText, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxBOTTOM, 4);
    logoCard->SetSizer(logoCardSizer);
    sidebarSizer->Add(logoCard->GetParent(), 0, wxEXPAND | wxALL, 14);

    sidebarSizer->AddSpacer(10);

    wxString navLabels[4] = {"Dashboard", "Students", "Requests", "Academics"};
    for (int i = 0; i < 4; i++) {
        navItems[i] = new NavItem(sidebar, navLabels[i]);
        navItems[i]->Bind(wxEVT_BUTTON, &MainFrame::onNavClicked, this);
        sidebarSizer->Add(navItems[i], 0, wxEXPAND);
    }
    navItems[0]->setActive(true);

    sidebarSizer->AddStretchSpacer(1);

    sidebar->SetSizer(sidebarSizer);
    rootSizer->Add(sidebar, 0, wxEXPAND);

    wxPanel* content = new wxPanel(panel);
    content->SetBackgroundColour(appBg);
    wxBoxSizer* contentSizer = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* topBarSizer = new wxBoxSizer(wxHORIZONTAL);
    pageTitleLabel = new wxStaticText(content, wxID_ANY, "Dashboard");
    pageTitleLabel->SetForegroundColour(fieldText);
    pageTitleLabel->SetFont(displayFont(22));
    topBarSizer->Add(pageTitleLabel, 0, wxALIGN_CENTER_VERTICAL);
    topBarSizer->AddStretchSpacer(1);

    wxStaticText* roleLabel = new wxStaticText(content, wxID_ANY, "Logged in as");
    roleLabel->SetForegroundColour(gold);
    topBarSizer->Add(roleLabel, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 8);

    roleChoice = new RoleDropdown(content);
    roleChoice->Bind(wxEVT_CHOICE, &MainFrame::onRoleChanged, this);
    topBarSizer->Add(roleChoice, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 15);

    pendingLabel = new wxStaticText(content, wxID_ANY, "Pending: 0");
    pendingLabel->SetForegroundColour(gold);
    pendingLabel->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
    topBarSizer->Add(pendingLabel, 0, wxALIGN_CENTER_VERTICAL);

    contentSizer->Add(topBarSizer, 0, wxEXPAND | wxALL, 18);

    book = new wxSimplebook(content, wxID_ANY);
    book->SetBackgroundColour(appBg);

    wxPanel* dashPage = new wxPanel(book);
    dashPage->SetBackgroundColour(pageBg);
    wxBoxSizer* dashSizer = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* statRow = new wxBoxSizer(wxHORIZONTAL);

    wxPanel* totalCard = makeCard(dashPage);
    wxBoxSizer* totalCardSizer = new wxBoxSizer(wxVERTICAL);
    totalLabel = new wxStaticText(totalCard, wxID_ANY, "0");
    totalLabel->SetForegroundColour(fieldText);
    totalLabel->SetFont(displayFont(28));
    wxStaticText* totalCaption = new wxStaticText(totalCard, wxID_ANY, "Total Students");
    totalCaption->SetForegroundColour(gold);
    totalCardSizer->Add(totalLabel, 0, wxLEFT | wxTOP | wxRIGHT, 18);
    totalCardSizer->Add(totalCaption, 0, wxLEFT | wxBOTTOM | wxRIGHT, 18);
    totalCard->SetSizer(totalCardSizer);
    statRow->Add(totalCard->GetParent(), 0, wxRIGHT, 16);

    wxPanel* pendingCard = makeCard(dashPage);
    wxBoxSizer* pendingCardSizer = new wxBoxSizer(wxVERTICAL);
    pendingCountLabel = new wxStaticText(pendingCard, wxID_ANY, "0");
    pendingCountLabel->SetForegroundColour(fieldText);
    pendingCountLabel->SetFont(displayFont(28));
    wxStaticText* pendingCaption = new wxStaticText(pendingCard, wxID_ANY, "Pending Requests");
    pendingCaption->SetForegroundColour(gold);
    pendingCardSizer->Add(pendingCountLabel, 0, wxLEFT | wxTOP | wxRIGHT, 18);
    pendingCardSizer->Add(pendingCaption, 0, wxLEFT | wxBOTTOM | wxRIGHT, 18);
    pendingCard->SetSizer(pendingCardSizer);
    statRow->Add(pendingCard->GetParent(), 0);

    dashSizer->Add(statRow, 0, wxALL, 20);

    wxPanel* dataCard = makeCard(dashPage);
    wxBoxSizer* dataCardSizer = new wxBoxSizer(wxVERTICAL);
    dataCardSizer->Add(cardTitle(dataCard, "Data"), 0, wxALL, 14);

    PillButton* saveButton = makeButton(dataCard, "Save", addColor);
    PillButton* loadButton = makeButton(dataCard, "Load", neutralColor);
    importClassButton = makeButton(dataCard, "Import Class List", neutralColor);
    importAttendanceButton = makeButton(dataCard, "Import Attendance", neutralColor);
    saveButton->Bind(wxEVT_BUTTON, &MainFrame::onSave, this);
    loadButton->Bind(wxEVT_BUTTON, &MainFrame::onLoad, this);
    importClassButton->Bind(wxEVT_BUTTON, &MainFrame::onImportClassList, this);
    importAttendanceButton->Bind(wxEVT_BUTTON, &MainFrame::onImportAttendance, this);
    wxBoxSizer* dataButtons = new wxBoxSizer(wxHORIZONTAL);
    dataButtons->Add(saveButton, 0, wxALL, 5);
    dataButtons->Add(loadButton, 0, wxALL, 5);
    dataButtons->Add(importClassButton, 0, wxALL, 5);
    dataButtons->Add(importAttendanceButton, 0, wxALL, 5);
    dataCardSizer->Add(dataButtons, 0, wxLEFT | wxBOTTOM | wxRIGHT, 10);
    dataCard->SetSizer(dataCardSizer);
    dashSizer->Add(dataCard->GetParent(), 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);

    dashPage->SetSizer(dashSizer);
    book->AddPage(dashPage, "", true);

    wxPanel* studentsPage = new wxPanel(book);
    studentsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* studentsSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* detailsCard = makeCard(studentsPage);
    wxBoxSizer* detailsCardSizer = new wxBoxSizer(wxVERTICAL);
    detailsCardSizer->Add(cardTitle(detailsCard, "Student Details"), 0, wxALL, 14);
    wxFlexGridSizer* formSizer = new wxFlexGridSizer(2, 6, 10, 10);

    regNoField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(110, -1));
    nameField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(150, -1));
    deptField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(110, -1));
    semesterField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));
    cgpaField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));
    attendanceField = new wxTextCtrl(detailsCard, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));

    addFormRow(detailsCard, formSizer, "Reg No", regNoField);
    addFormRow(detailsCard, formSizer, "Name", nameField);
    addFormRow(detailsCard, formSizer, "Department", deptField);
    addFormRow(detailsCard, formSizer, "Semester", semesterField);
    addFormRow(detailsCard, formSizer, "CGPA", cgpaField);
    addFormRow(detailsCard, formSizer, "Attendance %", attendanceField);

    detailsCardSizer->Add(formSizer, 0, wxLEFT | wxBOTTOM | wxRIGHT, 14);
    detailsCard->SetSizer(detailsCardSizer);
    studentsSizer->Add(detailsCard->GetParent(), 0, wxEXPAND | wxALL, 12);

    wxPanel* actionsCard = makeCard(studentsPage);
    wxBoxSizer* actionsCardSizer = new wxBoxSizer(wxVERTICAL);
    actionsCardSizer->Add(cardTitle(actionsCard, "Actions"), 0, wxALL, 14);

    wxBoxSizer* buttonSizer1 = new wxBoxSizer(wxHORIZONTAL);
    PillButton* addButton = makeButton(actionsCard, "Add Request", addColor);
    updateButton = makeButton(actionsCard, "Update", neutralColor);
    deleteButton = makeButton(actionsCard, "Delete", deleteColor);
    undoButton = makeButton(actionsCard, "Undo Delete", neutralColor);

    addButton->Bind(wxEVT_BUTTON, &MainFrame::onAdd, this);
    updateButton->Bind(wxEVT_BUTTON, &MainFrame::onUpdate, this);
    deleteButton->Bind(wxEVT_BUTTON, &MainFrame::onDelete, this);
    undoButton->Bind(wxEVT_BUTTON, &MainFrame::onUndo, this);

    buttonSizer1->Add(addButton, 0, wxALL, 5);
    buttonSizer1->Add(updateButton, 0, wxALL, 5);
    buttonSizer1->Add(deleteButton, 0, wxALL, 5);
    buttonSizer1->Add(undoButton, 0, wxALL, 5);
    actionsCardSizer->Add(buttonSizer1, 0, wxLEFT, 9);

    wxBoxSizer* buttonSizer2 = new wxBoxSizer(wxHORIZONTAL);
    PillButton* searchButton = makeButton(actionsCard, "Search", neutralColor);
    PillButton* clearButton = makeButton(actionsCard, "Clear", neutralColor);
    PillButton* sortNameButton = makeButton(actionsCard, "Sort by Name", neutralColor);
    PillButton* sortCgpaButton = makeButton(actionsCard, "Sort by CGPA", neutralColor);
    PillButton* sortRegNoButton = makeButton(actionsCard, "Sort by RegNo", neutralColor);

    searchButton->Bind(wxEVT_BUTTON, &MainFrame::onSearch, this);
    clearButton->Bind(wxEVT_BUTTON, &MainFrame::onClear, this);
    sortNameButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByName, this);
    sortCgpaButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByCgpa, this);
    sortRegNoButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByRegNo, this);

    buttonSizer2->Add(searchButton, 0, wxALL, 5);
    buttonSizer2->Add(clearButton, 0, wxALL, 5);
    buttonSizer2->Add(sortNameButton, 0, wxALL, 5);
    buttonSizer2->Add(sortCgpaButton, 0, wxALL, 5);
    buttonSizer2->Add(sortRegNoButton, 0, wxALL, 5);
    actionsCardSizer->Add(buttonSizer2, 0, wxLEFT | wxBOTTOM, 9);

    actionsCard->SetSizer(actionsCardSizer);
    studentsSizer->Add(actionsCard->GetParent(), 0, wxEXPAND | wxLEFT | wxRIGHT, 12);

    wxPanel* recordsCard = makeCard(studentsPage);
    wxBoxSizer* recordsCardSizer = new wxBoxSizer(wxVERTICAL);
    recordsCardSizer->Add(cardTitle(recordsCard, "Records"), 0, wxALL, 14);
    listCtrl = new wxListCtrl(recordsCard, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
    listCtrl->SetBackgroundColour(fieldBg);
    listCtrl->SetForegroundColour(fieldText);
    listCtrl->InsertColumn(0, "Reg No", wxLIST_FORMAT_LEFT, 100);
    listCtrl->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 150);
    listCtrl->InsertColumn(2, "Department", wxLIST_FORMAT_LEFT, 110);
    listCtrl->InsertColumn(3, "Semester", wxLIST_FORMAT_LEFT, 80);
    listCtrl->InsertColumn(4, "CGPA", wxLIST_FORMAT_LEFT, 80);
    listCtrl->InsertColumn(5, "Attendance %", wxLIST_FORMAT_LEFT, 100);
    listCtrl->Bind(wxEVT_LIST_ITEM_SELECTED, &MainFrame::onListItemSelected, this);
    recordsCardSizer->Add(listCtrl, 1, wxEXPAND | wxLEFT | wxBOTTOM | wxRIGHT, 14);
    recordsCard->SetSizer(recordsCardSizer);

    studentsSizer->Add(recordsCard->GetParent(), 1, wxEXPAND | wxALL, 12);

    studentsPage->SetSizer(studentsSizer);
    book->AddPage(studentsPage, "", false);

    wxPanel* requestsPage = new wxPanel(book);
    requestsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* requestsSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* requestsCard = makeCard(requestsPage);
    wxBoxSizer* requestsCardSizer = new wxBoxSizer(wxVERTICAL);

    pendingBigLabel = new wxStaticText(requestsCard, wxID_ANY, "Pending Requests: 0");
    pendingBigLabel->SetForegroundColour(fieldText);
    pendingBigLabel->SetFont(displayFont(22));
    requestsCardSizer->Add(pendingBigLabel, 0, wxALL, 18);

    wxStaticText* info = new wxStaticText(requestsCard, wxID_ANY, "Faculty and Student requests wait here until Admin approves them.");
    info->SetForegroundColour(gold);
    requestsCardSizer->Add(info, 0, wxLEFT | wxBOTTOM, 18);

    approveButton = makeButton(requestsCard, "Approve Next", addColor);
    approveButton->Bind(wxEVT_BUTTON, &MainFrame::onApprove, this);
    requestsCardSizer->Add(approveButton, 0, wxLEFT | wxBOTTOM, 14);

    requestsCard->SetSizer(requestsCardSizer);
    requestsSizer->Add(requestsCard->GetParent(), 0, wxEXPAND | wxALL, 20);

    requestsPage->SetSizer(requestsSizer);
    book->AddPage(requestsPage, "", false);

    wxPanel* academicsPage = new wxPanel(book);
    academicsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* academicsSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* academicsCard = makeCard(academicsPage);
    wxBoxSizer* academicsCardSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* rulesInfo = new wxStaticText(academicsCard, wxID_ANY,
        "GIKI rules: 80% attendance required for final exam eligibility. CGPA below 2.00 means academic probation.");
    rulesInfo->SetForegroundColour(gold);
    academicsCardSizer->Add(rulesInfo, 0, wxALL, 18);

    wxBoxSizer* lookupSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* regNoLabel = new wxStaticText(academicsCard, wxID_ANY, "Reg No");
    regNoLabel->SetForegroundColour(gold);
    academicsRegNoField = new wxTextCtrl(academicsCard, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    styleField(academicsRegNoField);
    PillButton* checkButton = makeButton(academicsCard, "Check Status", addColor);
    checkButton->Bind(wxEVT_BUTTON, &MainFrame::onCheckAcademics, this);

    lookupSizer->Add(regNoLabel, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 14);
    lookupSizer->Add(academicsRegNoField, 0, wxALL, 10);
    lookupSizer->Add(checkButton, 0, wxALL, 10);
    academicsCardSizer->Add(lookupSizer, 0);

    academicsResultLabel = new wxStaticText(academicsCard, wxID_ANY, "");
    academicsResultLabel->SetForegroundColour(gold);
    academicsCardSizer->Add(academicsResultLabel, 0, wxALL, 18);

    academicsCard->SetSizer(academicsCardSizer);
    academicsSizer->Add(academicsCard->GetParent(), 0, wxEXPAND | wxALL, 20);

    academicsPage->SetSizer(academicsSizer);
    book->AddPage(academicsPage, "", false);

    contentSizer->Add(book, 1, wxEXPAND);
    content->SetSizer(contentSizer);
    rootSizer->Add(content, 1, wxEXPAND);

    panel->SetSizer(rootSizer);
}

void MainFrame::refreshList() {
    listCtrl->DeleteAllItems();
    int count;
    Student* all = repo.getAll(count);

    for (int i = 0; i < count; i++) {
        long index = listCtrl->InsertItem(i, wxString(all[i].regNo));
        listCtrl->SetItem(index, 1, wxString(all[i].name));
        listCtrl->SetItem(index, 2, wxString(all[i].department));
        listCtrl->SetItem(index, 3, wxString::Format("%d", all[i].semester));
        listCtrl->SetItem(index, 4, wxString::Format("%.2f", all[i].cgpa));
        listCtrl->SetItem(index, 5, wxString::Format("%d", all[i].attendance));

        if (i % 2 == 1) {
            listCtrl->SetItemBackgroundColour(index, stripeColor);
        }
    }

    totalLabel->SetLabel(wxString::Format("%d", count));
    delete[] all;
}

void MainFrame::refreshPendingLabel() {
    int pending = pendingQueue.totalPending();
    pendingLabel->SetLabel(wxString::Format("Pending: %d", pending));
    pendingBigLabel->SetLabel(wxString::Format("Pending Requests: %d", pending));
    pendingCountLabel->SetLabel(wxString::Format("%d", pending));
}

void MainFrame::updateButtonStates() {
    updateButton->Enable(canEdit(currentRole));
    deleteButton->Enable(canDelete(currentRole));
    undoButton->Enable(canDelete(currentRole));
    approveButton->Enable(currentRole == ADMIN);
    importClassButton->Enable(canAdd(currentRole));
    importAttendanceButton->Enable(canEdit(currentRole));
    updateButton->Refresh();
    deleteButton->Refresh();
    undoButton->Refresh();
    approveButton->Refresh();
    importClassButton->Refresh();
    importAttendanceButton->Refresh();
}

bool MainFrame::readForm(Student& outStudent) {
    outStudent.regNo = regNoField->GetValue().ToStdString();
    outStudent.name = nameField->GetValue().ToStdString();
    outStudent.department = deptField->GetValue().ToStdString();

    if (outStudent.regNo == "" || outStudent.name == "") {
        return false;
    }

    long semester = 0;
    semesterField->GetValue().ToLong(&semester);
    outStudent.semester = (int)semester;

    double cgpa = 0;
    cgpaField->GetValue().ToDouble(&cgpa);
    outStudent.cgpa = cgpa;

    long attendance = 0;
    attendanceField->GetValue().ToLong(&attendance);
    outStudent.attendance = (int)attendance;

    return true;
}

bool MainFrame::isInRange(Student s, wxString& errorMsg) {
    if (s.semester < 1 || s.semester > 8) {
        errorMsg = "Semester must be between 1 and 8";
        return false;
    }
    if (s.cgpa < 0.0 || s.cgpa > 4.0) {
        errorMsg = "CGPA must be between 0.0 and 4.0";
        return false;
    }
    if (s.attendance < 0 || s.attendance > 100) {
        errorMsg = "Attendance must be between 0 and 100";
        return false;
    }
    return true;
}

void MainFrame::clearForm() {
    regNoField->SetValue("");
    nameField->SetValue("");
    deptField->SetValue("");
    semesterField->SetValue("");
    cgpaField->SetValue("");
    attendanceField->SetValue("");
    regNoField->SetEditable(true);
}

void MainFrame::fillForm(Student s) {
    regNoField->SetValue(wxString(s.regNo));
    nameField->SetValue(wxString(s.name));
    deptField->SetValue(wxString(s.department));
    semesterField->SetValue(wxString::Format("%d", s.semester));
    cgpaField->SetValue(wxString::Format("%.2f", s.cgpa));
    attendanceField->SetValue(wxString::Format("%d", s.attendance));
    regNoField->SetEditable(false);
}

void MainFrame::onAdd(wxCommandEvent& evt) {
    Student s;
    if (!readForm(s)) {
        wxMessageBox("Please fill RegNo and Name", "Invalid Input");
        return;
    }

    wxString errorMsg;
    if (!isInRange(s, errorMsg)) {
        wxMessageBox(errorMsg, "Invalid Input");
        return;
    }

    if (canAdd(currentRole)) {
        if (!repo.addStudent(s)) {
            wxMessageBox("A student with this RegNo already exists", "Error");
            return;
        }
        refreshList();
    } else {
        if (!pendingQueue.enqueue(s)) {
            wxMessageBox("Request queue is full, try again later", "Error");
            return;
        }
        refreshPendingLabel();
        wxMessageBox("Request sent, waiting for Admin approval", "Pending");
    }
    clearForm();
}

void MainFrame::onApprove(wxCommandEvent& evt) {
    Student s;
    if (!pendingQueue.dequeue(s)) {
        wxMessageBox("No pending requests", "Info");
        return;
    }
    if (!repo.addStudent(s)) {
        wxMessageBox("A student with this RegNo already exists", "Error");
        return;
    }
    refreshList();
    refreshPendingLabel();
}

void MainFrame::onUpdate(wxCommandEvent& evt) {
    Student s;
    if (!readForm(s)) {
        wxMessageBox("Please fill RegNo and Name", "Invalid Input");
        return;
    }

    wxString errorMsg;
    if (!isInRange(s, errorMsg)) {
        wxMessageBox(errorMsg, "Invalid Input");
        return;
    }

    if (!repo.updateStudent(s)) {
        wxMessageBox("Student not found", "Error");
        return;
    }
    refreshList();
}

void MainFrame::onDelete(wxCommandEvent& evt) {
    string regNo = regNoField->GetValue().ToStdString();
    if (regNo == "") {
        wxMessageBox("Select a student first", "Info");
        return;
    }

    int answer = wxMessageBox("Delete this student?", "Confirm", wxYES_NO);
    if (answer != wxYES) {
        return;
    }

    if (!repo.removeStudent(regNo)) {
        wxMessageBox("Student not found", "Error");
        return;
    }
    refreshList();
    clearForm();
}

void MainFrame::onUndo(wxCommandEvent& evt) {
    if (!repo.undoDelete()) {
        wxMessageBox("Nothing to undo", "Info");
        return;
    }
    refreshList();
}

void MainFrame::onSearch(wxCommandEvent& evt) {
    string regNo = regNoField->GetValue().ToStdString();
    Student* found = repo.findStudent(regNo);
    if (found == NULL) {
        wxMessageBox("Student not found", "Search");
        return;
    }
    fillForm(*found);
}

void MainFrame::onClear(wxCommandEvent& evt) {
    clearForm();
}

void MainFrame::onSortByName(wxCommandEvent& evt) {
    repo.sortByName();
    refreshList();
}

void MainFrame::onSortByCgpa(wxCommandEvent& evt) {
    repo.sortByCgpa();
    refreshList();
}

void MainFrame::onSortByRegNo(wxCommandEvent& evt) {
    repo.sortByRegNo();
    refreshList();
}

void MainFrame::onSave(wxCommandEvent& evt) {
    FileManager::save(repo, dataFile);
    wxMessageBox("Saved", "Info");
}

void MainFrame::onLoad(wxCommandEvent& evt) {
    FileManager::load(repo, dataFile);
    refreshList();
}

void MainFrame::onImportClassList(wxCommandEvent& evt) {
    if (!canAdd(currentRole)) {
        wxMessageBox("Only Admin can import a class list", "Access Denied");
        return;
    }

    wxFileDialog dialog(this, "Import Class List", "", "", "CSV files (*.csv)|*.csv", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (dialog.ShowModal() != wxID_OK) {
        return;
    }

    int added = FileManager::importClassList(repo, dialog.GetPath().ToStdString());
    refreshList();
    wxMessageBox(wxString::Format("%d students added", added), "Import Complete");
}

void MainFrame::onImportAttendance(wxCommandEvent& evt) {
    if (!canEdit(currentRole)) {
        wxMessageBox("Only Admin or Faculty can import attendance", "Access Denied");
        return;
    }

    wxFileDialog dialog(this, "Import Attendance", "", "", "CSV files (*.csv)|*.csv", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (dialog.ShowModal() != wxID_OK) {
        return;
    }

    int updated = FileManager::importAttendance(repo, dialog.GetPath().ToStdString());
    refreshList();
    wxMessageBox(wxString::Format("%d students updated", updated), "Import Complete");
}

void MainFrame::onCheckAcademics(wxCommandEvent& evt) {
    string regNo = academicsRegNoField->GetValue().ToStdString();
    Student* found = repo.findStudent(regNo);
    if (found == NULL) {
        academicsResultLabel->SetLabel("Student not found");
        return;
    }

    wxString result;
    result << found->name << " (" << found->regNo << ")\n";
    result << "Attendance: " << found->attendance << "% - " << examEligibility(*found) << "\n";
    result << "CGPA: " << wxString::Format("%.2f", found->cgpa) << " - " << academicStanding(*found);
    academicsResultLabel->SetLabel(result);
}

void MainFrame::onRoleChanged(wxCommandEvent& evt) {
    int sel = roleChoice->GetSelection();
    Role chosen;
    if (sel == 0) chosen = ADMIN;
    else if (sel == 1) chosen = FACULTY;
    else chosen = STUDENT;

    if (chosen == ADMIN || chosen == FACULTY) {
        wxString prompt = (chosen == ADMIN) ? "Enter Admin password" : "Enter Faculty password";
        wxTextEntryDialog dialog(this, prompt, "Role Verification", "", wxOK | wxCANCEL | wxTE_PASSWORD);
        if (dialog.ShowModal() != wxID_OK || !checkPassword(chosen, dialog.GetValue().ToStdString())) {
            wxMessageBox("Incorrect password", "Access Denied");
            int oldSel = (currentRole == ADMIN) ? 0 : (currentRole == FACULTY) ? 1 : 2;
            roleChoice->SetSelection(oldSel);
            return;
        }
    }

    currentRole = chosen;
    updateButtonStates();
}

void MainFrame::onListItemSelected(wxListEvent& evt) {
    long index = evt.GetIndex();
    wxString regNo = listCtrl->GetItemText(index, 0);
    Student* found = repo.findStudent(regNo.ToStdString());
    if (found != NULL) {
        fillForm(*found);
    }
}

void MainFrame::onNavClicked(wxCommandEvent& evt) {
    wxObject* source = evt.GetEventObject();
    static const wxString titles[4] = {"Dashboard", "Students", "Requests", "Academics"};

    for (int i = 0; i < 4; i++) {
        bool selected = (source == navItems[i]);
        navItems[i]->setActive(selected);
        if (selected) {
            book->ChangeSelection(i);
            pageTitleLabel->SetLabel(titles[i]);
        }
    }
}

void MainFrame::onClose(wxCloseEvent& evt) {
    FileManager::save(repo, dataFile);
    Destroy();
}

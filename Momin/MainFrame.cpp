#include "MainFrame.h"
#include <wx/statline.h>
#include <wx/image.h>
#include <wx/notebook.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>
#include <wx/dcbuffer.h>
#include <wx/filedlg.h>

static wxString exeDir() {
    return wxFileName(wxStandardPaths::Get().GetExecutablePath()).GetPath();
}

static wxColour pageBg(14, 14, 16);
static wxColour headerBg(10, 10, 11);
static wxColour gold(201, 162, 77);
static wxColour fieldBg(30, 30, 33);
static wxColour fieldText(238, 236, 230);
static wxColour addColor(176, 139, 69);
static wxColour approveColor(87, 138, 113);
static wxColour updateColor(94, 126, 158);
static wxColour deleteColor(168, 75, 75);
static wxColour undoColor(96, 94, 112);
static wxColour neutralColor(40, 40, 44);
static wxColour stripeColor(42, 42, 46);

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
        dc.DrawRoundedRectangle(0, 0, size.GetWidth(), size.GetHeight(), size.GetHeight() / 2);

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

static void styleField(wxTextCtrl* field) {
    field->SetBackgroundColour(fieldBg);
    field->SetForegroundColour(fieldText);
}

static void styleBox(wxStaticBoxSizer* box) {
    box->GetStaticBox()->SetForegroundColour(gold);
    box->GetStaticBox()->SetFont(wxFont(11, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
}

static void addFormRow(wxPanel* panel, wxFlexGridSizer* sizer, wxString label, wxTextCtrl* field) {
    wxStaticText* text = new wxStaticText(panel, wxID_ANY, label);
    text->SetForegroundColour(gold);
    styleField(field);
    sizer->Add(text, 0, wxALIGN_CENTER_VERTICAL);
    sizer->Add(field);
}

MainFrame::MainFrame() : wxFrame(NULL, wxID_ANY, "Student Record Management System", wxDefaultPosition, wxSize(1020, 680)) {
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
    panel->SetBackgroundColour(pageBg);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* header = new wxPanel(panel);
    header->SetBackgroundColour(headerBg);
    wxBoxSizer* headerSizer = new wxBoxSizer(wxHORIZONTAL);

    wxImage logoImage(exeDir() + "/assets/giki_logo.png", wxBITMAP_TYPE_PNG);
    if (logoImage.IsOk()) {
        logoImage.Rescale(56, 56, wxIMAGE_QUALITY_HIGH);
        wxStaticBitmap* logo = new wxStaticBitmap(header, wxID_ANY, wxBitmap(logoImage));
        headerSizer->Add(logo, 0, wxALIGN_CENTER_VERTICAL | wxLEFT | wxTOP | wxBOTTOM, 10);
    }

    wxStaticText* title = new wxStaticText(header, wxID_ANY, "Student Record Management System");
    title->SetForegroundColour(fieldText);
    title->SetFont(displayFont(19));
    headerSizer->Add(title, 1, wxALIGN_CENTER_VERTICAL | wxLEFT, 12);

    wxStaticText* roleLabel = new wxStaticText(header, wxID_ANY, "Logged in as");
    roleLabel->SetForegroundColour(gold);
    headerSizer->Add(roleLabel, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 10);

    wxString roles[3] = {"Admin", "Faculty", "Student"};
    roleChoice = new wxChoice(header, wxID_ANY, wxDefaultPosition, wxDefaultSize, 3, roles);
    roleChoice->SetSelection(0);
    roleChoice->Bind(wxEVT_CHOICE, &MainFrame::onRoleChanged, this);
    headerSizer->Add(roleChoice, 0, wxALIGN_CENTER_VERTICAL | wxALL, 10);

    pendingLabel = new wxStaticText(header, wxID_ANY, "Pending: 0");
    pendingLabel->SetForegroundColour(gold);
    pendingLabel->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Segoe UI"));
    headerSizer->Add(pendingLabel, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 15);

    header->SetSizer(headerSizer);
    mainSizer->Add(header, 0, wxEXPAND);

    wxNotebook* notebook = new wxNotebook(panel, wxID_ANY);
    notebook->SetBackgroundColour(pageBg);

    wxPanel* dashPage = new wxPanel(notebook);
    dashPage->SetBackgroundColour(pageBg);
    wxBoxSizer* dashSizer = new wxBoxSizer(wxVERTICAL);

    totalLabel = new wxStaticText(dashPage, wxID_ANY, "Total Students: 0");
    totalLabel->SetForegroundColour(fieldText);
    totalLabel->SetFont(displayFont(22));
    dashSizer->Add(totalLabel, 0, wxALL, 20);

    PillButton* saveButton = makeButton(dashPage, "Save", addColor);
    PillButton* loadButton = makeButton(dashPage, "Load", undoColor);
    importClassButton = makeButton(dashPage, "Import Class List", approveColor);
    importAttendanceButton = makeButton(dashPage, "Import Attendance", updateColor);
    saveButton->Bind(wxEVT_BUTTON, &MainFrame::onSave, this);
    loadButton->Bind(wxEVT_BUTTON, &MainFrame::onLoad, this);
    importClassButton->Bind(wxEVT_BUTTON, &MainFrame::onImportClassList, this);
    importAttendanceButton->Bind(wxEVT_BUTTON, &MainFrame::onImportAttendance, this);
    wxBoxSizer* dataButtons = new wxBoxSizer(wxHORIZONTAL);
    dataButtons->Add(saveButton, 0, wxALL, 5);
    dataButtons->Add(loadButton, 0, wxALL, 5);
    dataButtons->Add(importClassButton, 0, wxALL, 5);
    dataButtons->Add(importAttendanceButton, 0, wxALL, 5);
    dashSizer->Add(dataButtons, 0, wxLEFT, 15);

    dashPage->SetSizer(dashSizer);
    notebook->AddPage(dashPage, "Dashboard");

    wxPanel* studentsPage = new wxPanel(notebook);
    studentsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* studentsSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticBoxSizer* detailsBox = new wxStaticBoxSizer(wxVERTICAL, studentsPage, "Student Details");
    styleBox(detailsBox);
    wxFlexGridSizer* formSizer = new wxFlexGridSizer(2, 6, 10, 10);

    regNoField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(110, -1));
    nameField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(150, -1));
    deptField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(110, -1));
    semesterField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));
    cgpaField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));
    attendanceField = new wxTextCtrl(studentsPage, wxID_ANY, "", wxDefaultPosition, wxSize(70, -1));

    addFormRow(studentsPage, formSizer, "Reg No", regNoField);
    addFormRow(studentsPage, formSizer, "Name", nameField);
    addFormRow(studentsPage, formSizer, "Department", deptField);
    addFormRow(studentsPage, formSizer, "Semester", semesterField);
    addFormRow(studentsPage, formSizer, "CGPA", cgpaField);
    addFormRow(studentsPage, formSizer, "Attendance %", attendanceField);

    detailsBox->Add(formSizer, 0, wxALL, 10);
    studentsSizer->Add(detailsBox, 0, wxEXPAND | wxALL, 12);

    wxStaticBoxSizer* actionsBox = new wxStaticBoxSizer(wxVERTICAL, studentsPage, "Actions");
    styleBox(actionsBox);

    wxBoxSizer* buttonSizer1 = new wxBoxSizer(wxHORIZONTAL);
    PillButton* addButton = makeButton(studentsPage, "Add Request", addColor);
    updateButton = makeButton(studentsPage, "Update", updateColor);
    deleteButton = makeButton(studentsPage, "Delete", deleteColor);
    undoButton = makeButton(studentsPage, "Undo Delete", undoColor);

    addButton->Bind(wxEVT_BUTTON, &MainFrame::onAdd, this);
    updateButton->Bind(wxEVT_BUTTON, &MainFrame::onUpdate, this);
    deleteButton->Bind(wxEVT_BUTTON, &MainFrame::onDelete, this);
    undoButton->Bind(wxEVT_BUTTON, &MainFrame::onUndo, this);

    buttonSizer1->Add(addButton, 0, wxALL, 5);
    buttonSizer1->Add(updateButton, 0, wxALL, 5);
    buttonSizer1->Add(deleteButton, 0, wxALL, 5);
    buttonSizer1->Add(undoButton, 0, wxALL, 5);
    actionsBox->Add(buttonSizer1, 0);

    wxBoxSizer* buttonSizer2 = new wxBoxSizer(wxHORIZONTAL);
    PillButton* searchButton = makeButton(studentsPage, "Search", neutralColor);
    PillButton* clearButton = makeButton(studentsPage, "Clear", neutralColor);
    PillButton* sortNameButton = makeButton(studentsPage, "Sort by Name", neutralColor);
    PillButton* sortCgpaButton = makeButton(studentsPage, "Sort by CGPA", neutralColor);
    PillButton* sortRegNoButton = makeButton(studentsPage, "Sort by RegNo", neutralColor);

    searchButton->Bind(wxEVT_BUTTON, &MainFrame::onSearch, this);
    clearButton->Bind(wxEVT_BUTTON, &MainFrame::onClear, this);
    sortNameButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByName, this);
    sortCgpaButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByCgpa, this);
    sortRegNoButton->Bind(wxEVT_BUTTON, &MainFrame::onSortByRegNo, this);

    buttonSizer2->Add(searchButton, 0, wxALL, 5);
    buttonSizer2->Add(clearButton, 0, wxALL, 5);
    buttonSizer2->Add(new wxStaticLine(studentsPage, wxID_ANY, wxDefaultPosition, wxSize(1, 28), wxLI_VERTICAL), 0, wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, 8);
    buttonSizer2->Add(sortNameButton, 0, wxALL, 5);
    buttonSizer2->Add(sortCgpaButton, 0, wxALL, 5);
    buttonSizer2->Add(sortRegNoButton, 0, wxALL, 5);
    actionsBox->Add(buttonSizer2, 0);

    studentsSizer->Add(actionsBox, 0, wxEXPAND | wxLEFT | wxRIGHT, 12);

    wxStaticBoxSizer* recordsBox = new wxStaticBoxSizer(wxVERTICAL, studentsPage, "Records");
    styleBox(recordsBox);
    listCtrl = new wxListCtrl(studentsPage, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
    listCtrl->SetBackgroundColour(fieldBg);
    listCtrl->SetForegroundColour(fieldText);
    listCtrl->InsertColumn(0, "Reg No", wxLIST_FORMAT_LEFT, 100);
    listCtrl->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 150);
    listCtrl->InsertColumn(2, "Department", wxLIST_FORMAT_LEFT, 110);
    listCtrl->InsertColumn(3, "Semester", wxLIST_FORMAT_LEFT, 80);
    listCtrl->InsertColumn(4, "CGPA", wxLIST_FORMAT_LEFT, 80);
    listCtrl->InsertColumn(5, "Attendance %", wxLIST_FORMAT_LEFT, 100);
    listCtrl->Bind(wxEVT_LIST_ITEM_SELECTED, &MainFrame::onListItemSelected, this);
    recordsBox->Add(listCtrl, 1, wxEXPAND | wxALL, 8);

    studentsSizer->Add(recordsBox, 1, wxEXPAND | wxALL, 12);

    studentsPage->SetSizer(studentsSizer);
    notebook->AddPage(studentsPage, "Students");

    wxPanel* requestsPage = new wxPanel(notebook);
    requestsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* requestsSizer = new wxBoxSizer(wxVERTICAL);

    pendingBigLabel = new wxStaticText(requestsPage, wxID_ANY, "Pending Requests: 0");
    pendingBigLabel->SetForegroundColour(fieldText);
    pendingBigLabel->SetFont(displayFont(22));
    requestsSizer->Add(pendingBigLabel, 0, wxALL, 20);

    wxStaticText* info = new wxStaticText(requestsPage, wxID_ANY, "Faculty and Student requests wait here until Admin approves them.");
    info->SetForegroundColour(gold);
    requestsSizer->Add(info, 0, wxLEFT | wxBOTTOM, 20);

    approveButton = makeButton(requestsPage, "Approve Next", approveColor);
    approveButton->Bind(wxEVT_BUTTON, &MainFrame::onApprove, this);
    requestsSizer->Add(approveButton, 0, wxLEFT, 15);

    requestsPage->SetSizer(requestsSizer);
    notebook->AddPage(requestsPage, "Requests");

    wxPanel* academicsPage = new wxPanel(notebook);
    academicsPage->SetBackgroundColour(pageBg);
    wxBoxSizer* academicsSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* rulesInfo = new wxStaticText(academicsPage, wxID_ANY,
        "GIKI rules: 80% attendance required for final exam eligibility. CGPA below 2.00 means academic probation.");
    rulesInfo->SetForegroundColour(gold);
    academicsSizer->Add(rulesInfo, 0, wxALL, 20);

    wxBoxSizer* lookupSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* regNoLabel = new wxStaticText(academicsPage, wxID_ANY, "Reg No");
    regNoLabel->SetForegroundColour(gold);
    academicsRegNoField = new wxTextCtrl(academicsPage, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    styleField(academicsRegNoField);
    PillButton* checkButton = makeButton(academicsPage, "Check Status", addColor);
    checkButton->Bind(wxEVT_BUTTON, &MainFrame::onCheckAcademics, this);

    lookupSizer->Add(regNoLabel, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 15);
    lookupSizer->Add(academicsRegNoField, 0, wxALL, 10);
    lookupSizer->Add(checkButton, 0, wxALL, 10);
    academicsSizer->Add(lookupSizer, 0);

    academicsResultLabel = new wxStaticText(academicsPage, wxID_ANY, "");
    academicsResultLabel->SetForegroundColour(gold);
    academicsSizer->Add(academicsResultLabel, 0, wxALL, 20);

    academicsPage->SetSizer(academicsSizer);
    notebook->AddPage(academicsPage, "Academics");

    mainSizer->Add(notebook, 1, wxEXPAND | wxALL, 10);

    panel->SetSizer(mainSizer);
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

    totalLabel->SetLabel(wxString::Format("Total Students: %d", count));
    delete[] all;
}

void MainFrame::refreshPendingLabel() {
    int pending = pendingQueue.totalPending();
    pendingLabel->SetLabel(wxString::Format("Pending: %d", pending));
    pendingBigLabel->SetLabel(wxString::Format("Pending Requests: %d", pending));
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

void MainFrame::onClose(wxCloseEvent& evt) {
    FileManager::save(repo, dataFile);
    Destroy();
}

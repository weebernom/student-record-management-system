#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "../Qasim/StudentRepository.h"
#include "../Noor/FileManager.h"
#include "../Noor/RequestQueue.h"
#include "../Noor/Role.h"

class PillButton;

class MainFrame : public wxFrame {
public:
    MainFrame();

private:
    StudentRepository repo;
    RequestQueue pendingQueue;
    Role currentRole;
    string dataFile;

    wxListCtrl* listCtrl;
    wxTextCtrl* regNoField;
    wxTextCtrl* nameField;
    wxTextCtrl* deptField;
    wxTextCtrl* semesterField;
    wxTextCtrl* cgpaField;
    wxTextCtrl* attendanceField;
    wxChoice* roleChoice;
    wxStaticText* pendingLabel;
    wxStaticText* totalLabel;
    wxStaticText* pendingBigLabel;
    wxTextCtrl* academicsRegNoField;
    wxStaticText* academicsResultLabel;

    PillButton* updateButton;
    PillButton* deleteButton;
    PillButton* approveButton;
    PillButton* undoButton;
    PillButton* importClassButton;
    PillButton* importAttendanceButton;

    void buildUi();
    void refreshList();
    void refreshPendingLabel();
    void updateButtonStates();
    bool readForm(Student& outStudent);
    bool isInRange(Student s, wxString& errorMsg);
    void clearForm();
    void fillForm(Student s);

    void onAdd(wxCommandEvent& evt);
    void onApprove(wxCommandEvent& evt);
    void onUpdate(wxCommandEvent& evt);
    void onDelete(wxCommandEvent& evt);
    void onUndo(wxCommandEvent& evt);
    void onSearch(wxCommandEvent& evt);
    void onClear(wxCommandEvent& evt);
    void onSortByName(wxCommandEvent& evt);
    void onSortByCgpa(wxCommandEvent& evt);
    void onSortByRegNo(wxCommandEvent& evt);
    void onSave(wxCommandEvent& evt);
    void onLoad(wxCommandEvent& evt);
    void onImportClassList(wxCommandEvent& evt);
    void onImportAttendance(wxCommandEvent& evt);
    void onRoleChanged(wxCommandEvent& evt);
    void onCheckAcademics(wxCommandEvent& evt);
    void onListItemSelected(wxListEvent& evt);
    void onClose(wxCloseEvent& evt);
};

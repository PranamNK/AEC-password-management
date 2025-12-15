#include "ui/DashboardWindow.hpp"
#include "ui/Theme.hpp"
#include "ui/CredentialFormWindow.hpp"
#include "core/ClipboardHelper.hpp"
#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/fl_ask.H>
#include <FL/Fl.H>
#include <iostream>
#include <fstream>
#include <algorithm>

class CredentialCard : public Fl_Group {
public:
    CredentialCard(int x, int y, int w, int h, const Credential& cred, AppController& ctrl, DashboardWindow& dash)
        : Fl_Group(x, y, w, h), credential(cred), controller(ctrl), dashboard(dash) {
        
        this->box(FL_FLAT_BOX);
        this->color(Theme::PANEL);
        
        siteLabel = new Fl_Box(x + 10, y + 5, w - 240, 25, credential.site.c_str());
        siteLabel->labelfont(FL_BOLD);
        siteLabel->labelsize(16);
        siteLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        siteLabel->labelcolor(Theme::TEXT);
        
        userLabel = new Fl_Box(x + 10, y + 30, w - 240, 20, credential.username.c_str());
        userLabel->labelsize(12);
        userLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        userLabel->labelcolor(fl_rgb_color(200, 200, 200));
        
        passLabel = new Fl_Box(x + 10, y + 50, w - 240, 20, "********");
        passLabel->labelsize(12);
        passLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        passLabel->labelcolor(Theme::TEXT);
        
        copyBtn = new Fl_Button(x + w - 210, y + 25, 60, 25, "Copy");
        copyBtn->color(Theme::ACCENT_HOVER);
        copyBtn->labelcolor(Theme::TEXT);
        copyBtn->box(FL_FLAT_BOX);
        copyBtn->labelsize(12);
        copyBtn->callback(copyCallback, this);

        showBtn = new Fl_Button(x + w - 140, y + 25, 60, 25, "Show");
        showBtn->color(Theme::ACCENT);
        showBtn->labelcolor(Theme::TEXT);
        showBtn->box(FL_FLAT_BOX);
        showBtn->labelsize(12);
        showBtn->callback(showCallback, this);
        
        delBtn = new Fl_Button(x + w - 70, y + 25, 60, 25, "Delete");
        delBtn->color(Theme::DANGER);
        delBtn->labelcolor(Theme::TEXT);
        delBtn->box(FL_FLAT_BOX);
        delBtn->labelsize(12);
        delBtn->callback(deleteCallback, this);

        this->end();
    }
    
private:
    Credential credential;
    AppController& controller;
    DashboardWindow& dashboard;
    
    Fl_Box* siteLabel;
    Fl_Box* userLabel;
    Fl_Box* passLabel;
    Fl_Button* copyBtn;
    Fl_Button* showBtn;
    Fl_Button* delBtn;
    bool showingPass = false;
    
    static void showCallback(Fl_Widget* w, void* data) {
        CredentialCard* self = (CredentialCard*)data;
        self->showingPass = !self->showingPass;
        if (self->showingPass) {
            self->passLabel->label(self->credential.password.c_str());
            self->showBtn->label("Hide");
        } else {
            self->passLabel->label("********");
            self->showBtn->label("Show");
        }
        self->redraw();
    }
    
    static void deleteCallback(Fl_Widget* w, void* data) {
        CredentialCard* self = (CredentialCard*)data;
        if (fl_choice("Are you sure you want to delete '%s'?", "Cancel", "Delete", 0, self->credential.site.c_str()) == 1) {
            self->controller.deleteCredential(self->credential.id);
            self->dashboard.requestRefresh();
        }
    }

    static void copyCallback(Fl_Widget* w, void* data) {
        CredentialCard* self = (CredentialCard*)data;
        ClipboardHelper::copyText(self->credential.password);
        self->copyBtn->label("Copied!");
        Fl::add_timeout(1.0, revertCopyLabel, self);
    }

    static void revertCopyLabel(void* data) {
        CredentialCard* self = (CredentialCard*)data;
        self->copyBtn->label("Copy");
        self->copyBtn->redraw();
    }
};

DashboardWindow::DashboardWindow(AppController& ctrl) 
    : Fl_Window(800, 600, "SecureVault++ Dashboard"), controller(ctrl) {
    this->color(Theme::BACKGROUND);
    setupUI();
    this->end();
    this->show();
    refreshList();
}

void DashboardWindow::setupUI() {
    titleLabel = new Fl_Box(20, 10, 200, 30, "My Vault");
    titleLabel->labelfont(FL_BOLD);
    titleLabel->labelsize(20);
    titleLabel->labelcolor(Theme::TEXT);
    titleLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    
    searchInput = new Fl_Input(240, 10, 300, 30);
    searchInput->color(Theme::INPUT_BG);
    searchInput->textcolor(Theme::TEXT);
    searchInput->box(FL_FLAT_BOX);
    searchInput->callback(searchCallback, this);
    searchInput->when(FL_WHEN_CHANGED); 

    addButton = new Fl_Button(700, 10, 80, 30, "+ Add");
    addButton->color(Theme::SUCCESS);
    addButton->labelcolor(Theme::TEXT);
    addButton->box(FL_FLAT_BOX);
    addButton->callback(addCallback, this);
    
    scrollArea = new Fl_Scroll(20, 50, 760, 530);
    scrollArea->type(Fl_Scroll::VERTICAL);
    scrollArea->box(FL_FLAT_BOX);
    scrollArea->color(Theme::BACKGROUND); 
    scrollArea->end();
}

void DashboardWindow::addCallback(Fl_Widget* w, void* data) {
    DashboardWindow* win = (DashboardWindow*)data;
    win->showAddDialog();
}

void DashboardWindow::searchCallback(Fl_Widget* w, void* data) {
    DashboardWindow* win = (DashboardWindow*)data;
    std::string q = win->searchInput->value();
    win->refreshList(q);
}

void DashboardWindow::showAddDialog() {
    CredentialFormWindow* form = new CredentialFormWindow(controller);
    form->set_modal();
    form->show();
    while (form->shown()) Fl::wait();
    delete form;
    refreshList(searchInput->value());
}

void DashboardWindow::requestRefresh() {
    refreshList(searchInput->value());
}

void DashboardWindow::refreshList(const std::string& query) {
    scrollArea->clear();
    scrollArea->begin(); 
    
    auto creds = controller.getAllCredentials();
    
    if (!query.empty()) {
        std::string qLower = query;
        std::transform(qLower.begin(), qLower.end(), qLower.begin(), ::tolower);
        
        auto it = std::remove_if(creds.begin(), creds.end(), [&](const Credential& c) {
            std::string s = c.site;
            std::string u = c.username;
            std::transform(s.begin(), s.end(), s.begin(), ::tolower);
            std::transform(u.begin(), u.end(), u.begin(), ::tolower);
            return (s.find(qLower) == std::string::npos && u.find(qLower) == std::string::npos);
        });
        creds.erase(it, creds.end());
    }

    int y = 50; 
    int h = 80;
    int gap = 10;
    
    int currentY = 0;
    
    for (const auto& c : creds) {
        new CredentialCard(20, 50 + currentY, 740, h, c, controller, *this);
        currentY += h + gap;
    }
    
    scrollArea->end();
    scrollArea->redraw();
    scrollArea->init_sizes(); 
}

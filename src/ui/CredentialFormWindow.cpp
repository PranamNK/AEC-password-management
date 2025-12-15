#include "ui/CredentialFormWindow.hpp"
#include "ui/Theme.hpp"
#include <iostream>

CredentialFormWindow::CredentialFormWindow(AppController& ctrl, const Credential* existing)
    : Fl_Window(400, 350, existing ? "Edit Credential" : "Add Credential"), controller(ctrl) {
    
    isEditing = (existing != nullptr);
    if (isEditing) existingId = existing->id;
    
    this->color(Theme::BACKGROUND);
    setupUI();
    
    if (isEditing && existing) {
        siteInput->value(existing->site.c_str());
        userInput->value(existing->username.c_str());
        passInput->value(existing->password.c_str());
        descInput->value(existing->description.c_str());
    }
    
    this->end();
}

void CredentialFormWindow::setupUI() {
    int lblW = 80;
    int inpW = 280;
    int rowH = 30;
    int gap = 15;
    int y = 20;
    
    auto createInput = [&](const char* lbl, int yPos) -> Fl_Input* {
        Fl_Box* label = new Fl_Box(10, yPos, lblW, rowH, lbl);
        label->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE);
        label->labelcolor(Theme::TEXT);
        
        Fl_Input* inp = new Fl_Input(100, yPos, inpW, rowH);
        inp->color(Theme::INPUT_BG);
        inp->textcolor(Theme::TEXT);
        inp->box(FL_FLAT_BOX);
        return inp;
    };
    
    siteInput = createInput("Site:", y); y += rowH + gap;
    userInput = createInput("User:", y); y += rowH + gap;
    
    Fl_Box* pl = new Fl_Box(10, y, lblW, rowH, "Pass:");
    pl->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE);
    pl->labelcolor(Theme::TEXT);
    passInput = new Fl_Secret_Input(100, y, inpW, rowH);
    passInput->color(Theme::INPUT_BG);
    passInput->textcolor(Theme::TEXT);
    passInput->box(FL_FLAT_BOX);
    y += rowH + gap;
    
    descInput = createInput("Notes:", y); y += rowH + gap + 10;
    
    saveBtn = new Fl_Button(100, y, 100, 35, "Save");
    saveBtn->color(Theme::SUCCESS);
    saveBtn->labelcolor(Theme::TEXT);
    saveBtn->box(FL_FLAT_BOX);
    saveBtn->callback(saveCallback, this);
    
    cancelBtn = new Fl_Button(210, y, 100, 35, "Cancel");
    cancelBtn->color(Theme::DANGER);
    cancelBtn->labelcolor(Theme::TEXT);
    cancelBtn->box(FL_FLAT_BOX);
    cancelBtn->callback(cancelCallback, this);
}

void CredentialFormWindow::saveCallback(Fl_Widget* w, void* data) {
    ((CredentialFormWindow*)data)->handleSave();
}

void CredentialFormWindow::cancelCallback(Fl_Widget* w, void* data) {
    ((CredentialFormWindow*)data)->hide();
}

void CredentialFormWindow::handleSave() {
    std::string site = siteInput->value();
    std::string user = userInput->value();
    std::string pass = passInput->value();
    std::string desc = descInput->value();
    
    if (site.empty() || user.empty() || pass.empty()) {
        return; 
    }
    
    if (isEditing) {
        Credential c;
        c.id = existingId;
        c.site = site; c.username = user; c.password = pass; c.description = desc;
        controller.updateCredential(c);
    } else {
        controller.addCredential(site, user, pass, desc);
    }
    
    this->hide();
}

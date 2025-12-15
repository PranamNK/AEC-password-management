#ifndef CREDENTIAL_FORM_WINDOW_HPP
#define CREDENTIAL_FORM_WINDOW_HPP

#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Secret_Input.H>
#include <FL/Fl_Button.H>
#include "core/AppController.hpp"

class CredentialFormWindow : public Fl_Window {
public:
    CredentialFormWindow(AppController& controller, const Credential* existing = nullptr);
    
private:
    AppController& controller;
    std::string existingId;
    bool isEditing;
    
    Fl_Input* siteInput;
    Fl_Input* userInput;
    Fl_Secret_Input* passInput;
    Fl_Input* descInput;
    Fl_Button* saveBtn;
    Fl_Button* cancelBtn;
    
    void setupUI();
    static void saveCallback(Fl_Widget* w, void* data);
    static void cancelCallback(Fl_Widget* w, void* data);
    
    void handleSave();
};

#endif

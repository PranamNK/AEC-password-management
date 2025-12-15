#include "ui/LoginWindow.hpp"
#include "ui/Theme.hpp"
#include <iostream>

LoginWindow::LoginWindow(AppController& ctrl, std::function<void()> onSuccess) 
    : Fl_Window(400, 300, "SecureVault++ Login"), controller(ctrl), onLoginSuccess(onSuccess) {
    this->color(Theme::BACKGROUND);
    setupUI();
    this->end();
    this->show(); 
}

void LoginWindow::setupUI() {
    bool isSetup = controller.isSetupRequired();
    
    titleLabel = new Fl_Box(0, 40, 400, 40, isSetup ? "Setup Master Password" : "Login to SecureVault++");
    titleLabel->labelfont(FL_BOLD);
    titleLabel->labelsize(24);
    titleLabel->labelcolor(Theme::TEXT);
    
    passwordInput = new Fl_Secret_Input(100, 120, 200, 30);
    passwordInput->color(Theme::INPUT_BG);
    passwordInput->textcolor(Theme::TEXT);
    passwordInput->box(FL_FLAT_BOX);
    passwordInput->selection_color(Theme::ACCENT);
    
    actionButton = new Fl_Button(100, 180, 200, 35, isSetup ? "Create Vault" : "Unlock Vault");
    actionButton->color(Theme::ACCENT);
    actionButton->labelcolor(Theme::TEXT);
    actionButton->box(FL_FLAT_BOX);
    actionButton->callback(loginCallback, this);
    
    statusLabel = new Fl_Box(0, 240, 400, 20, "");
    statusLabel->labelcolor(Theme::DANGER);
    statusLabel->labelsize(12);
}

void LoginWindow::loginCallback(Fl_Widget* w, void* data) {
    LoginWindow* win = (LoginWindow*)data;
    win->handleLogin();
}

void LoginWindow::handleLogin() {
    std::string pass = passwordInput->value();
    if (pass.empty()) {
        statusLabel->label("Password cannot be empty");
        statusLabel->redraw();
        return;
    }
    
    bool isSetup = controller.isSetupRequired();
    
    if (isSetup) {
        controller.setupMasterPassword(pass);
        statusLabel->labelcolor(Theme::SUCCESS);
        statusLabel->label("Vault Created!");
        statusLabel->redraw();
        Fl::wait(0.5); 
        onLoginSuccess();
        this->hide();
    } else {
        if (controller.login(pass)) {
            statusLabel->label("");
            onLoginSuccess();
            this->hide();
        } else {
             statusLabel->label("Incorrect Password!");
             statusLabel->redraw();
             passwordInput->value("");
        }
    }
}

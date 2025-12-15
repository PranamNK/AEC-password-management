#ifndef LOGIN_WINDOW_HPP
#define LOGIN_WINDOW_HPP

#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Secret_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <functional>
#include <string>
#include "core/AppController.hpp"

class LoginWindow : public Fl_Window {
public:
    LoginWindow(AppController& controller, std::function<void()> onLoginSuccess);
    
private:
    AppController& controller;
    std::function<void()> onLoginSuccess;
    
    Fl_Box* titleLabel;
    Fl_Secret_Input* passwordInput;
    Fl_Button* actionButton;
    Fl_Box* statusLabel;
    
    void setupUI();
    static void loginCallback(Fl_Widget* w, void* data);
    void handleLogin();
};

#endif

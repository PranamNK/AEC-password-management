#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include "core/AppController.hpp"
#include "ui/LoginWindow.hpp"
#include "ui/DashboardWindow.hpp"
#include <iostream>

int main(int argc, char** argv) {
    Fl::scheme("gleam");
    
    AppController controller("securevault.dat");
    
    DashboardWindow* dashboard = nullptr;
    
    auto onLoginSuccess = [&]() {
        dashboard = new DashboardWindow(controller);
    };
    
    LoginWindow loginWin(controller, onLoginSuccess);
    
    return Fl::run();
}

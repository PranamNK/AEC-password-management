#ifndef DASHBOARD_WINDOW_HPP
#define DASHBOARD_WINDOW_HPP

#include <FL/Fl_Window.H>
#include <FL/Fl_Scroll.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Input.H>
#include "core/AppController.hpp"
#include <vector>

class DashboardWindow : public Fl_Window {
public:
    DashboardWindow(AppController& controller);
    
private:
    AppController& controller;
    Fl_Scroll* scrollArea;
    Fl_Button* addButton;
    Fl_Box* titleLabel;
    
    Fl_Input* searchInput;
    Fl_Button* searchBtn;
    
    void setupUI();
    void refreshList(const std::string& query = "");
    
    static void addCallback(Fl_Widget* w, void* data);
    static void searchCallback(Fl_Widget* w, void* data);
    
    void showAddDialog();
    
public:
    void requestRefresh();
};

#endif

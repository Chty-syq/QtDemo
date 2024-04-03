//
// Created by syq on 24-3-26.
//

#pragma once
#include <iostream>
#include <utility>
#include <memory>
#include "ui/view.hpp"

class App {
private:
    std::shared_ptr<View> view;

public:
    App();
    void Run();
};

App::App() {
    view = std::make_shared<View>();
};

void App::Run() {
    view->show();
}

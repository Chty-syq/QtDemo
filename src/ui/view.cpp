//
// Created by syq on 24-3-26.
//

// You may need to build the project (run Qt uic code generator) to get "ui_View.h" resolved

#include "view.hpp"
#include "ui_view.h"


View::View(QWidget *parent) : QMainWindow(parent), ui(new Ui::View) {
    ui->setupUi(this);
    this->opengl_widget = std::shared_ptr<OpenGLWidget>(ui->opengl_widget);

    //connect(button.get(), SIGNAL(clicked()), QApplication::instance(), SLOT(quit()));
//    connect(button.get(), SIGNAL(clicked(bool)), this, SLOT(SlotButtonClicked(bool)));
//    connect(button.get(), SIGNAL(clicked(bool)), QApplication::instance(), SLOT(aboutQt()));
//    connect(this, SIGNAL(SignalCounterReached()), QApplication::instance(), SLOT(quit()));
//    connect(slider.get(), SIGNAL(valueChanged(int)), bar.get(), SLOT(setValue(int)));
}

View::~View() {
    delete ui;
}

//
// Created by syq on 24-3-26.
//

// You may need to build the project (run Qt uic code generator) to get "ui_View.h" resolved

#include "view.hpp"
#include "ui_view.h"


View::View(QWidget *parent) : QMainWindow(parent), ui(new Ui::View) {
    ui->setupUi(this);
    this->LoadToolBar();
    this->opengl_widget = std::shared_ptr<OpenGLWidget>(ui->opengl_widget);
    this->pose_default_button = std::shared_ptr<QPushButton>(ui->pose_default_button);

    connect(pose_default_button.get(), &QPushButton::clicked, this, [=](){
        this->opengl_widget->SetPoseDefault();
    });
}

View::~View() {
    delete ui;
}

void View::LoadToolBar() {
    tool_bar = std::make_shared<QToolBar>(this);
    tool_bar->setFixedHeight(40);
    addToolBar(tool_bar.get());

    action_load_mesh = std::make_shared<QAction>("Load Mesh", this);
    action_load_mesh->setIcon(QIcon("://icons/folder.png"));

    tool_bar->addAction(action_load_mesh.get());
    tool_bar->addSeparator();
    connect(action_load_mesh.get(), &QAction::triggered, this, [=]() {
        this->LoadMesh();
    });
}

void View::LoadMesh() {
    auto paths = QFileDialog::getOpenFileNames(this);
    for(const auto &path: paths) {
        this->opengl_widget->AddMesh(path);
    }
    this->opengl_widget->update();
}

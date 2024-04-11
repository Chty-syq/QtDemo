//
// Created by syq on 24-3-26.
//

// You may need to build the project (run Qt uic code generator) to get "ui_View.h" resolved

#include "view.hpp"
#include "ui_view.h"

View::View(QWidget *parent) : QMainWindow(parent), ui(new Ui::View) {
    ui->setupUi(this);
    this->RegisterUI();
    this->RegisterActions();
}

View::~View() { delete ui; }

void View::RegisterUI() {
    this->opengl_widget = std::shared_ptr<OpenGLWidget>(ui->opengl_widget);
    this->pose_default_button = std::shared_ptr<QPushButton>(ui->pose_default_button);
    this->step_slider = std::shared_ptr<QSlider>(ui->step_slider);
    this->ortho_checkbox = std::shared_ptr<QCheckBox>(ui->ortho_checkbox);
    this->overlay_checkbox = std::shared_ptr<QCheckBox>(ui->overlay_checkbox);

    this->action_load_mesh = std::make_shared<QAction>("Load Mesh", this);
    this->action_load_mesh->setIcon(QIcon("://icons/folder.png"));

    this->tool_bar = std::make_shared<QToolBar>(this);
    this->tool_bar->setFixedHeight(40);
    this->tool_bar->addAction(action_load_mesh.get());
    this->tool_bar->addSeparator();
    this->addToolBar(tool_bar.get());

    this->timer = std::make_shared<QTimer>();
}

void View::RegisterActions() {
    auto tm = opengl_widget->tooth_manager;
    connect(pose_default_button.get(), &QPushButton::clicked, this, [=](){
        this->opengl_widget->SetPoseDefault();
    });
    connect(step_slider.get(), &QSlider::valueChanged, this, [=](int step) {
        tm->LoadStep(step);
        this->opengl_widget->update();
    });
    connect(ortho_checkbox.get(), &QCheckBox::stateChanged, this, [=](int status) {
        this->opengl_widget->is_ortho = status;
        this->opengl_widget->update();
    });
    connect(overlay_checkbox.get(), &QCheckBox::stateChanged, this, [=](int status) {
        this->opengl_widget->is_overlay = status;
        this->opengl_widget->update();
    });
    connect(action_load_mesh.get(), &QAction::triggered, this, [=]() {
        auto path = QFileDialog::getOpenFileName(this);
        tm->LoadCase(path);
        this->opengl_widget->update();
        this->step_slider->setMaximum(opengl_widget->tooth_manager->num_steps - 1);
    });
    connect(timer.get(), &QTimer::timeout, this, [=]() {
        if(!tm->pause) this->step_slider->setValue((tm->cur + 1) % tm->num_steps);
    });
    timer->start(100);
}

//
// Created by syq on 24-3-26.
//

// You may need to build the project (run Qt uic code generator) to get "ui_View.h" resolved

#include "view.hpp"
#include "ui_view.h"

View::View(QWidget *parent) : QMainWindow(parent), ui(new Ui::View) {
    ui->setupUi(this);

    this->setWindowTitle("Auto-Step Viewer");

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
    this->collide_table = std::shared_ptr<QTableView>(ui->collide_table);

    this->action_load_mesh = std::make_shared<QAction>("Load Mesh", this);
    this->action_load_mesh->setIcon(QIcon("://icons/folder.png"));

    this->tool_bar = std::make_shared<QToolBar>(this);
    this->tool_bar->setFixedHeight(40);
    this->tool_bar->addAction(action_load_mesh.get());
    this->tool_bar->addSeparator();
    this->addToolBar(tool_bar.get());

    this->timer = std::make_shared<QTimer>();
    this->UpdateTable();
}

void View::RegisterActions() {
    auto tm = opengl_widget->tooth_manager;
    connect(pose_default_button.get(), &QPushButton::clicked, this, [=](){
        this->opengl_widget->SetPoseDefault();
    });
    connect(step_slider.get(), &QSlider::valueChanged, this, [=](int step) {
        tm->set_step(step);
        this->UpdateTable();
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
        if (path.isEmpty()) return;
        tm->set_case(path);
        this->UpdateTable();
        this->opengl_widget->update();
        this->step_slider->setMaximum(opengl_widget->tooth_manager->num_steps - 1);
    });
    connect(timer.get(), &QTimer::timeout, this, [=]() {
        if(!tm->pause) this->step_slider->setValue((tm->cur + 1) % tm->num_steps);
    });
    timer->start(100);
}

void View::UpdateTable() {
    this->collide_model = std::make_shared<QStandardItemModel>();
    QStringList h_labels = {"L", "R", "O", "OL", "OR"};
    QStringList v_labels = {};

    if (this->opengl_widget->tooth_manager->cur < this->opengl_widget->tooth_manager->distances.size()) {
        auto distance = this->opengl_widget->tooth_manager->distances[this->opengl_widget->tooth_manager->cur];
        auto tids = this->opengl_widget->tooth_manager->tids;
        for(int i = 0; i < tids.size(); ++i) {
            auto &tid = tids[i];
            auto &info = distance[tid];
            v_labels.push_back(QString::number(tid));
            for(int k = 0; k < info.size(); ++k) {
                int &neibor = info[k].first;
                auto item = new QStandardItem();
                if (neibor) {
                    double v = std::round(info[k].second * 1000.0) / 1000.0;
                    item->setText(QString::number(v));
                    item->setForeground(v >= 0 ? Qt::darkGreen: Qt::darkRed);
                } else {
                    item->setText("/");
                }
                item->setTextAlignment(Qt::AlignCenter);
                this->collide_model->setItem(i, k, item);
            }
        }
    } else {
        for(int i = 17; i >= 11; --i)  v_labels.push_back(QString::number(i));
        for(int i = 21; i <= 27; ++i)  v_labels.push_back(QString::number(i));
        for(int i = 37; i >= 31; --i)  v_labels.push_back(QString::number(i));
        for(int i = 41; i <= 47; ++i)  v_labels.push_back(QString::number(i));
    }

    this->collide_model->setHorizontalHeaderLabels(h_labels);
    this->collide_model->setVerticalHeaderLabels(v_labels);
    this->collide_table->setModel(this->collide_model.get());
    this->collide_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    this->collide_table->verticalHeader()->setDefaultSectionSize(20);
    this->collide_table->show();
}

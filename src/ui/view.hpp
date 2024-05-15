//
// Created by syq on 24-3-26.
//
#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QProgressBar>
#include <QSlider>
#include <QToolBar>
#include <QFileDialog>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QTableView>
#include <memory>
#include <QStandardItemModel>
#include "OpenGLWidget.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { class View; }
QT_END_NAMESPACE

class View : public QMainWindow {
Q_OBJECT

public:
    explicit View(QWidget *parent = nullptr);
    ~View() override;

private:
    Ui::View *ui;
    std::shared_ptr<QToolBar> tool_bar;
    std::shared_ptr<QAction> action_load_mesh;
    std::shared_ptr<OpenGLWidget> opengl_widget;
    std::shared_ptr<QSlider> step_slider;
    std::shared_ptr<QPushButton> pose_default_button;
    std::shared_ptr<QCheckBox> ortho_checkbox;
    std::shared_ptr<QCheckBox> overlay_checkbox;
    std::shared_ptr<QTableView> collide_table;
    std::shared_ptr<QStandardItemModel> collide_model;

    std::shared_ptr<QTimer> timer;

    void RegisterUI();
    void RegisterActions();
    void UpdateTable();
};


//
// Created by syq on 24-3-26.
//
#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QProgressBar>
#include <QSlider>
#include <memory>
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
    std::shared_ptr<OpenGLWidget> opengl_widget;
};


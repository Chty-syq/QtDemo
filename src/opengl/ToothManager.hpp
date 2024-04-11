//
// Created by syq on 24-4-8.
//

#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QtMath>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include "Mesh.hpp"
#include "common/converter.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

class Tooth {
public:
    std::shared_ptr<Mesh> mesh;
    QMatrix4x4 transform;
    explicit Tooth(const std::shared_ptr<Mesh> &mesh);
    void set_transform(QMatrix4x4 transform_);
    void set_transform(QVector3D trans, QQuaternion rotate);
};

class ToothManager {
public:
    std::map<std::string, std::shared_ptr<Tooth>> tooth_dict;
    std::map<std::string, std::vector<std::pair<QVector3D, QQuaternion>>> step_info;

    std::map<std::string, std::shared_ptr<Tooth>> tooth_dict_s;
    int cur = 0;
    int num_steps = 0;

    bool pause = true;

    explicit ToothManager();
    void LoadCase(const QString &path);
    void LoadStep(int step);

private:
    const std::vector<QColor> colors = {
            QColor("pink"),
            Qt::blue,
            Qt::cyan,
            Qt::green,
            Qt::yellow,
            QColor("orange"),
            Qt::red,
            QColor("purple"),
    };
};


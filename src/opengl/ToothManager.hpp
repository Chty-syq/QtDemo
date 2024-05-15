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
#include "Tooth.hpp"
#include "common/converter.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;


class ToothManager {
public:
    std::map<int, std::shared_ptr<Tooth>> tooth_dict;
    std::map<int, std::vector<std::pair<QVector3D, QQuaternion>>> step_info;
    std::vector<std::map<int, std::vector<std::pair<int, double>>>> distances;
    std::vector<int> tids;

    int cur = 0;
    int num_steps = 0;
    bool pause = true;

    explicit ToothManager();
    void set_case(const QString &path);
    void set_step(int step);
    auto get_neibors(int tid);
    void set_distances();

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


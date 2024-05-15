//
// Created by syq on 24-5-13.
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
#include "collision/sdf_winding_number.hpp"

class Tooth {
public:
    std::shared_ptr<Mesh> mesh;
    QMatrix4x4 transform;

    explicit Tooth(const std::shared_ptr<Mesh> &mesh);
    void set_transform(QMatrix4x4 transform_);
    void set_transform(QVector3D trans, QQuaternion rotate);
    auto get_points();
    double get_signed_distance(const std::shared_ptr<Tooth> &other);

private:
    std::shared_ptr<SDFScene> scene;
};

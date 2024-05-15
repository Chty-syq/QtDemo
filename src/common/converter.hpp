//
// Created by syq on 24-4-8.
//

#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace converter {
    static QVector3D Json2Vec3(const json &content);
    static QQuaternion Json2Quat(const json &content);
    static auto QMat2Eigen(QMatrix4x4 qMat);
}

QVector3D converter::Json2Vec3(const json &content) {
    if (!content.is_array() || content.size() != 3)  throw std::runtime_error("Unexpected Behavior Converting Json");
    return { float(content[0]), float(content[1]), float(content[2]) };
}

QQuaternion converter::Json2Quat(const json &content) {
    if (!content.is_array() || content.size() != 4)  throw std::runtime_error("Unexpected Behavior Converting Json");
    return { float(content[0]), float(content[1]), float(content[2]), float(content[3]) };
}

auto converter::QMat2Eigen(QMatrix4x4 qMat) {
    Eigen::Matrix4d eMat;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            eMat(i, j) = qMat(i, j);
        }
    }
    return eMat;
}
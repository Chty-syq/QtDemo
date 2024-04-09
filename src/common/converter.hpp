//
// Created by syq on 24-4-8.
//

#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace converter {
    static QVector3D Json2Vec3(const json &content);
    static QQuaternion Json2Quat(const json &content);
}

QVector3D converter::Json2Vec3(const json &content) {
    if (!content.is_array() || content.size() != 3)  throw std::runtime_error("Unexpected Behavior Converting Json");
    return { float(content[0]), float(content[1]), float(content[2]) };
}

QQuaternion converter::Json2Quat(const json &content) {
    if (!content.is_array() || content.size() != 4)  throw std::runtime_error("Unexpected Behavior Converting Json");
    return { float(content[0]), float(content[1]), float(content[2]), float(content[3]) };
}

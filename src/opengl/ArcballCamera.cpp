//
// Created by syq on 24-4-2.
//

#include "ArcballCamera.hpp"

#include <cmath>

ArcballCamera::ArcballCamera(QVector3D position, float radius): position(position), radius(radius) {
    this->Reset();
}

void ArcballCamera::Reset() {
    this->pose = this->pose_cur = QQuaternion::fromAxisAndAngle({0, 1, 0}, 180);
}

void ArcballCamera::SetMouseStart(QVector2D pos) {
    float x = pos.x() * radius;
    float y = pos.y() * radius;
    float z = radius * radius - x * x - y * y;
    z = z < 0 ? 0 : std::sqrt(z);
    this->mouse_start = QVector3D(x, y, z);
}

void ArcballCamera::SetMouseCur(QVector2D pos) {
    float x = pos.x() * radius;
    float y = pos.y() * radius;
    float z = radius * radius - x * x - y * y;
    z = z < 0 ? 0 : std::sqrt(z);
    this->mouse_cur = QVector3D(x, y, z);
}

void ArcballCamera::Rotate() {
    mouse_start = mouse_start.normalized();
    mouse_cur = mouse_cur.normalized();
    auto axis = QVector3D::crossProduct(mouse_start, mouse_cur).normalized();
    auto theta = qAcos(QVector3D::dotProduct(mouse_start, mouse_cur));
    pose_cur = QQuaternion::fromAxisAndAngle(axis, (float)qRadiansToDegrees(theta)) * pose;
}

void ArcballCamera::Update() {
    pose = pose_cur;
}

QMatrix4x4 ArcballCamera::GetProjPerp() const {
    auto projection = QMatrix4x4();
    projection.perspective(zoom, aspect, near, far);
    return projection;
}

QMatrix4x4 ArcballCamera::GetProjOrtho() const {
    auto projection = QMatrix4x4();
    float scale = zoom;
    projection.ortho(-aspect * scale, aspect * scale, -scale, scale, near, far);
    return projection;
}

QMatrix4x4 ArcballCamera::GetView() const {
    auto view = QMatrix4x4();
    view.translate(position);
    view.rotate(pose_cur);
    return view;
}

//
// Created by syq on 24-4-2.
//

#include "ArcballCamera.hpp"

ArcballCamera::ArcballCamera(QVector3D position, float radius): position(position), radius(radius) {
    this->pose = QQuaternion::fromAxisAndAngle({1.0f, 0.0f, 0.0f}, 0.0f);
}

void ArcballCamera::SetMouseStart(QVector2D pos) {
    float x = pos.x() * radius;
    float y = pos.y() * radius;
    float z = radius * radius - x * x - y * y;
    z = z < 0 ? 0 : sqrt(z);
    this->mouse_start = QVector3D(x, y, z);
}

void ArcballCamera::SetMouseCur(QVector2D pos) {
    float x = pos.x() * radius;
    float y = pos.y() * radius;
    float z = radius * radius - x * x - y * y;
    z = z < 0 ? 0 : sqrt(z);
    this->mouse_cur = QVector3D(x, y, z);
}

void ArcballCamera::Rotate() {
    mouse_start = mouse_start.normalized();
    mouse_cur = mouse_cur.normalized();
    auto axis = QVector3D::crossProduct(mouse_start, mouse_cur).normalized();
    auto theta = qAcos(QVector3D::dotProduct(mouse_start, mouse_cur));
    pose_cur = QQuaternion::fromAxisAndAngle(axis, qRadiansToDegrees(theta)) * pose;
}

void ArcballCamera::Update() {
    pose = pose_cur;
}

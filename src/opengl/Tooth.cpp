//
// Created by syq on 24-5-13.
//

#include "Tooth.hpp"

Tooth::Tooth(const std::shared_ptr<Mesh> &mesh): mesh(mesh) {
    this->transform.setToIdentity();
    this->scene = std::make_shared<SDFScene>(this->mesh->vertices, this->mesh->faces);
}

void Tooth::set_transform(QMatrix4x4 transform_) {
    this->transform = transform_;
}

void Tooth::set_transform(QVector3D trans, QQuaternion rotate) {
    this->transform.setToIdentity();
    this->transform.translate(trans);
    this->transform.rotate(rotate);
}

auto Tooth::get_points() {
    auto transform_ = converter::QMat2Eigen(this->transform);
    Eigen::MatrixXd points = (transform_ * this->mesh->vertices.transpose().colwise().homogeneous()).transpose().leftCols(3);
    return points;
}

double Tooth::get_signed_distance(const std::shared_ptr<Tooth> &other) {
    auto points = other->get_points();
    auto transform_ = converter::QMat2Eigen(this->transform);
    auto points_local = (transform_.inverse() * points.transpose().colwise().homogeneous()).transpose().leftCols(3);
    auto distances = this->scene->signed_distance_fast_winding_number(points_local);
    return distances.minCoeff();
}

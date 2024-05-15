//
// Created by syq on 24-5-14.
//

#include "sdf_winding_number.hpp"

SDFScene::SDFScene(const Eigen::MatrixXd &v, const Eigen::MatrixXi &f): v(v), f(f) {
    this->tree.init(v, f);
    igl::fast_winding_number(this->v.template cast<float>().eval(), this->f, 2, this->fwn_bvh);
}

Eigen::VectorXd SDFScene::signed_distance_fast_winding_number(const Eigen::MatrixXd &points) {
    Eigen::VectorXd distances;
    distances.resize(points.rows(),1);

#pragma omp parallel for default(none) shared(points, distances)
    for (int i = 0; i < points.rows(); ++i) {
        Eigen::Matrix<double, 1, 3> q;
        q.head(points.row(i).size()) = points.row(i);
        distances(i) = igl::signed_distance_fast_winding_number(q, this->v, this->f, this->tree, this->fwn_bvh);
    }

    // igl::signed_distance_fast_winding_number(points, this->v, this->f, this->tree, this->fwn_bvh, distances);
    return distances;
}
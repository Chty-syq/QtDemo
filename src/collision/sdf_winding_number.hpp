//
// Created by syq on 24-2-28.
//

#pragma once

#include "igl/AABB.h"
#include "igl/signed_distance.h"
#include "igl/parallel_for.h"
#include <omp.h>

class SDFScene {
private:
    Eigen::MatrixXd v;
    Eigen::MatrixXi f;
    igl::AABB<Eigen::MatrixXd, 3> tree;
    igl::FastWindingNumberBVH fwn_bvh;

public:
    SDFScene(const Eigen::MatrixXd& v, const Eigen::MatrixXi& f);
    // Eigen::VectorXd signed_distance_winding_number(const Eigen::MatrixXd& points);
    Eigen::VectorXd signed_distance_fast_winding_number(const Eigen::MatrixXd& points);
};


//
// Created by syq on 24-4-8.
//

#include "ToothManager.hpp"

ToothManager::ToothManager() = default;

void ToothManager::LoadCase(const QString &path) {
    std::ifstream f(path.toStdString());
    json data = json::parse(f);

    this->tooth_dict.clear();
    auto root = fs::path(path.toStdString()).parent_path() / "origin";
    for(const auto &entry: fs::directory_iterator(root)) {
        auto file = fs::path(entry.path());
        auto tid = std::string(file.stem());
        auto mesh = std::make_shared<Mesh>(QString::fromStdString(file));
        mesh->SetColor(colors[std::stoi(tid) % 10 - 1]);

        std::vector<std::pair<QVector3D, QQuaternion>> positions;
        for(const auto &item : data["step_info"]) {
            auto trans = converter::Json2Vec3(item[tid]["trans"]);
            auto rotate = converter::Json2Quat(item[tid]["rotate"]);
            positions.emplace_back(trans, rotate);
        }

        this->tooth_dict[tid] = std::make_shared<Tooth>(mesh);
        this->step_info[tid] = positions;
    }
    this->num_steps = (int)data["step_info"].size();
    this->LoadStep(0);
}

void ToothManager::LoadStep(int step) {
    if (!this->num_steps) return;
    this->cur = ((step % this->num_steps) + this->num_steps) % this->num_steps;
    for(auto &[tid, tooth]: this->tooth_dict) {
        auto position = this->step_info[tid][this->cur];
        tooth->set_transform(position.first, position.second);
    }
}

Tooth::Tooth(const std::shared_ptr<Mesh> &mesh): mesh(mesh) {
    this->transform.setToIdentity();
}

void Tooth::set_transform(QMatrix4x4 transform_) {
    this->transform = transform_;
}

void Tooth::set_transform(QVector3D trans, QQuaternion rotate) {
    this->transform.setToIdentity();
    this->transform.translate(trans);
    this->transform.rotate(rotate);
}

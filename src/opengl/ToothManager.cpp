//
// Created by syq on 24-4-8.
//

#include "ToothManager.hpp"

ToothManager::ToothManager() = default;

void ToothManager::set_case(const QString &path) {
    std::ifstream f(path.toStdString());
    json data = json::parse(f);

    this->tooth_dict.clear();
    auto root = fs::path(path.toStdString()).parent_path() / "origin";
    for(const auto &entry: fs::directory_iterator(root)) {
        auto file = fs::path(entry.path());
        auto tid = std::string(file.stem());
        auto mesh = std::make_shared<Mesh>(QString::fromStdString(file));

        std::vector<std::pair<QVector3D, QQuaternion>> positions;
        for(const auto &item : data["step_info"]) {
            auto trans = converter::Json2Vec3(item[tid]["trans"]);
            auto rotate = converter::Json2Quat(item[tid]["rotate"]);
            positions.emplace_back(trans, rotate);
        }

        mesh->SetColor(colors[stoi(tid) % 10 - 1]);
        this->tids.push_back(stoi(tid));
        this->tooth_dict[stoi(tid)] = std::make_shared<Tooth>(mesh);
        this->step_info[stoi(tid)] = positions;
    }
    this->num_steps = (int)data["step_info"].size();
    this->set_distances();
    this->set_step(0);
}

auto ToothManager::get_neibors(int tid) {
    std::vector<int> neibors;
    int rank[5] = {0, 1, 2, 4, 3};
    auto order = [&](const int &tid0, const int &tid1) {  //牙号顺序 [17 ~ 11, 21 ~ 27, 47 ~ 41, 31 ~ 37]
        int r0 = tid0 / 10, r1 = tid1 / 10;
        if (r0 != r1) return rank[r0] < rank[r1];
        if (r0 == 1 || r0 == 4) return (tid0 % 10) > (tid1 % 10);
        else return (tid0 % 10) < (tid1 % 10);
    };
    std::sort(tids.begin(), tids.end(), order);
    auto get_left_tid = [&](const int &tid) {
        auto it = std::lower_bound(tids.begin(), tids.end(), tid, order);
        if (it != tids.begin()) {
            auto res = tids[it - tids.begin() - 1];
            if (abs(tid / 10 - res / 10) <= 1)  return res;
        }
        return 0;
    };
    auto get_right_tid = [&](const int &tid) {
        auto it = std::upper_bound(tids.begin(), tids.end(), tid, order);
        if (it != tids.end()) {
            auto res = tids[it - tids.begin()];
            if (abs(tid / 10 - res / 10) <= 1)  return res;
        }
        return 0;
    };
    neibors.push_back(get_left_tid(tid));  //left
    neibors.push_back(get_right_tid(tid));  //right
    auto opposite = (5 - (tid / 10)) * 10 + (tid % 10);
    if (std::find(tids.begin(), tids.end(), opposite) != tids.end()) neibors.push_back(opposite);  //opposite
    else neibors.push_back(0);
    neibors.push_back(get_left_tid(opposite)); //opposite left
    neibors.push_back(get_right_tid(opposite)); //opposite right
    return neibors;
}

void ToothManager::set_distances() {
    distances.clear();
    for(int i = 0; i < this->num_steps; ++i) {
        this->set_step(i);
        std::map<int, std::vector<std::pair<int, double>>> distance;
        for(const auto &[tid, tooth]: this->tooth_dict) {
            auto neibors = this->get_neibors(tid);
            for(const auto &neibor: neibors) {
                if (neibor) {
                    auto dist = tid < neibor ? tooth->get_signed_distance(tooth_dict[neibor]) : tooth_dict[neibor]->get_signed_distance(tooth);
                    distance[tid].emplace_back(neibor, dist);
                } else {
                    distance[tid].emplace_back(neibor, 0);
                }
            }
        }
        distances.push_back(distance);
    }
}

void ToothManager::set_step(int step) {
    if (!this->num_steps) return;
    this->cur = ((step % this->num_steps) + this->num_steps) % this->num_steps;
    for(auto &[tid, tooth]: this->tooth_dict) {
        auto position = this->step_info[tid][this->cur];
        tooth->set_transform(position.first, position.second);
    }

    //auto distances = get_distances();
}

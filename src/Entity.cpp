#include "Entity.h"

#include <cmath>
#include <algorithm>
#include <limits>
#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

bool Model::rayCollides(const Ray& r, HitRecord& hit) const
{
    bool found = false;
    float closest = std::numeric_limits<float>::max();
    size_t bestIndex = 0;

    for (size_t i = 0; i < triangles.size(); ++i) {
        HitRecord tHit;
        if (triangles[i].rayCollides(r, tHit) && tHit.t < closest) {
            closest = tHit.t;
            hit = tHit;
            bestIndex = i;
            found = true;
        }
    }

    if (found) {
        auto it = materials.find(materialNames[bestIndex]);
        hit.mat = (it != materials.end()) ? it->second : mat;
        // hit.mat = mat;
    }
    return found;
}

std::string Model::parseOBJ(const std::string& path)
{
    std::ifstream obj(path);
    if (!obj.is_open()) {
        std::cerr << "Couldn't open file '" << path << "'\n";
        return {};
    }

    std::vector<Vec3> v;
    std::string mtl;
    std::string currentMat;
    std::string line;

    while (std::getline(obj, line))
    {
        auto c = line.find('#');
        if (c != std::string::npos) line.erase(c);

        std::stringstream ss(line);
        std::string word;
        ss >> word;

        if (word == "mtllib") {
            ss >> mtl;
        }
        else if (word == "usemtl") {
            ss >> currentMat;
        }
        else if (word == "v") {
            Vec3 p;
            if (ss >> p.x >> p.y >> p.z)
                v.push_back(p * scale + pos);
        }
        else if (word == "f") {
            std::vector<int> idx;
            std::string token;
            while (ss >> token) {
                int i = std::stoi(token);
                i = i < 0 ? (int)v.size() + i : i - 1;
                idx.push_back(i);
            }
            for (size_t k = 1; k + 1 < idx.size(); ++k) {
                triangles.emplace_back(v[idx[0]], v[idx[k]], v[idx[k+1]]);
                materialNames.push_back(currentMat);
            }
        }
    }

    return mtl;
}

void Model::parseMTL(const std::string& path)
{
    std::ifstream mtl(path);
    if (!mtl.is_open()) {
        std::cerr << "Couldn't open file '" << path << "'\n";
        return;
    }

    std::string line;
    std::string matName;
    Material mat;
    bool hasMat = false;
    while (std::getline(mtl, line))
    {
        auto c = line.find('#');
        if (c != std::string::npos) line.erase(c);

        std::stringstream ss(line);
        std::string word;
        ss >> word;

        if (word == "newmtl") {
            if (hasMat) materials[matName] = mat;
            hasMat = true;
            ss >> matName;
            mat = Materials::Standard;
        }
        else if (word == "Ka") {
            // ss >> mat.ka;
        }
        else if (word == "Kd") {
            float r, g, b;
            ss >> r >> g >> b;
            mat.kd = { 
                (uint8_t)(r * 255), 
                (uint8_t)(g * 255), 
                (uint8_t)(b * 255), 
                255 
            };
        }
        else if (word == "Ks") {
            float r, g, b;
            ss >> r >> g >> b;
            mat.ks = { 
                (uint8_t)(r * 255), 
                (uint8_t)(g * 255), 
                (uint8_t)(b * 255), 
                255 
            };
        }
        else if (word == "Ns") {
            ss >> mat.shininess;
        }
        else if (word == "Ni") {
            ss >> mat.ior;
        }
        else if (word == "d") {
            ss >> mat.transparency;
            mat.transparency = 1 - mat.transparency;
        }
    }
    if (hasMat) materials[matName] = mat;
}

Model::Model(Vec3 pos, float scale, const std::string& path) : pos(pos), scale(scale)
{
    std::string mtl = parseOBJ(path);
    if (!mtl.empty()) {
        std::filesystem::path objPath(path);
        std::filesystem::path mtlPath = objPath.parent_path() / mtl;
        parseMTL(mtlPath.string());
    }
}

bool Triangle::rayCollides(const Ray& ray, HitRecord& hit) const
{
    float eps = std::numeric_limits<float>::epsilon();
    Vec3 AB = b - a;
    Vec3 AC = c - a;
    Vec3 N = AB.cross(AC);

    // Нормаль и луч смотрят в одну сторону
    if (N * ray.D > 0) return false;

    Vec3 ray_cross_e2 = ray.D.cross(AC);
    float det = AB * ray_cross_e2;

    // Луч параллелен треугольнику
    if (std::abs(det) < eps) return false;

    float inv_det = 1.0 / det;
    Vec3 s = ray.start - a;
    float u = inv_det * (s * ray_cross_e2);

    // За пределами AC
    if (u < -eps || u - 1 > eps) return false;

    Vec3 s_cross_e1 = s.cross(AB);
    float v = inv_det * (ray.D * s_cross_e1);

    // За пределами AB
    if (v < -eps || u + v - 1 > eps) return false;

    float t = inv_det * (AC * s_cross_e1);

    // Треугольник пересекла линия, но не луч
    if (t <= eps) return false;
    
    hit.t = t;
    hit.P = ray.start + ray.D * hit.t;
    hit.norm = N.norm();
    hit.mat = mat;

    return true;
}

bool Sphere::rayCollides(const Ray& ray, HitRecord& hit) const
{
    Vec3 L = pos - ray.start;
    float t_ca = L * ray.D;

    float d2 = L * L - t_ca * t_ca;
    if (d2 > r * r) return false;

    float t_hc = std::sqrt(r * r - d2);
    float t0 = t_ca - t_hc;
    float t1 = t_ca + t_hc;

    if (t0 > t1) std::swap(t0, t1);

    if (t0 < 0) {
        t0 = t1;
        if (t0 < 0) return false;
    }

    hit.t = t0;
    hit.P = ray.start + ray.D * hit.t;
    hit.norm = (hit.P - pos).norm();
    hit.mat = mat;

    return true;
}
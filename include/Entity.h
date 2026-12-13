#pragma once

#include "Geometry.h"
#include "Material.h"
#include <map>
#include <vector>
#include <string>

struct HitRecord
{
    float t;
    Vec3 P;
    Vec3 norm;
    Material mat;
};

struct Entity
{
    virtual ~Entity() = default;
    virtual bool rayCollides(const Ray& r, HitRecord& hit) const = 0;

    Material mat = Materials::Standard;
};

struct Sphere : Entity
{
    Vec3 pos;
    float r;
    bool rayCollides(const Ray& r, HitRecord& hit) const override;

    Sphere(Vec3 pos, float r) : pos(pos), r(r) {}
};

struct Triangle : Entity
{
    Vec3 a, b, c;
    bool rayCollides(const Ray& r, HitRecord& hit) const override;

    Triangle(Vec3 a, Vec3 b, Vec3 c) : a(a), b(b), c(c) { }
};

struct Model : Entity
{
    Vec3 pos;
    float scale;
    std::vector<Triangle> triangles;
    std::map<std::string, Material> materials;
    std::vector<std::string> materialNames;
    bool rayCollides(const Ray& r, HitRecord& hit) const override;

    Model(Vec3 pos, float scale, const std::string& path);

    std::string parseOBJ(const std::string& path);
    void parseMTL(const std::string& path);
};
#include "vertex.hpp"
using namespace std;

bool aabb_overlap(const vertex &minA, const vertex &maxA, const vertex &minB, const vertex &maxB)
{
    return (minA.x <= maxB.x && maxA.x >= minB.x) &&
            (minA.y <= maxB.y && maxA.y >= minB.y) &&
            (minA.z <= maxB.z && maxA.z >= minB.z);
}

bool ray_hits_triangle(const vertex &orig, const vertex &dir, const vertex &v0, const vertex &v1, const vertex &v2)
    {
        const float EPS = 1e-6f;

        vertex edge1{v1.x - v0.x, v1.y - v0.y, v1.z - v0.z};
        vertex edge2{v2.x - v0.x, v2.y - v0.y, v2.z - v0.z};

        vertex h{dir.y * edge2.z - dir.z * edge2.y,
                 dir.z * edge2.x - dir.x * edge2.z,
                 dir.x * edge2.y - dir.y * edge2.x};

        float a = edge1.x * h.x + edge1.y * h.y + edge1.z * h.z;
        if (std::fabs(a) < EPS)
        {
            return false;
        }

        float f = 1.0f / a;
        vertex s{orig.x - v0.x, orig.y - v0.y, orig.z - v0.z};
        float u = f * (s.x * h.x + s.y * h.y + s.z * h.z);
        if (u < 0.0f || u > 1.0f)
        {
            return false;
        }

        vertex q{s.y * edge1.z - s.z * edge1.y,
                 s.z * edge1.x - s.x * edge1.z,
                 s.x * edge1.y - s.y * edge1.x};

        float v = f * (dir.x * q.x + dir.y * q.y + dir.z * q.z);
        if (v < 0.0f || u + v > 1.0f)
        {
            return false;
        }

        float t = f * (edge2.x * q.x + edge2.y * q.y + edge2.z * q.z);
        return t > EPS;
    }

bool point_inside_mesh(const vertex &p, const std::vector<vertex> &vertices, const std::vector<face> &faces)
{
    // Cast ray along +X and use odd/even rule
    vertex dir{1.0f, 0.0f, 0.0f};
    int hits = 0;
    for (const auto &f : faces)
    {
        const vertex &v0 = vertices[f.a - 1];
        const vertex &v1 = vertices[f.b - 1];
        const vertex &v2 = vertices[f.c - 1];
        if (ray_hits_triangle(p, dir, v0, v1, v2))
        {
            hits++;
        }
    }
    return (hits % 2) == 1;
}


#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#ifndef __VERTEX__
#define __VERTEX__
struct vertex
{
    float x;
    float y; 
    float z;
};
struct face
{
    int a;
    int b;
    int c;
};

bool point_inside_mesh(const vertex &p, const std::vector<vertex> &vertices, const std::vector<face> &faces);
bool ray_hits_triangle(const vertex &orig, const vertex &dir, const vertex &v0, const vertex &v1, const vertex &v2);
bool aabb_overlap(const vertex &minA, const vertex &maxA, const vertex &minB, const vertex &maxB);
#endif
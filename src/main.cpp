#include <iostream>
#include <algorithm>
#include <limits>
#include <fstream>
#include <chrono>
#include "vertex.hpp"
#include "octree.hpp"
#include <string>
#include <sstream>
using namespace std;

void read_obj_file(const string &filepath, vector<vertex> &vertices, vector<face> &faces)
{
    ifstream input(filepath);
    if (!input.is_open())
    {
        throw "file corrupted";
    }
    vertices.clear();
    faces.clear();
    string line;
    while (getline(input, line))
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        istringstream line_stream(line);
        string type;
        line_stream >> type;

        if (type == "v")
        {
            vertex v;
            if (line_stream >> v.x >> v.y >> v.z)
            {
                vertices.push_back(v);
            }
            else
            {
                throw "file corrupted";
                break;
            }
            continue;
        }

        if (type == "f")
        {
            face f;
            if (line_stream >> f.a >> f.b >> f.c)
            {
                faces.push_back(f);
            }
            else
            {
                throw "file corrupted";
                break;
            }
            continue;
        }
    }
}

static void append_voxel(const vertex &c, float halfSize, std::vector<vertex> &outVertices, std::vector<face> &outFaces)
{
    const int faceIdx[6][2][3] = {
        {{0, 1, 2}, {0, 2, 3}}, 
        {{4, 6, 5}, {4, 7, 6}},
        {{0, 4, 5}, {0, 5, 1}},
        {{3, 2, 6}, {3, 6, 7}},
        {{0, 3, 7}, {0, 7, 4}}, 
        {{1, 5, 6}, {1, 6, 2}} 
    };
    vertex corners[8] = {
        {c.x - halfSize, c.y - halfSize, c.z - halfSize},
        {c.x + halfSize, c.y - halfSize, c.z - halfSize},
        {c.x + halfSize, c.y + halfSize, c.z - halfSize},
        {c.x - halfSize, c.y + halfSize, c.z - halfSize},
        {c.x - halfSize, c.y - halfSize, c.z + halfSize},
        {c.x + halfSize, c.y - halfSize, c.z + halfSize},
        {c.x + halfSize, c.y + halfSize, c.z + halfSize},
        {c.x - halfSize, c.y + halfSize, c.z + halfSize}
    };
    int baseIndex = static_cast<int>(outVertices.size()) + 1;
    outVertices.insert(outVertices.end(), std::begin(corners), std::end(corners));
    for (int f = 0; f < 6; ++f)
    {
        outFaces.push_back({baseIndex + faceIdx[f][0][0], baseIndex + faceIdx[f][0][1], baseIndex + faceIdx[f][0][2]});
        outFaces.push_back({baseIndex + faceIdx[f][1][0], baseIndex + faceIdx[f][1][1], baseIndex + faceIdx[f][1][2]});
    }
}

void centers_to_voxel_mesh(const std::vector<vertex> &centers, float halfSize, std::vector<vertex> &outVertices, std::vector<face> &outFaces)
{
    outVertices.clear();
    outFaces.clear();
    outVertices.reserve(centers.size() * 8);
    outFaces.reserve(centers.size() * 6 * 2);
    for (const auto &c : centers)
    {
        append_voxel(c, halfSize, outVertices, outFaces);
    }
}

bool writeToObj(const std::string &path, const std::vector<vertex> &vertices, const std::vector<face> &faces)
{
    std::ofstream out(path);
    for (const auto &v : vertices)
    {
        out << "v " << v.x << " " << v.y << " " << v.z << "\n";
    }
    for (const auto &f : faces)
    {
        out << "f " << f.a << " " << f.b << " " << f.c << "\n";
    }
    return true;
}

int main()
{
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<vertex> vertices;
    std::vector<face> faces;
    std::string filename;
    int N;
    cout<<"lokasi file .obj dari root (misal: test/cow.obj): ";
    cin>>filename;
    cout<<"maximum depth: ";
    cin>>N;
    read_obj_file(filename, vertices, faces);
    vertex minV{std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
    vertex maxV{std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest()};

    for (const auto &v : vertices)
    {
        minV.x = std::min(minV.x, v.x);
        minV.y = std::min(minV.y, v.y);
        minV.z = std::min(minV.z, v.z);
        maxV.x = std::max(maxV.x, v.x);
        maxV.y = std::max(maxV.y, v.y);
        maxV.z = std::max(maxV.z, v.z);
    }

    vertex center{(minV.x + maxV.x) * 0.5f,
                  (minV.y + maxV.y) * 0.5f,
                  (minV.z + maxV.z) * 0.5f};
    float rootHalf = 0.5f * std::max({maxV.x - minV.x, maxV.y - minV.y, maxV.z - minV.z});
    float leafHalf = rootHalf / static_cast<float>(1 << N);

    octree *tree = new octree(center, vertices, faces, rootHalf, 0,N);
    std::vector<vertex> centers = tree->convertToList();
    std::vector<vertex> voxelVertices;
    std::vector<face> voxelFaces;
    centers_to_voxel_mesh(centers, leafHalf, voxelVertices, voxelFaces);

    writeToObj("test/voxels.obj", voxelVertices, voxelFaces);
    cout<<"banyaknya voxel: "<<centers.size()<<std::endl;
    cout<<"banyaknya vertex: "<<voxelVertices.size()<<std::endl;
    cout<<"banyaknya faces: "<<voxelFaces.size()<<std::endl;
    std::vector<int> arr=tree->getstatistic(N);
    for (int i = 0; i < N; i++)
    {
        cout<<"banyaknya node dengan depth "<< i <<" yang terbentuk: "<<arr[i]<<std::endl;
    }
    std::vector<int> arr2=tree->getstatistic2(N);
    for (int i = 0; i < N; i++)
    {
        cout<<"banyaknya node dengan depth "<< i <<" yang terbentuk: "<<arr2[i]<<std::endl;
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    cout<<"lama eksekusi: "<< ms <<" ms"<<std::endl;
    cout<<"hasil disimpan di test/voxels.obj"<<endl;
    return 0;
}


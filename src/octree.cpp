#include "octree.hpp"
#include <future>
#include <algorithm>

octree::octree(vertex pos,std::vector<vertex> &vertices,std::vector<face> &faces,float size,int depth,int maxdepth):centerPos(pos), size(size),depth(depth){
    this->empty = false;
    this->leaf = false;
    std::fill(std::begin(this->child), std::end(this->child), nullptr);

    if (depth>=maxdepth){
        this->empty=false;
        this->leaf=true;
        return;
    }
    int condition=check(pos,size,vertices,faces);
    if(condition==1){//inside
        this->empty=false;
        this->leaf=true;
        return;
    } else if (condition==2)//diluar
    {
        this->empty=true;
        this->leaf=false;
        return;
    } else{//offside tapi tetap nyentuh
        this->empty=false;
        this->leaf=false;
        float childSize = size * 0.5f;
        int idx = 0;
        std::future<octree*> futures[8];
        bool launchedAsync[8] = {};
        for (int dx = -1; dx <= 1; dx += 2)
        {
            for (int dy = -1; dy <= 1; dy += 2)
            {
                for (int dz = -1; dz <= 1; dz += 2)
                {
                    vertex childpos{
                        centerPos.x + dx * childSize,
                        centerPos.y + dy * childSize,
                        centerPos.z + dz * childSize
                    };

                    int slot = idx++;

                    if (depth < 2)
                    {
                        launchedAsync[slot] = true;

                        futures[slot] = std::async(std::launch::async,
                            [childpos, &vertices, &faces, childSize, depth,maxdepth]() {
                                return new octree(childpos, vertices, faces, childSize, depth + 1, maxdepth);
                            });
                    }
                    else
                    {
                        this->child[slot] =
                            new octree(childpos, vertices, faces, childSize, depth + 1,maxdepth);
                    }
                }
            }
        }

        for (int i = 0; i < idx; ++i)
        {
            if (launchedAsync[i])
            {
                this->child[i] = futures[i].get();
            }
        }
        return;
    }
}


int octree::check(vertex &center, float size, std::vector<vertex> &vertices, std::vector<face> &faces)
{
    if (faces.empty() || vertices.empty())
    {
        return 2; // Nothing to test against
    }

    vertex nodeMin{center.x - size, center.y - size, center.z - size};
    vertex nodeMax{center.x + size, center.y + size, center.z + size};

    bool intersectsSurface = false;

    for (const auto &f : faces)
    {
        const vertex &v0 = vertices[f.a - 1];
        const vertex &v1 = vertices[f.b - 1];
        const vertex &v2 = vertices[f.c - 1];

        vertex triMin{std::min(std::min(v0.x, v1.x), v2.x),
                  std::min(std::min(v0.y, v1.y), v2.y),
                  std::min(std::min(v0.z, v1.z), v2.z)};
        vertex triMax{std::max(std::max(v0.x, v1.x), v2.x),
                  std::max(std::max(v0.y, v1.y), v2.y),
                  std::max(std::max(v0.z, v1.z), v2.z)};

        if (aabb_overlap(nodeMin, nodeMax, triMin, triMax))
        {
            intersectsSurface = true;
            break;
        }
    }

    if (intersectsSurface)
    {
        return 0; // Partial/intersecting
    }

    bool inside = point_inside_mesh(center, vertices, faces);
    return inside ? 1 : 2;
}
std::vector<vertex> octree::convertToList(){
    std::vector<vertex> hasil;
    if (leaf)
    {
        hasil.push_back(centerPos);
        return hasil;
    }

    for (auto *c :this->child)
    {
        if (c && !c->empty)
        {
            std::vector<vertex> sub = c->convertToList();
            hasil.insert(hasil.end(), sub.begin(), sub.end());
        }
    }
    return hasil;
}
std::vector<int> octree::getstatistic(int N){
    std::vector<int> arr1(N, 0);
    if (leaf)
    {
        if (depth < N)
        {
            arr1[depth]++;
        }
        return arr1;
    }
    for (auto *c : this->child)
    {
        if (c && !c->empty)
        {
            std::vector<int> arr2 = c->getstatistic(N);
            for (int i = 0; i < N; i++)
            {
                arr1[i] += arr2[i];
            }
        }
    }
    return arr1;
}

std::vector<int> octree::getstatistic2(int N){
    std::vector<int> arr1(N, 0);
    if (leaf)
    {
        return arr1;
    }
    if (depth < N)
    {
        arr1[depth]++;
    }
    for (auto *c : this->child)
    {
        if (c && !c->empty)
        {
            std::vector<int> arr2 = c->getstatistic2(N);
            for (int i = 0; i < N; i++)
            {
                arr1[i] += arr2[i];
            }
        }
    }
    return arr1;
}




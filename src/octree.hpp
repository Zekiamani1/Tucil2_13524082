#include <vector>
#include "vertex.hpp"
class octree
{
private:
    vertex centerPos;
    float size;
    bool leaf;
    bool empty;
    int depth;
    octree *child[8];

public:
    octree(vertex pos,std::vector<vertex> &vertices,std::vector<face> &faces,float size,int depth, int maxdepth);
    int check(vertex &center, float halfSize, std::vector<vertex> &vertices, std::vector<face> &faces);
    std::vector<vertex> convertToList();
    std::vector<int> getstatistic(int N);
    std::vector<int> getstatistic2(int N);
};


#pragma once
#include "../include/vec.hpp"
#include "raylib.h"
#include "renderer.hpp"
#include <cstdint>
#include <fstream>
#include <vector>
#include <set>

const int chunkSize = 16;

class chunkStream {
public:
    uint16_t data[chunkSize*chunkSize*chunkSize];
    std::vector<quad> meshCache;
    chunkStream(char setTo);
    chunkStream();
    uint16_t& operator[](int index);
};


class worldStream {
    int chunkIndex(int x, int y, int z);
    int worldIndex(int x,int y, int z);
    int renderIndex(int x, int y, int z);
    bool topNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z);
    bool leftNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z);
    bool rightNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z);
    void generateCache(int Cx, int Cy, int Cz);
    atlasTexture getTexture(int index);
    
    std::fstream worldFile;
    Texture2D texture;
    // std::vector<int> keys;
    std::set<int> keys;
    std::unordered_map<int, chunkStream> area;
    std::vector<std::vector<quad>> meshes;
public:
    int worldSize;
    int renderDistance;
    int worldHeight;
    worldStream(int dist, int WorldSize, int WorldHeight);
    ~worldStream();
    void openWorld(std::string worldFileLocation);
    bool chunkLoaded(v3 addr);
    void loadChunk(int x, int y, int z);
    void unloadChunk(int x, int y, int z);
    void render(const Vector3& playerPos);
    void renderChunk(int x, int y, int z);
};

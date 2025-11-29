#include "worldStream.hpp"
#include <cstdint>
#include <fstream>
#include <rlgl.h>
#include <string>

int worldStream::chunkIndex(int x, int y, int z) {
    return x*chunkSize*chunkSize+y*chunkSize+z;
}
int worldStream::worldIndex(int x,int y, int z) {
    return x*worldSize*worldHeight+y*worldHeight+z;
}
int worldStream::renderIndex(int x, int y, int z) {
    return x*renderDistance*renderDistance+y*renderDistance+z;
}

worldStream::worldStream(int dist, int WorldSize, int WorldHeight) {
    renderDistance = dist;
    worldSize = WorldSize;
    worldHeight = WorldHeight;

    texture = LoadTexture("../assets/textures.png");
    if (texture.id == 0) {
        exit(-1);
    }
    area.reserve(dist*dist*dist*2);
}

void worldStream::openWorld(std::string filename) {
    worldFile.open(filename, std::ios::binary | std::ios::in | std::ios::out);
}
worldStream::~worldStream() {
    UnloadTexture(texture);
    worldFile.close();
}
void worldStream::loadChunk(int Cx, int Cy, int Cz) {
    chunkStream newchunk;
    int address = worldIndex(Cx, Cy, Cz);
    worldFile.clear();
    worldFile.seekp(address);
    worldFile.read((char*)newchunk.data,chunkSize*chunkSize*chunkSize*sizeof(uint16_t));
}
bool worldStream::chunkLoaded(v3 addr) {
    int index = worldIndex(addr.x,addr.y,addr.z);
    return keys.find(index) != keys.end();
}

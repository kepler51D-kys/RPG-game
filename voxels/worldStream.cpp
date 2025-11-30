#include "worldStream.hpp"
#include <cstdint>
#include <cstring>
#include <fstream>
#include <rlgl.h>
#include <string>

chunkStream::chunkStream(char setTo) {
    memset(data, chunkSize*chunkSize*chunkSize*2, setTo);
    cacheDirty = true;
}
chunkStream::chunkStream(uint16_t* setTo) {
    memcpy(data, setTo, chunkSize*chunkSize*chunkSize*sizeof(uint16_t));
    cacheDirty = true;
}
chunkStream::chunkStream() {
    // memset(data, chunkSize*chunkSize*chunkSize*2, 1);
    cacheDirty = true;
}
uint16_t& chunkStream::operator[](int index) {
    return data[index];
}
void chunkStream::print() {
    for (int i = 0; i < chunkSize*chunkSize*chunkSize; i++) {
        printf("%d",data[i]);
    }
    printf("\n");
}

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
    openWorld("../worlds/testworld.world");
}
worldStream::~worldStream() {
    UnloadTexture(texture);
    worldFile.close();
}
void worldStream::openWorld(std::string filename) {
    worldFile.open(filename, std::ios::binary | std::ios::in | std::ios::out);
    if (!worldFile.is_open()) {
        throw std::runtime_error("Failed to open world file: " + filename);
    }
}
void worldStream::loadChunk(int Cx, int Cy, int Cz) {
    chunkStream newchunk;
    int address = worldIndex(Cx, Cy, Cz);
    keys.insert(address);
    worldFile.clear();
    worldFile.seekg(address);
    worldFile.read(
        reinterpret_cast<char*>(newchunk.data),
        chunkSize*chunkSize*chunkSize*sizeof(uint16_t)
    );
    if (worldFile.fail()) {
        throw std::runtime_error("Failed to read chunk data from file");
    }
    area[address] = newchunk;
}
bool worldStream::chunkLoaded(v3 addr) {
    int index = worldIndex(addr.x,addr.y,addr.z);
    return keys.find(index) != keys.end();
}
void worldStream::render(const Vector3& playerPos) {
    int playerChunkX = playerPos.x / chunkSize;
    int playerChunkY = playerPos.y / chunkSize;
    int playerChunkZ = playerPos.z / chunkSize;
    v3 start = v3(
        std::max(-worldSize/2,playerChunkX-renderDistance),
        std::max(-worldHeight/2,playerChunkY-renderDistance),
        std::max(-worldSize/2,playerChunkZ-renderDistance)
    );
    v3 end = v3(
        std::min(worldSize/2,playerChunkX+renderDistance),
        std::min(0,playerChunkY+renderDistance),
        std::min(worldSize/2,playerChunkZ+renderDistance)
    );
    for (int x = start.x; x < end.x; x++) {
        for (int y = start.y; y < end.y; y++) {
            for (int z = start.z; z < end.z; z++) {
                float chunkWorldX = x * chunkSize;
                float chunkWorldY = y * chunkSize;
                float chunkWorldZ = z * chunkSize;

                float distX = std::abs(chunkWorldX - playerPos.x);
                float distY = std::abs(chunkWorldY - playerPos.y);
                float distZ = std::abs(chunkWorldZ - playerPos.z);

                int coordX = x + worldSize/2;
                int coordY = y + worldHeight/2;
                int coordZ = z + worldSize/2;
                
                if (
                    distX <= renderDistance * chunkSize &&
                    distY <= renderDistance * chunkSize &&
                    distZ <= renderDistance * chunkSize
                ) {
                    if (!chunkLoaded(v3(coordX,coordY,coordZ))) {
                        loadChunk(coordX, coordY, coordZ);
                    }
                    renderChunk(coordX,coordY,coordZ);
                }
            }
        }
    }
}
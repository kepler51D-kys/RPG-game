#include "worldStream.hpp"
#include "rlgl.h"

atlasTexture worldStream::getTexture(int index) {
    return  (atlasTexture){
        {{ (float)(index-1)/idAmounts, 0.0f },
            { (float)index/idAmounts, 0.0f },
            { (float)index/idAmounts, 1.0f },
            { (float)(index-1)/idAmounts, 1.0f }}
    };
}
void worldStream::renderChunk(int x, int y, int z) {
    int index = x * worldSize*worldHeight + y*worldHeight + z;

    if (area[index].cacheDirty) {
        generateCache(x, y, z);
        area[index].cacheDirty = false;
    }
    // area[index].print();
    rlSetTexture(texture.id);
    rlBegin(RL_QUADS);
    
    for (int i = 0; i < area[index].meshCache.size(); i++) {
        quad newQuad = area[index].meshCache[i];
        atlasTexture texture = getTexture(newQuad.textureId);

        rlColor4ub(255, 255, 255, 255);

        rlTexCoord2f(texture.data[0].x, texture.data[0].y);
        rlVertex3f(newQuad.data[0].x, newQuad.data[0].y, newQuad.data[0].z);

        rlTexCoord2f(texture.data[1].x, texture.data[1].y);
        rlVertex3f(newQuad.data[1].x, newQuad.data[1].y, newQuad.data[1].z);

        rlTexCoord2f(texture.data[2].x, texture.data[2].y);
        rlVertex3f(newQuad.data[2].x, newQuad.data[2].y, newQuad.data[2].z);

        rlTexCoord2f(texture.data[3].x, texture.data[3].y);
        rlVertex3f(newQuad.data[3].x, newQuad.data[3].y, newQuad.data[3].z);
    }
    rlEnd();
    rlSetTexture(0);
}

void worldStream::generateCache(int Cx, int Cy, int Cz) {
    int index = worldIndex(Cx, Cy, Cz);
    area[index].meshCache.clear();
    Vector3 chunkOffset = {
        (float)(Cx - (float)worldSize/2) * chunkSize,
        (float)(Cy - (float)worldHeight/2) * chunkSize,
        (float)(Cz - (float)worldSize/2) * chunkSize
    };
    for (int x = 0; x < chunkSize; x++) {
        for (int y = 0; y < chunkSize; y++) {
            for (int z = 0; z < chunkSize; z++) {
                if (area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)] != 0) {
                    Vector3 offset = vec3_add(chunkOffset,Vector3((float)x,(float)y,(float)z));
                    if (!topNeighbourSolid(Cx,Cy,Cz,x,y,z)) {
                        quad newquad = {
                            vec3_add(topQuad.data[0],offset),
                            vec3_add(topQuad.data[1],offset),
                            vec3_add(topQuad.data[2],offset),
                            vec3_add(topQuad.data[3],offset),
                        };
                        newquad.textureId = area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)]-1;
                        area[index].meshCache.push_back(newquad);
                    }
                    if (!leftNeighbourSolid(Cx,Cy,Cz,x,y,z)) {
                        quad newquad = {
                            vec3_add(leftQuad.data[0],offset),
                            vec3_add(leftQuad.data[1],offset),
                            vec3_add(leftQuad.data[2],offset),
                            vec3_add(leftQuad.data[3],offset),
                        };
                        newquad.textureId = area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)]-1;
                        area[index].meshCache.push_back(newquad);
                    }
                    if (!rightNeighbourSolid(Cx,Cy,Cz,x,y,z)) {
                        quad newquad = {
                            vec3_add(rightQuad.data[0],offset),
                            vec3_add(rightQuad.data[1],offset),
                            vec3_add(rightQuad.data[2],offset),
                            vec3_add(rightQuad.data[3],offset),
                        };
                        newquad.textureId = area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)]-1;
                        area[index].meshCache.push_back(newquad);
                    }
                }
            }
        }
    }
}


bool worldStream::topNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z) {
    if (++y >= chunkSize) {
        Cy++;
        y = 0;
        // if (!chunkLoaded(v3(Cx,Cy,Cz))) {
        //     return false;
        // }
    }
    if (Cy >= worldSize || !chunkLoaded(v3(Cx,Cy,Cz))) {
        return false;
    }
    return area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)];
}
bool worldStream::leftNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z) {
    if (--x < 0) {
        Cx--;
        x = 15;
        // if (!chunkLoaded(v3(Cx,Cy,Cz))) {
        //     return false;
        // }
    }
    if (Cx < 0 || !chunkLoaded(v3(Cx,Cy,Cz))) {
        return false;
    }
    return area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)];
}
bool worldStream::rightNeighbourSolid(int Cx, int Cy, int Cz, int x, int y, int z) {
    if (++z >= chunkSize) {
        Cz++;
        z = 0;
        // if (!chunkLoaded(v3(Cx,Cy,Cz))) {
        //     return false;
        // }
    }
    if (Cz >= worldSize || !chunkLoaded(v3(Cx,Cy,Cz))) {
        return false;
    }
    return area[worldIndex(Cx,Cy, Cz)][chunkIndex(x, y, z)];
}
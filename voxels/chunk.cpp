#include "voxel.hpp"
#include <cstring>

chunk::chunk() {
    int setTo = 0;
    for (int i = 0; i < chunkSize*chunkSize*chunkSize; i++) {
        data[i] = setTo+1;
        setTo++;
        setTo %= 3;
    }
}
uint16_t& chunk::operator[](int index) {
    return data[index];
}
chunkStream::chunkStream(char setTo) {
    memset(data, chunkSize*chunkSize*chunkSize*2, setTo);
}
chunkStream::chunkStream() {
    memset(data, chunkSize*chunkSize*chunkSize*2, 1);
}
uint16_t& chunkStream::operator[](int index) {
    return data[index];
}
#ifndef RANDOM_H
#define RANDOM_H
#include <random>

inline std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

inline int randInt(int lo, int hi) {
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(rng());
}

inline float randFloat(float lo, float hi) {
    std::uniform_real_distribution<float> dist(lo, hi);
    return dist(rng());
}

inline bool chance(float p) {
    return randFloat(0.0f, 1.0f) < p;
}

#endif
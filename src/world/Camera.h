#ifndef CAMERA_H
#define CAMERA_H
#include <algorithm>
#include <cmath>

struct Camera {
    float x = 0, y = 0;

    void follow(float targetX, float targetY, float mapW, float mapH, int screenW, int screenH) {
        x = targetX - screenW / 2.0f;
        y = targetY - screenH / 2.0f;

        if (mapW <= screenW) x = (mapW - screenW) / 2.0f;
        else x = std::clamp(x, 0.0f, mapW - screenW);
        if (mapH <= screenH) y = (mapH - screenH) / 2.0f;
        else y = std::clamp(y, 0.0f, mapH - screenH);

        x = std::floor(x);
        y = std::floor(y);
    }
};

#endif
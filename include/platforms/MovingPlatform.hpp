#pragma once

#include "platforms/Platform.hpp"

class Spring;

class MovingPlatform : public Platform {
public:
    MovingPlatform(float x, float y);
    virtual void update(float dt);

private:
    float speed;
};
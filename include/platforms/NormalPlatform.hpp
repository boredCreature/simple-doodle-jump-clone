#pragma once

#include "platforms/Platform.hpp"

class Spring;


class NormalPlatform : public Platform{
public:
    NormalPlatform(float x, float y);
    ~NormalPlatform();
    virtual void update(float dt);
};
#pragma once

#include "platforms/Platform.hpp"

class Spring;


class NormalPlatform : public Platform{
public:
    NormalPlatform(float x, float y);
    virtual void update(float dt);
};
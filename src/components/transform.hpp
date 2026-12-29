#ifndef ___TRANSFORM_HPP___
#define ___TRANSFORM_HPP___

#include "component.hpp"

class Actor;
class Transform : public Component
{
public:
    Transform(Actor* a);
    virtual ~Transform() = default;

    virtual void Start() override;
    virtual void Update() override;

    glm::vec2 position = glm::vec2(0.0f,0.0f);
    float scale = 1.0f;
};


#endif

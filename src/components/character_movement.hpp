#ifndef ___CHARACTER_MOVEMENT_HPP___
#define ___CHARACTER_MOVEMENT_HPP___

#include "component.hpp"

class CharacterMovement : public Component
{
public:

    CharacterMovement(Actor* a);
    ~CharacterMovement() = default;

    virtual void Start()override;
    virtual void Update()override;

    glm::vec2 velocity;
};


#endif


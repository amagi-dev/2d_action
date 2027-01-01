#ifndef ___GROUND_CHECK_HPP___
#define ___GROUND_CHECK_HPP___

#include <iostream>

 class Actor;
 class CharacterMovement;
 class Transform;

 #include "../components/script.hpp"

class Entity;
class GroundCheck : public Script
{
public:

    GroundCheck(Actor* a);

    std::shared_ptr<CharacterMovement> movement;
    std::shared_ptr<Transform> transform;

    void Start()override;
    void Update()override;

    virtual void OnTriggerEnter(Entity* other)override;
    virtual void OnTriggerEnd(Entity* other)override;



    virtual void OnColliderEnter(Entity* other)override;
};


#endif

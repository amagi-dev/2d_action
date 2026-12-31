#ifndef ___PLAYER_CONTROLLER_HPP___
#define ___PLAYER_CONTROLLER_HPP___


 #include <iostream>

 class Actor;
 class CharacterMovement;
 class Transform;

 #include "../components/script.hpp"

class Entity;
class PlayerController : public Script
{
public:

    PlayerController(Actor* a);

    std::shared_ptr<CharacterMovement> movement;
    std::shared_ptr<Transform> transform;

    void Start()override;
    void Update()override;

    virtual void OnTriggerEnter(Entity* other)override;
    virtual void OnTriggerEnd(Entity* other)override;

    virtual void OnColliderEnter(Entity* other)override;
    virtual void OnColliderEnd(Entity* other)override;

};


#endif

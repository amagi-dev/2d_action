#ifndef ___PLAYER_CONTROLLER_HPP___
#define ___PLAYER_CONTROLLER_HPP___

#include "../entities.hpp"
#include <iostream>
class PlayerController : public Component
{
public:

    PlayerController(Actor* a) : Component(a)
    {

    }

    std::shared_ptr<CharacterMovement> movement;
    std::shared_ptr<Transform> transform;

    virtual void Start()override
    {
        movement = actor->GetComponent<CharacterMovement>();
        transform = actor->GetComponent<Transform>();
        actor->GetComponent<SpriteRenderer>()->SetTexture("asset/player.png");
    }

    virtual void Update()override
    {
        // std::cout << transform->position.y<< std::endl;

        if(ray::IsKeyDown(ray::KEY_D))
        {
            std::cout << "PlayerController::Update() KEY_D" << std::endl;
        }
        else if(ray::IsKeyDown(ray::KEY_A))
        {
            std::cout << "PlayerController::Update() KEY_A" << std::endl;
        }
    }

    // virtual void Update()override
    // {
    //
    // }

};


#endif

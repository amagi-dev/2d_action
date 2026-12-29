#include "character_movement.hpp"


#include "collider.hpp"
#include "transform.hpp"

#include "../actor.hpp"

// INFO: ####################################################################
// INFO: CharacterMovement
// INFO: ####################################################################

CharacterMovement::CharacterMovement(Actor* a) : Component(a)
{
    velocity = glm::vec2(0.0f,0.0f);
}

void CharacterMovement::Start()
{

}

void CharacterMovement::Update()
{

    b2Body_SetLinearVelocity(actor->GetComponent<Collider>()->bodyID,b2Vec2{velocity.x,velocity.y});

    glm::vec2 pos = glm::vec2(b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).x,b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).y);
    actor->GetComponent<Transform>()->position = pos;


    // std::cout<<pos.y<<std::endl;
    // std::cout << "CharacterMovement::Update() pos: " << pos.x << "," << pos.y << std::endl;
}


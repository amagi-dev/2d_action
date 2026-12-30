#include "character_movement.hpp"


#include "collider.hpp"
#include "transform.hpp"
#include "../actor.hpp"
#include <cmath>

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
    glm::vec2 pos = (glm::ivec2)glm::vec2(std::lround(b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).x),std::lround(b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).y));

    actor->GetComponent<Transform>()->position = pos;
}


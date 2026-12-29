#include "collider.hpp"


// INFO: ####################################################################
// INFO: Component
// INFO: ####################################################################
Component::Component(Actor* a) : actor(a)
{

}

// INFO: ####################################################################
// INFO: Collider
// INFO: ####################################################################
Collider::Collider(Actor* a) : Component(a)
{

}

void Collider::Init()
{
    worldDef = b2DefaultWorldDef();
    worldDef.gravity = b2Vec2{0.0f,0.0f};
    worldID = b2CreateWorld(&Collider::worldDef);
}

glm::vec2 Collider::getPosition()const
{
    b2Pos pos = b2Body_GetPosition(bodyID);
    return glm::vec2(pos.x,pos.y);
}

void Collider::WorldUpdate()
{
    b2World_Step(Collider::worldID,1.0f / 60.0f,4);
    // b2World_Step(Collider::worldID,1.0f / 60.0f,4);
}


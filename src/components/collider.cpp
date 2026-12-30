#include "collider.hpp"

#include "../actor.hpp"
#include "../tile.hpp"
#include "script.hpp"

#include <iostream>

#include "../scripts/player_controller.hpp"
#include <memory>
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
    b2World_Step(Collider::worldID,1.0f / 60.0f,8);

    b2ContactEvents contactEvents = b2World_GetContactEvents(worldID);
    for(int i = 0; i < contactEvents.beginCount; i++)
    {

        const b2ContactBeginTouchEvent& ev = contactEvents.beginEvents[i];

        b2BodyId bodyA = b2Shape_GetBody(ev.shapeIdA);
        b2BodyId bodyB = b2Shape_GetBody(ev.shapeIdB);

        Entity *a = (Entity*)(b2Body_GetUserData(bodyA));
        Entity *b = (Entity*)(b2Body_GetUserData(bodyB));

        if(dynamic_cast<Actor*>(a))
        {
            ((Actor*)a)->SetColiderEvent_Enter(b);
        }

        if(dynamic_cast<Actor*>(b))
        {
            ((Actor*)b)->SetColiderEvent_Enter(a);
        }


    }
}


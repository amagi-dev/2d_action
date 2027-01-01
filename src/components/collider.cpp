#include "collider.hpp"

#include "../actor.hpp"
#include "../tile.hpp"
#include "script.hpp"

#include <box2d/types.h>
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
    if(actor->parent != nullptr)
    {
        // std::cout<<"Collider::getPosition() : actor->parent != nullptr"<<std::endl;

        // b2Pos pos = b2Body_GetPosition(actor->parent->GetComponent<Collider>()->bodyID);
        // return glm::vec2(pos.x,pos.y);


        return glm::vec2(0,0);
    }
    else
    {
        // b2Pos pos = b2Body_GetPosition(bodyID);
        // return glm::vec2(pos.x,pos.y);
        return glm::vec2(0,0);
    }


}


void Collider::SetTrigger_Enable()
{
    shapeDef.isSensor = true;
}

void Collider::WorldUpdate()
{

    b2World_Step(Collider::worldID,1.0f / 60.0f,6);

    b2ContactEvents contactEvents = b2World_GetContactEvents(worldID);
    for(int i = 0; i < contactEvents.beginCount; i++)
    {
        const b2ContactBeginTouchEvent& ev = contactEvents.beginEvents[i];

        b2BodyId bodyA = b2Shape_GetBody(ev.shapeIdA);
        b2BodyId bodyB = b2Shape_GetBody(ev.shapeIdB);

        Entity *a = (Entity*)(b2Body_GetUserData(bodyA));
        Entity *b = (Entity*)(b2Body_GetUserData(bodyB));

        if((a != nullptr) && (b != nullptr))
        {
            a->OnColliderEnter(b);
            b->OnColliderEnter(a);
        }
    }

    for(int i = 0; i < contactEvents.endCount; i++)
    {
        const b2ContactEndTouchEvent& ev = contactEvents.endEvents[i];

        b2BodyId bodyA = b2Shape_GetBody(ev.shapeIdA);
        b2BodyId bodyB = b2Shape_GetBody(ev.shapeIdB);

        Entity *a = (Entity*)(b2Body_GetUserData(bodyA));
        Entity *b = (Entity*)(b2Body_GetUserData(bodyB));

        if((a != nullptr) && (b != nullptr))
        {
            a->OnColliderEnd(b);
            b->OnColliderEnd(a);
        }
    }


    b2SensorEvents events = b2World_GetSensorEvents(worldID);
    for(int i = 0; i < events.beginCount; i++)
    {
        b2SensorBeginTouchEvent ev = events.beginEvents[i];
        b2ShapeId sensor  = ev.sensorShapeId;   // my
        b2ShapeId visitor = ev.visitorShapeId;  // in

        b2BodyId bodyA = b2Shape_GetBody(sensor);
        b2BodyId bodyB = b2Shape_GetBody(visitor);

        Entity *a = (Entity*)(b2Body_GetUserData(bodyA));
        Entity *b = (Entity*)(b2Body_GetUserData(bodyB));

        if((a != nullptr) && (b != nullptr))
        {
            a->OnTriggerEnter(b);
            b->OnTriggerEnter(a);
        }
    }

    for(int i = 0; i < events.endCount; i++)
    {
        b2SensorEndTouchEvent ev = events.endEvents[i];
        b2ShapeId sensor  = ev.sensorShapeId;   // my
        b2ShapeId visitor = ev.visitorShapeId;  // in

        b2BodyId bodyA = b2Shape_GetBody(sensor);
        b2BodyId bodyB = b2Shape_GetBody(visitor);

        Entity *a = (Entity*)(b2Body_GetUserData(bodyA));
        Entity *b = (Entity*)(b2Body_GetUserData(bodyB));

        if((a != nullptr) && (b != nullptr))
        {
            a->OnTriggerEnd(b);
            b->OnTriggerEnd(a);
        }
    }




}


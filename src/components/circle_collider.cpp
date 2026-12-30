#include "circle_collider.hpp"

#include "../screen.hpp"
#include "../actor.hpp"

#include "transform.hpp"

#include <iostream>

// INFO: ####################################################################
// INFO: CircleCollider
// INFO: ####################################################################
CircleCollider::CircleCollider(Actor* a) : Collider(a)
{

}

void CircleCollider::Start()
{
    auto t = actor->GetComponent<Transform>()->position;

    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = b2Vec2{t.x,t.y};     // init position
    bodyDef.fixedRotation = true;           // disable rotation (for v3.x)
    // b2ShapeDef sensorDef = b2DefaultShapeDef();
    // sensorDef.isSensor = true;
    // sensorDef.enableSensorEvents = true; //boot/
    // b2CreatePolygonShape(triggerBodyId, &sensorDef, &box);



    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    shapeDef = b2DefaultShapeDef();

    shapeDef.enableContactEvents = true; // Begin / End タッチイベント用
    shapeDef.enableHitEvents = true;     // Hit イベント用

    // origin to center
    circle = (b2Circle){
    .center = { CELL_SCALED_SIZE / 2.0f,CELL_SCALED_SIZE / 2.0f },
    .radius = (CELL_SCALED_SIZE / 2.0f)};

    shapeID = b2CreateCircleShape(bodyID,&shapeDef,&circle);    // create collision
    b2Shape_SetFriction(shapeID,0.0f);

    b2Body_SetUserData(bodyID,actor);   // set user data
}

void CircleCollider::Update()
{

}

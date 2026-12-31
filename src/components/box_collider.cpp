#include "box_collider.hpp"


#include "../screen.hpp"
#include "../actor.hpp"

#include "transform.hpp"
// INFO: ####################################################################
// INFO: BoxCollider
// INFO: ####################################################################
BoxCollider::BoxCollider(Actor* a) : Collider(a)
{
    shapeDef = b2DefaultShapeDef();
}

void BoxCollider::Start()
{
    auto t = actor->GetComponent<Transform>()->position;

    bodyDef.type = b2_dynamicBody;
    bodyDef.position = b2Vec2{t.x,t.y};     // init position
    bodyDef.fixedRotation = true;           // disable rotation (for v3.x)

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    bodyDef = b2DefaultBodyDef();

    shapeDef.enableContactEvents = true;    //
    shapeDef.enableSensorEvents = true;     //
    shapeDef.enableHitEvents = true;        //

    // origin to center
    shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));
    shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);    // create collision

    b2Shape_SetFriction(shapeID,0.0f);

    b2Body_SetUserData(bodyID,actor);   // set user data
}

void BoxCollider::Update()
{

}


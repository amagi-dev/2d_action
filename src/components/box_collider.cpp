#include "box_collider.hpp"


#include "../screen.hpp"
#include "../actor.hpp"

#include "transform.hpp"
// INFO: ####################################################################
// INFO: BoxCollider
// INFO: ####################################################################
BoxCollider::BoxCollider(Actor* a) : Collider(a)
{

}

void BoxCollider::Start()
{
    auto t = actor->GetComponent<Transform>()->position;

    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = b2Vec2{t.x,t.y}; // init position
    bodyDef.fixedRotation = true;           // disable rotation (for v3.x)
                                            //
    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    shapeDef = b2DefaultShapeDef();
    shapeDef.enableContactEvents = true; // Begin / End タッチイベント用
    shapeDef.enableHitEvents = true;     // Hit イベント用

    // origin to center
    shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));
    shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);

    b2Shape_SetFriction(shapeID,0.0f);
    b2Body_SetUserData(bodyID,this);   // set user data
}

void BoxCollider::Update()
{

}


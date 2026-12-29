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

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    shapeDef = b2DefaultShapeDef();

    // origin to center
    shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));
    shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);

}

void BoxCollider::Update()
{

}


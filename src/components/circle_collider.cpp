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
    std::cout << "CircleCollider::Start() pos: " << std::endl;
    auto t = actor->GetComponent<Transform>()->position;
    std::cout << "CircleCollider::Start() pos: " << std::endl;


    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = b2Vec2{t.x,t.y};     // init position
    bodyDef.fixedRotation = true;           // disable rotation (for v3.x)

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    shapeDef = b2DefaultShapeDef();

    // origin to center
    circle = (b2Circle){
    .center = { CELL_SCALED_SIZE / 2.0f,CELL_SCALED_SIZE / 2.0f },
    .radius = CELL_SCALED_SIZE / 2.0f };

    shapeID = b2CreateCircleShape(bodyID,&shapeDef,&circle);    // create collision
}

void CircleCollider::Update()
{

}

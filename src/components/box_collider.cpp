#include "box_collider.hpp"


#include "../screen.hpp"
#include "../actor.hpp"

#include "transform.hpp"
#include <iostream>
// INFO: ####################################################################
// INFO: BoxCollider
// INFO: ####################################################################
BoxCollider::BoxCollider(Actor* a) : Collider(a)
{
    // std::cout<<this<<std::endl;
    shapeDef = b2DefaultShapeDef();
}

void BoxCollider::Start()
{
    auto t = actor->GetComponent<Transform>()->position;


    if(actor->parent == nullptr)
    {
        // std::cout<<"ああああああ"<<std::endl;
        bodyDef = b2DefaultBodyDef();
        bodyDef.type = b2_dynamicBody;
        bodyDef.position = b2Vec2{t.x,t.y};     // init position
        bodyDef.fixedRotation = true;           // disable rotation (for v3.x)

        bodyID = b2CreateBody(Collider::worldID,&bodyDef);

        shapeDef.enableContactEvents = true;    //
        shapeDef.enableSensorEvents = true;     //
        shapeDef.enableHitEvents = true;        //

        // origin to center
        // shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){size.x,size.y},b2MakeRot(0.0f));

        shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){(float)(CELL_SCALED_SIZE - 1),(float)(CELL_SCALED_SIZE - 1)},b2MakeRot(0.0f));

        // shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){(CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f},b2MakeRot(0.0f));
        // shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));

        shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);    // create collision

        b2Shape_SetFriction(shapeID,0.0f);

        b2Body_SetUserData(bodyID,actor);   // set user data
    }
    else
    {
    // std::cout<<this<<std::endl;
        // std::cout<<"BoxCollider::Start() : actor->parent != nullptr"<<std::endl;

        auto t = actor->parent->GetComponent<Collider>();


        shapeDef.enableContactEvents = true;    //
        shapeDef.enableSensorEvents = true;     //
        shapeDef.enableHitEvents = true;        //

        // origin to center
        // shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){size.x,size.y},b2MakeRot(0.0f));

        shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){(float)(CELL_SCALED_SIZE - 1),(float)(CELL_SCALED_SIZE - 1)},b2MakeRot(0.0f));

        // shape = b2MakeOffsetBox((CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f,(b2Vec2){(CELL_SCALED_SIZE - 1) * 0.5f,(CELL_SCALED_SIZE - 1) * 0.5f},b2MakeRot(0.0f));
        // shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));

            shapeID = b2CreatePolygonShape(t->bodyID,&shapeDef,&shape);    // create collision

        b2Shape_SetFriction(shapeID,0.0f);

        // std::cout<<"CreateShape being"<<std::endl;
            b2Body_SetUserData(t->bodyID,actor);   // set user data
        // std::cout<<"CreateShape end"<<std::endl;


        // std::cout<<"CreateShape end"<<std::endl;
        // std::cout<<"BoxCollider Start() end"<<std::endl;
    }
}

void BoxCollider::Update()
{

    // std::cout<<"void BoxCollider::Update() "<<std::endl;
}


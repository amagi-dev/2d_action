#include "tile.hpp"

#include "entity.hpp"
#include "screen.hpp"
#include "components/collider.hpp"

#include <iostream>


// INFO: ####################################################################
// INFO: Tile
// INFO: ####################################################################

Tile::Tile(const glm::vec2 p,const glm::vec2 texUV) : Entity(Type::Tile),position(p),uv(texUV)
{
    position = (glm::ivec2)(p * glm::vec2(CELL_SCALE,CELL_SCALE));
    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_staticBody;                                                       // can not move
    bodyDef.position = b2Vec2{((float)((int)position.x)),(float)((int)position.y)};     // init position
    bodyID = b2CreateBody(Collider::worldID,&bodyDef);

    shape = b2MakeOffsetBox((int)((CELL_SCALED_SIZE - 1) * 0.5f),(int)((CELL_SCALED_SIZE - 1) * 0.5f),(b2Vec2){(float)((int)((CELL_SCALED_SIZE - 1) * 0.5f)),(float)((int)((CELL_SCALED_SIZE - 1) * 0.5f))},b2MakeRot(0.0f));

    shapeDef = b2DefaultShapeDef();
    shapeDef.enableContactEvents = true;    //
    shapeDef.enableSensorEvents = true;     //
    shapeDef.enableHitEvents = true;        //


    shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);
    b2Shape_SetFriction(shapeID,0.0f);
}

void Tile::Start()
{
    b2Body_SetUserData(bodyID,this);   // set user data
}

void Tile::Init()
{
    texture = ray::LoadTexture("asset/sprite.png");
}

void Tile::Render()const
{

    // std::cout<< (int)type << std::endl;

    ray::Rectangle src = (ray::Rectangle){(float)uv.x,(float)uv.y,(float)CELL_SIZE,(float)CELL_SIZE};
    ray::Rectangle dest = (ray::Rectangle){(float)((int)position.x),(float)((int)position.y),(float)CELL_SCALED_SIZE,(float)CELL_SCALED_SIZE};
    DrawTexturePro(texture,src,dest,(ray::Vector2){0,0},0,ray::WHITE);
}

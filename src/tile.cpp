#include "tile.hpp"

#include "screen.hpp"
#include "components/collider.hpp"

// INFO: ####################################################################
// INFO: Tile
// INFO: ####################################################################

Tile::Tile(const glm::vec2 p, const glm::vec2 texUV,const ray::Texture2D *tex) : position(p), uv(texUV),texture(tex)
{
    position = p;
    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_staticBody;                               // can not move
    bodyDef.position = b2Vec2{(position.x),(position.y)};           // init position

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);

    shapeDef = b2DefaultShapeDef();
    // shape = b2MakeBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f);

    shape = b2MakeOffsetBox(CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f,(b2Vec2){CELL_SCALED_SIZE * 0.5f, CELL_SCALED_SIZE * 0.5f},b2MakeRot(0.0f));

    shapeID = b2CreatePolygonShape(bodyID,&shapeDef,&shape);
}

void Tile::Init()
{

}

void Tile::Render()const
{
    ray::Rectangle src = (ray::Rectangle){(float)uv.x,(float)uv.y,(float)CELL_SIZE,(float)CELL_SIZE};
    ray::Rectangle dest = (ray::Rectangle){position.x,position.y,(float)CELL_SCALED_SIZE,(float)CELL_SCALED_SIZE};
    DrawTexturePro(*texture,src,dest,(ray::Vector2){0,0},0,ray::WHITE);
}



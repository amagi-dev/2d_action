#ifndef ___TILE_HPP___
#define ___TILE_HPP___

#include "entity.hpp"

namespace ray
{
    #include <raylib.h>
};

class Tile : public Entity
{
private:

    static inline ray::Texture2D texture;

    b2Polygon shape;

    b2BodyDef bodyDef;
    b2BodyId bodyID;

    b2ShapeId shapeID;
    b2ShapeDef shapeDef;

    glm::vec2 position;
    glm::vec2 uv;


public:

    Tile(const glm::vec2 p,const glm::vec2 texUV);
    virtual ~Tile() = default;

    void Start();
    static void Init();
    void Render()const;

};

#endif

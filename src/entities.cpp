#include "entities.hpp"

#include "screen.hpp"

#include <iostream>
#include <box2d/box2d.h>
#include <memory>
#include <raylib.h>

// INFO: ####################################################################
// INFO: Tile
// INFO: ####################################################################
Tile::Tile(const glm::vec2 p, const glm::vec2 texUV,const ray::Texture *tex) : position(p), uv(texUV),texture(tex)
{
    bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_staticBody;                               // can not move
    bodyDef.position = b2Vec2{position.x * CELL_SCALE,position.y * CELL_SCALE};           // init position

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);

    shapeDef = b2DefaultShapeDef();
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


// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################


Actor::Actor()
{
    //std::cout << "Actor::Actor() begin "<< this << std::endl;
    // components.resize(0);
}



void Actor::Init()
{

}

void Actor::Start()
{
    for(auto& component : components)
    {
        component->Start();
    }
}
void Actor::Update()
{
    for(auto& component : components)
    {
        component->Update();
    }
}


void Actor::RenderUpdate()
{
    for(auto& component : components)
    {
        component->RenderUpdate();
    }
}



// INFO: ####################################################################
// INFO: Component
// INFO: ####################################################################
Component::Component(Actor* a) : actor(a)
{

}

// INFO: ####################################################################
// INFO: Collider
// INFO: ####################################################################
Collider::Collider(Actor* a) : Component(a)
{

}

void Collider::Init()
{
    worldDef = b2DefaultWorldDef();
    worldDef.gravity = b2Vec2{0.0f,9.8f};
    worldID = b2CreateWorld(&Collider::worldDef);
}



glm::vec2 Collider::getPosition()const
{
    b2Pos pos = b2Body_GetPosition(bodyID);
    return glm::vec2(pos.x,pos.y);
}
void Collider::WorldUpdate()
{
    b2World_Step(Collider::worldID,ray::GetFrameTime(),4);
}
// INFO: ####################################################################
// INFO: Renderer
// INFO: ####################################################################
Renderer::Renderer(Actor* a) : Component(a)
{

}

void Renderer::Init()
{
    LoadTexture("asset/sprite.png");
    LoadTexture("asset/enemy.png");
    LoadTexture("asset/enemy_fly.png");
    LoadTexture("asset/player.png");
}

// INFO: ####################################################################
// INFO: Transform
// INFO: ####################################################################
Transform::Transform(Actor* a) : Component(a)
{

}

void Transform::Start()
{

}

void Transform::Update()
{
    position = actor->GetComponent<Collider>()->getPosition();
}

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
    bodyDef.position = b2Vec2{t.x,t.y}; // init position

    bodyID = b2CreateBody(Collider::worldID,&bodyDef);
    shapeDef = b2DefaultShapeDef();

    // origin to center
    circle = (b2Circle){
    .center = { CELL_SCALED_SIZE / 2.0f,CELL_SCALED_SIZE / 2.0f },
    .radius = CELL_SCALED_SIZE / 2.0f};

    shapeID = b2CreateCircleShape(bodyID,&shapeDef,&circle);

}

void CircleCollider::Update()
{

}


// INFO: ####################################################################
// INFO: SpriteRenderer
// INFO: ####################################################################

SpriteRenderer::SpriteRenderer(Actor* a) : Renderer(a)
{

}

void SpriteRenderer::Start()
{
    transform = actor->GetComponent<Transform>();
}

void SpriteRenderer::SetTexture(std::string filePath)
{
    texture = Renderer::GetTexture(filePath);
}

void SpriteRenderer::Update()
{

}

void SpriteRenderer::RenderUpdate()
{
    // std::cout << "SpriteRenderer::RenderUpdate() begin "<< std::endl;
    ray::Rectangle src = (ray::Rectangle){(float)0.0f,(float)0.0f,(float)CELL_SIZE,(float)CELL_SIZE};
    ray::Rectangle dest = (ray::Rectangle){transform->position.x,transform->position.y,(float)CELL_SCALED_SIZE,(float)CELL_SCALED_SIZE};
    DrawTexturePro(*texture,src,dest,(ray::Vector2){0,0},0,ray::WHITE);
}

// INFO: ####################################################################
// INFO: CharacterMovement
// INFO: ####################################################################

CharacterMovement::CharacterMovement(Actor* a) : Component(a)
{
    velocity = glm::vec2(0.0f,0.0f);
}

void CharacterMovement::Start()
{

}

void CharacterMovement::Update()
{
    velocity.y = 9.8 * 100 *  ray::GetFrameTime(); // gravity
    b2Body_SetLinearVelocity(actor->GetComponent<Collider>()->bodyID,b2Vec2{velocity.x,velocity.y});
    glm::vec2 pos = glm::vec2(b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).x,b2Body_GetPosition(actor->GetComponent<Collider>()->bodyID).y);
    actor->GetComponent<Transform>()->position = pos;

    std::cout << "CharacterMovement::Update() pos: " << pos.x << "," << pos.y << std::endl;
}

void InitEntities()
{
    Collider::Init();
    Tile::Init();
    Renderer::Init();
}

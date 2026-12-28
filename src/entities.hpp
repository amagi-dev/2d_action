#ifndef ___ENTITIES_HPP___
#define ___ENTITIES_HPP___

#include <glm/glm.hpp>
#include <box2d/box2d.h>
#include <memory>

namespace ray
{
    #include <raylib.h>
};


class Component;
class Renderer;
class Collider;


enum class Tag
{
    None,
    Player,
    Enemy,
    Bullet
};

class Entity
{
public:
    Entity() = default;
    virtual ~Entity() = default;

    Tag tag;

};


// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################
class Actor : public Entity
{
private:

    std::vector<std::shared_ptr<Component>> components;
public:


    Actor();
    ~Actor() = default;

    template<typename T>
    std::shared_ptr<T> AddComponent()
    {
        for(auto& c : components)
        {
            if(dynamic_pointer_cast<T>(c))
            {
                return nullptr;
            }
        }

        components.push_back(std::make_shared<T>(this));
        return dynamic_pointer_cast<T>(components.back());
    }

    template<typename T>
    std::shared_ptr<T> GetComponent()
    {
        for(auto& c : components)
        {
            if(dynamic_pointer_cast<T>(c))
            {
                return dynamic_pointer_cast<T>(c);
            }
        }

        return nullptr;
    }



    void Init();

    void Start();

    void Update();
    void RenderUpdate();



};

// INFO: ####################################################################
// INFO: Tile
// INFO: ####################################################################
class Tile
{
private:

    const ray::Texture2D *texture;


    b2Polygon shape;

    b2BodyDef bodyDef;
    b2BodyId bodyID;

    b2ShapeId shapeID;
    b2ShapeDef shapeDef;

    glm::vec2 position;
    glm::vec2 uv;

public:

    Tile(const glm::vec2 p,const glm::vec2 texUV,const ray::Texture *tex);
    ~Tile() = default;

    static void Init();
    void Render()const;

};

// INFO: ####################################################################
// INFO: Component
// INFO: ####################################################################
class Component
{
public:
    Actor *actor;

    Component(Actor* a);

    virtual ~Component() = default;

    virtual void Start() = 0;
    virtual void Update() = 0;
    virtual void RenderUpdate(){    };
};
// INFO: ####################################################################
// INFO: Collider
// INFO: ####################################################################
class Collider : public Component
{
public:

    inline static b2WorldId worldID;
    inline static b2WorldDef worldDef;


    b2BodyDef bodyDef;
    b2BodyId bodyID;
    b2ShapeId shapeID;
    b2ShapeDef shapeDef;

    static void Init();

    virtual void Start()override = 0;
    virtual void Update()override = 0;

    static void WorldUpdate();

    glm::vec2 getPosition()const;

    Collider(Actor *a);
    virtual ~Collider() = default;
};

class Renderer : public Component
{
private:

    struct Sprite
    {
        ray::Texture2D texture;
        std::string filePath;
    };


    static inline std::vector<Sprite> sprites;
public:

    static inline  ray::Texture2D* GetTexture(const std::string& filePath)
    {
        for(auto& sprite : sprites)
        {
            if(sprite.filePath == filePath)
            {
                return &(sprite.texture);
            }
        }

        return nullptr;
    }


    static inline void LoadTexture(const std::string& filePath)
    {
        for(auto& sprite : sprites)
        {
            if(sprite.filePath == filePath)
            {
                return;
            }
        }
        sprites.push_back({ray::LoadTexture(filePath.c_str()),filePath});
    }

    Renderer(Actor* a);
    virtual ~Renderer() = default;

    virtual void Start()override = 0;
    virtual void Update()override = 0;

    inline static ray::Font font;

    static void Init();
};

class Transform : public Component
{
public:
    Transform(Actor* a);
    virtual ~Transform() = default;

    virtual void Start() override;
    virtual void Update() override;

    glm::vec2 position = glm::vec2(0.0f,0.0f);
    float scale = 1.0f;
};

class CircleCollider : public Collider
{
public:

    CircleCollider(Actor* a);
    ~CircleCollider() = default;
    virtual void Start()override;
    virtual void Update()override;


    b2Circle circle;

    float radius = 0.0f;

};

class BoxCollider : public Collider
{
public:
    BoxCollider(Actor* a);
    ~BoxCollider() = default;
    virtual void Start()override;
    virtual void Update()override;

    b2Polygon shape;
};

class SpriteRenderer : public Renderer
{
private:
    std::shared_ptr<Transform> transform;

    ray::Texture2D* texture;
public:

    void SetTexture(std::string filePath);


    SpriteRenderer(Actor* a);
    ~SpriteRenderer() = default;

    virtual void Start()override;
    virtual void Update()override;
    virtual void RenderUpdate()override;


    glm::vec2 uv;

};

class CharacterMovement : public Component
{
public:

    CharacterMovement(Actor* a);
    ~CharacterMovement() = default;

    virtual void Start()override;
    virtual void Update()override;

    glm::vec2 velocity;
};


void InitEntities();

#endif

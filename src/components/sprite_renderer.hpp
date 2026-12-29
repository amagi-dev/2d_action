#ifndef ___SPRITE_RENDERER_HPP___
#define ___SPRITE_RENDERER_HPP___

#include "renderer.hpp"

class Transform;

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

#endif

#ifndef ___RENDERER_HPP___
#define ___RENDERER_HPP___

#include "component.hpp"

namespace ray
{
    #include <raylib.h>
};

class Actor;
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


#endif

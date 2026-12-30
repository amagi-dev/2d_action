#include "map_loader.hpp"

namespace ray
{
    #include <raylib.h>
};

#include "screen.hpp"
#include <iostream>

#include "tile.hpp"
#include "actor.hpp"

#include "components/collider.hpp"
#include "components/renderer.hpp"

int main()
{
    // init
    ray::SetConfigFlags(ray::FLAG_VSYNC_HINT);
    ray::InitWindow(windowSize.x,windowSize.y,"Shooting");  // init window
    ray::SetWindowSize(windowSize.x,windowSize.y);          // set window size
    ray::SetWindowPosition((3840 / 2) - (windowSize.x / 2),2160 / 2 - (windowSize.y / 2));          // set window size
    // ray::SetConfigFlags(ray::FLAG_WINDOW_RESIZABLE);        // resize event

    // render texture
    ray::RenderTexture2D target = ray::LoadRenderTexture((int)windowSize.x,(int)windowSize.y);
    ray::SetTextureFilter(target.texture,ray::TEXTURE_FILTER_POINT);

    // renderer setup
    ray::Font font = ray::LoadFont("asset/default.otf");

    // camera
    ray::Camera2D camera = { }; // init camera
    // camera.offset = (ray::Vector2({(float)((float)screenBaseSize.x / 2.0f),(float)((float)screenBaseSize.y / 2.0f)}));    // offset
    // camera.target = (ray::Vector2({(float)((float)screenBaseSize.x / 2.0f),(float)((float)screenBaseSize.y / 2.0f)}));    // offset

    camera.offset = (ray::Vector2({0,0}));    // offset
    camera.target = (ray::Vector2({0,0}));    // offset

    camera.rotation = 0.0f;     // rotation
    camera.zoom = 1.0f;         // zoom

    Collider::Init();
    Renderer::Init();
    Tile::Init();


    std::vector<std::shared_ptr<Actor>> actors;
    std::vector<Tile> tiles;

    LoadTile("asset/debug.json","stage",&tiles);
    LoadActor("asset/debug.json","entities",&actors);

    // std::cout<<"actors size: "<<actors.size()<<std::endl;

    for(auto& actor : actors)
    {
        actor->Start();
    }



    for(auto& tile : tiles)
    {
        tile.Start();
    }

    std::cout<<"っっっっっっｑ"<<std::endl;


    ray::SetWindowSize(windowSize.x,windowSize.y);
    ray::SetWindowPosition((3840 / 2) - (windowSize.x / 2),2160 / 2 - (windowSize.y / 2));          // set window size

    while(!ray::WindowShouldClose())
    {
        /*############################################################
        #         Draw to the render texture
        ############################################################*/
        ray::BeginTextureMode(target);
        ray::BeginMode2D(camera);
        ray::ClearBackground(ray::BLACK);

        for(const auto& tile : tiles)
        {
            tile.Render();
        }

        for(auto& actor : actors)
        {
            actor->Update();
        }

        for(auto& actor : actors)
        {
            actor->RenderUpdate();
        }

        Collider::WorldUpdate();

        ray::EndTextureMode();
        ray::EndMode2D();

        /*############################################################
        #         Draw to the render texture to the screen
        ############################################################*/
        ray::BeginDrawing();
        ray::ClearBackground(ray::BLACK);

        ray::DrawTexturePro(
            target.texture,
            (ray::Rectangle){0,0,(float)target.texture.width,-(float)target.texture.height},    // Source (flipped)
            (ray::Rectangle){0,0,(float)windowSize.x,(float)windowSize.y},                      // Destination
            (ray::Vector2){0,0},                                                                // Origin
            0.0f,                                                                               // Rotation
            ray::WHITE);
        ray::EndDrawing();
    }

    return 0;
}

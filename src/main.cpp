#include "map_loader.hpp"

namespace ray
{
    #include <raylib.h>
};

// #include "entities.hpp"
#include "screen.hpp"
#include <iostream>

//
// std::vector<Tile> LoadTile(const std::string& filepath,const std::string& layerName,const ray::Texture& texture)
// {
//     std::ifstream file(filepath);
//     json mapData = json::parse(file);
//
//     std::vector<Tile> layerData;
//
//     for(auto layer : mapData["layers"])
//     {
//         if(std::string(layer["name"]) == layerName)
//         {
//             int cols = layer["gridCellsX"];
//             int cellW = layer["gridCellWidth"];
//             int cellH = layer["gridCellHeight"];
//
//             const auto& tiles = layer["data"];
//
//             for(size_t i = 0; i < tiles.size(); ++i)
//             {
//                 int tileID = tiles[i];
//                 if (tileID == -1)
//                 {
//                     continue;
//                 }
//
//
//                 // position
//                 int gridX = i % cols;
//                 int gridY = i / cols;
//                 float worldX = gridX * cellW;
//                 float worldY = gridY * cellH;
//                 glm::vec2 p = glm::vec2(worldX,worldY);
//
//                 // uv
//                 //
//                 // std::cout << "texture.width: " << texture.width << std::endl;
//                 int sheetCols = texture.width / CELL_SIZE;
//                 int sheetRows = texture.height / CELL_SIZE;
//                 int tileX = tileID % sheetCols;
//                 int tileY = tileID / sheetCols;
//                 int pixelX = tileX * CELL_SIZE;
//                 int pixelY = tileY * CELL_SIZE;
//
//                 glm::vec2 uv = glm::vec2(pixelX,pixelY);
//
//                 layerData.push_back(Tile(p,uv));   // move
//             }
//         }
//     }
//
//     return std::move(layerData);
// }
//
// void LoadActor(const std::string& filepath,const std::string& layerName,std::vector<Actor> *actors)
// {
//     std::ifstream file(filepath);
//     json mapData = json::parse(file);
//
//     for(auto layer : mapData["layers"])
//     {
//         if(std::string(layer["name"]) == layerName)
//         {
//             int cols = layer["gridCellsX"];
//             int cellW = layer["gridCellWidth"];
//             int cellH = layer["gridCellHeight"];
//
//             const auto& e = layer["entities"];
//             for(size_t i = 0; i < e.size(); ++i)
//             {
//
//                 std::cout<<e[i]<<std::endl;
//
//                 glm::vec2 pos = glm::vec2(e[i]["x"],e[i]["y"]);
//                 std::string name = std::string(e[i]["name"]);
//                 if(name == std::string("player"))
//                 {
//                     std::cout << "LoadActor() Player" <<pos.x <<" , "<< pos.y<< std::endl;
//                     CreateActor(pos,&actors->emplace_back());   // move
//                 }
//                 else if(name == std::string("Enemy"))
//                 {
//                     // CreateActor(p,&actors->emplace_back());   // move
//                 }
//                 else if(name == std::string("NPC"))
//                 {
//                     // CreateActor(p,&actors->emplace_back());   // move
//                 }
//                 else if(name == std::string("Item"))
//                 {
//                     // CreateActor(p,&actors->emplace_back());   // move
//                 }
//                 else if(name == std::string("Obstacle"))
//                 {
//                     // CreateActor(p,&actors->emplace_back());   // move
//                 }
//                 else
//                 {
//                     std::cout << "[Eroor] LoadActor() unknown entity name: " << name << std::endl;
//                 }
//             }
//         }
//     }
// }
//

int main()
{
    // init
    // ray::SetConfigFlags(ray::FLAG_VSYNC_HINT);
    ray::InitWindow(windowSize.x,windowSize.y,"Shooting");  // init window
    ray::SetWindowSize(windowSize.x,windowSize.y);          // set window size
    ray::SetWindowPosition((3840 / 2) - (windowSize.x / 2),2160 / 2 - (windowSize.y / 2));          // set window size
                                                                                                    //
    // ray::SetConfigFlags(ray::FLAG_WINDOW_RESIZABLE);        // resize event

    // render texture
    ray::RenderTexture2D target = ray::LoadRenderTexture((int)windowSize.x,(int)windowSize.y);
    ray::SetTextureFilter(target.texture,ray::TEXTURE_FILTER_POINT);

    // renderer setup
    ray::Font font = ray::LoadFont("asset/default.otf");


    // camera
    ray::Camera2D camera = { };                     // init camera
    // camera.offset = (ray::Vector2({(float)((float)screenBaseSize.x / 2.0f),(float)((float)screenBaseSize.y / 2.0f)}));    // offset
    // camera.target = (ray::Vector2({(float)((float)screenBaseSize.x / 2.0f),(float)((float)screenBaseSize.y / 2.0f)}));    // offset

    camera.offset = (ray::Vector2({0,0}));    // offset
    camera.target = (ray::Vector2({0,0}));    // offset

    camera.rotation = 0.0f; // rotation
    camera.zoom = 1.0f;     // zoom
    // std::vector<Actor> actors;

    // InitEntities();
    //
    // std::vector<Tile> tiles = LoadTile("asset/debug.json","stage");
    // std::vector<Actor> actors;
    //
    // LoadActor("asset/debug.json","entities",&actors);
    //
    // for(auto& actor : actors)
    // {
    //     actor.Start();
    // }
    //

    while(!ray::WindowShouldClose())
    {
        ray::SetWindowSize(windowSize.x,windowSize.y);
        ray::SetWindowPosition((3840 / 2) - (windowSize.x / 2),2160 / 2 - (windowSize.y / 2));          // set window size

        /*############################################################
        #         Draw to the render texture
        ############################################################*/
        ray::BeginTextureMode(target);
        ray::BeginMode2D(camera);
        ray::ClearBackground(ray::BLACK);

        float v = ray::GetMouseWheelMove();

        if(v != 0)
        {
            if(v > 0)
            {
                camera.zoom += v * 30 * ray::GetFrameTime();
            }
            else
            {
                camera.zoom += v * 30 * ray::GetFrameTime();

                if(camera.zoom < 0.1f)
                {
                    camera.zoom = 0.1f;
                }
            }
        }

        int a = 0;
        std::cout << "camera.zoom: " << camera.zoom << std::endl;
        // for(const auto& tile : tiles)
        // {
        //     tile.Render();
        // }
        //
        // for(auto& actor : actors)
        // {
        //     actor.Update();
        // }
        //
        // for(auto& actor : actors)
        // {
        //     actor.RenderUpdate();
        // }
        //
        // Collider::WorldUpdate();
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

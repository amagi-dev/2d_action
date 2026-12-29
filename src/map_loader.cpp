#include "map_loader.hpp"


#include "screen.hpp"

#include <fstream>
#include <vector>
#include <iostream>

#include <nlohmann/json.hpp>
using nlohmann::json;

//
// std::vector<Tile> LoadTile(const std::string& filepath,const std::string& layerName)
// {
//     // std::ifstream file(filepath);
//     // json mapData = json::parse(file);
//     //
//     // std::vector<Tile> layerData;
//     //
//     // for(auto layer : mapData["layers"])
//     // {
//     //     if(std::string(layer["name"]) == layerName)
//     //     {
//     //         int cols = layer["gridCellsX"];
//     //         int cellW = layer["gridCellWidth"];
//     //         int cellH = layer["gridCellHeight"];
//     //
//     //         const auto& tiles = layer["data"];
//     //
//     //         for(size_t i = 0; i < tiles.size(); ++i)
//     //         {
//     //             int tileID = tiles[i];
//     //             if (tileID == -1)
//     //             {
//     //                 continue;
//     //             }
//     //
//     //             // std::cout<<std::string(layer["tileset"])<<std::endl; // DEBUG: check i   file name
//     //
//     //             // position
//     //             int gridX = i % cols;
//     //             int gridY = i / cols;
//     //             float worldX = gridX * cellW;
//     //             float worldY = gridY * cellH;
//     //             glm::vec2 p = glm::vec2(worldX * CELL_SCALE,worldY * CELL_SCALE);
//     //
//     //             glm::vec2 size;
//     //             std::string filePath = std::string("asset/") + std::string(layer["tileset"]);
//     //             size.x = Renderer::GetTexture(filePath)->width;
//     //             size.y = Renderer::GetTexture(filePath)->height;
//     //
//     //             int sheetCols = size.x / CELL_SIZE;
//     //             int sheetRows = size.y / CELL_SIZE;
//     //
//     //             int tileX = tileID % sheetCols;
//     //             int tileY = tileID / sheetCols;
//     //             int pixelX = tileX * CELL_SIZE;
//     //             int pixelY = tileY * CELL_SIZE;
//     //
//     //             glm::vec2 uv = glm::vec2(pixelX,pixelY);
//     //
//     //             layerData.push_back(Tile(p,uv,Renderer::GetTexture(filePath)));   // move
//     //         }
//     //     }
//     // }
//
//     // return std::move(layerData);
//     std::vector<Tile> layerData;
// }
//
// void LoadActor(const std::string& filepath,const std::string& layerName,std::vector<Actor> * const actors)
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


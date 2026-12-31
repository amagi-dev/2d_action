#ifndef ___MAP_LOADER_HPP___
#define ___MAP_LOADER_HPP___

#include <memory>
#include <string>
#include <vector>

class Actor;
class Tile;

void LoadTile(const std::string& filepath,const std::string& layerName,std::vector<Tile> *const tiles);
void LoadActor(const std::string& filepath,const std::string& layerName, std::vector<std::unique_ptr<Actor>> *const actors);

#endif

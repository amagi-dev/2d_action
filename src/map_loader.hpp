#ifndef ___MAP_LOADER_HPP___
#define ___MAP_LOADER_HPP___

#include <string>
#include <vector>

class Actor;
class Tile;

std::vector<Tile> LoadTile(const std::string& filepath,const std::string& layerName);
void LoadActor(const std::string& filepath,const std::string& layerName,std::vector<Actor> * const actors);

#endif

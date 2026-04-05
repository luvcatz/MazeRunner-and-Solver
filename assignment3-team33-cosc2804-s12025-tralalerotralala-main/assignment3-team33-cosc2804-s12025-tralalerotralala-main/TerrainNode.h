#ifndef TERRAIN_NODE_H
#define TERRAIN_NODE_H
#include "mcpp/mcpp.h"

class TerrainNode {
public:
    TerrainNode(const mcpp::Coordinate &c, mcpp::BlockType b, TerrainNode* nextLoc = nullptr);
    void InsertAfter(TerrainNode* nodeLoc);
    TerrainNode* GetNext() const;
    const mcpp::Coordinate& GetCoord() const;
    mcpp::BlockType GetBlock() const;
private:
    mcpp::Coordinate coord;
    mcpp::BlockType blockID;
    TerrainNode* nextNodePtr;
};
#endif
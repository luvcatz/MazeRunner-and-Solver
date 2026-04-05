#include "mcpp/mcpp.h"
#include "TerrainNode.h"

TerrainNode::TerrainNode(const mcpp::Coordinate &c, mcpp::BlockType b, TerrainNode* nextLoc) {
    this->coord = c;
    this->blockID = b;
    this->nextNodePtr = nextLoc;
}

void TerrainNode::InsertAfter(TerrainNode* nodeLoc) {
   TerrainNode* tmpNext = nullptr;
   
   tmpNext = this->nextNodePtr;    // Remember next
   this->nextNodePtr = nodeLoc;    // this -- node -- ?
   nodeLoc->nextNodePtr = tmpNext; // this -- node -- next
}

TerrainNode* TerrainNode::GetNext() const {
    return this->nextNodePtr;
}

const mcpp::Coordinate& TerrainNode::GetCoord() const {
    return this->coord;
}
mcpp::BlockType TerrainNode::GetBlock() const {
    return this->blockID;
}

#ifndef TERRAIN_LINKED_LIST_H
#define TERRAIN_LINKED_LIST_H

#include "TerrainNode.h"

class TerrainLinkedList {
    public:
        TerrainLinkedList();
        ~TerrainLinkedList(); // destructor

        void Prepend(const mcpp::Coordinate& c, mcpp::BlockType b);
        TerrainNode* GetHead() const;
    private:
        TerrainNode* head;
};

#endif
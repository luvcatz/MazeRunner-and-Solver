#include "TerrainLinkedList.h"

TerrainLinkedList::TerrainLinkedList() {
    head = nullptr;
}

TerrainLinkedList::~TerrainLinkedList() {
    while (head) {
        TerrainNode* next = head->GetNext();
        delete head;
        head = next;
    }
}

void TerrainLinkedList::Prepend(const mcpp::Coordinate& c, mcpp::BlockType b) {
    TerrainNode* newNode = new TerrainNode(c, b, head);
    head = newNode;
}

TerrainNode* TerrainLinkedList::GetHead() const {
    return head;
}
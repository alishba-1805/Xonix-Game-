/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "MatchQueue.h"
#include "Player.h"

void MatchQueue::enqueue(Player* p) {
    QueueNode* newNode = new QueueNode(p);
    
    if (head == nullptr || p->getTotalPoints() > head->player->getTotalPoints()) {
        newNode->next = head;
        head = newNode;
        return;
    }
    
    QueueNode* current = head;
    while (current->next != nullptr && current->next->player->getTotalPoints() >= p->getTotalPoints()) {
        current = current->next;
    }
    
    newNode->next = current->next;
    current->next = newNode;
}

#ifndef SINGLYLIST_H
#define SINGLYLIST_H

struct adjNode {
    int vertex;
    int weight;
    adjNode* next;
};

class SinglyList {
public:
    adjNode* head;

    SinglyList() {
        head = nullptr;
    }

    void insert(int vertex, int weight) {
        adjNode* newNode = new adjNode;
        newNode->vertex = vertex;
        newNode->weight = weight;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
        }
        else {
            adjNode* temp = head;

            while (temp->next != nullptr) {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }
};

#endif
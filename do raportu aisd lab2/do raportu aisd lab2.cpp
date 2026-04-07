

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <time.h>
using namespace std;


struct Node {
    int key = 0;
    Node* next = nullptr;
    Node* previous = nullptr;
};

Node* head = nullptr;
Node* last = nullptr;

void addNode(int x)
{
    Node* node = new Node();
    node->key = x;

    node->next = head;
    node->previous = nullptr;

    if (head != nullptr)
        head->previous = node;
    else
        last = node;   

    head = node;
}

bool ListSearch(int x) {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == x) {
            return true;
        }
        current = current->next;
    }
    return false;
}

int main() {

    int n = 40000;   
    int m = 10;    

    vector<int> tab(n);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100000);

    for (int i = 0; i < n; i++) { 
        tab[i] = i; // 
    }

    for (int i = 0; i < n; i++) {
        addNode(tab[i]); 
    }

    shuffle(tab.begin(), tab.end(), gen);

    clock_t begin = clock();

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            ListSearch(tab[j]);
        }
    }

    clock_t duration = clock() - begin;
    double avg = (double)duration / CLOCKS_PER_SEC / (m * n);
    cout << avg;


    return 0;
}




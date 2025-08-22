#include <bits/stdc++.h>
using namespace std;

class Node {
public:
  int key, val;
  Node *next;
  Node *prev;
  Node(int uniqueID, int tempVal) {
    key = uniqueID;
    val = tempVal;
    next = nullptr;
    prev = nullptr;
  }
};
class LRUCache {
private:
  int capacity;
  Node *head, *tail;
  unordered_map<int, Node *> keyMap;

public:
  LRUCache(int capacity) {
    this->capacity = capacity;
    head = new Node(-1, -1);
    tail = new Node(-1, -1);
    head->next = tail;
    tail->prev = head;
  }
  void addToBeginning(Node *node) {
    node->next = head->next;
    node->prev = head;
    head->next = node;
    node->next->prev = node;
  }
  void removeFromAnyWhere(Node *node) {
    node->next->prev = node->prev;
    node->prev->next = node->next;
  }
  int get(int key) {
    if (keyMap.find(key) != keyMap.end() && !keyMap.empty()) {
      Node *node = keyMap[key];
      removeFromAnyWhere(node);
      addToBeginning(node);
      return node->val;
    }
    return -1;
  }
  void put(int key, int val) {
    if (keyMap.find(key) != keyMap.end() && keyMap.size() < capacity) {
      Node *temp = keyMap[key];
      temp->val = val;
      removeFromAnyWhere(temp);
      addToBeginning(temp);
    } else {
      if (keyMap.size() >= capacity) {
        Node *Last = tail->prev;
        removeFromAnyWhere(Last);
        keyMap.erase(Last->key);
      }
      Node *temp = new Node(key, val);
      keyMap[key] = temp;
      addToBeginning(temp);
    }
  }
  void print() {
    Node *curr = head->next;
    cout << "LRU Cache" << endl;
    while (curr != tail) {
      cout << "[" << curr->key << " = " << curr->val << "]" << endl;
      curr = curr->next;
    }
  }
};
class listNode {
public:
  int key, val, freq;
  listNode *next;
  listNode *prev;
  listNode(int key, int val) {
    this->key = key;
    this->val = val;
    this->freq = 1;
    next = nullptr;
    prev = nullptr;
  }
};
class LFUCache {
private:
  int capacity, minFreq;
  unordered_map<int, listNode *> keyMap;
  unordered_map<int, list<listNode *>> freqMap;
  unordered_map<int, list<listNode *>::iterator> nodeIterator;

public:
  LFUCache(int capacity) { this->capacity = capacity; }
  void updateFrequency(listNode *node) {
    // erase from the freqMap
    int frequency = node->freq;
    freqMap[frequency].erase(nodeIterator[node->key]);

    // if it becomes empty update minFreq
    if (freqMap[frequency].empty()) {
      freqMap.erase(frequency);
      if (frequency == minFreq) {
        minFreq++;
      }
    }
    // update the frequency and then freqMap as well as the nodeIterator
    node->freq++;
    freqMap[frequency + 1].push_back(node);
    nodeIterator[node->key] = --freqMap[node->freq].end();
  }

  int get(int key) {
    if (keyMap.find(key) != keyMap.end()) {
      listNode *node = keyMap[key];
      updateFrequency(node);
      return keyMap[key]->val;
    }
    return -1;
  }
  void put(int key, int value) {
    if (capacity == 0)
      return;

    if (keyMap.find(key) != keyMap.end()) {
      listNode *node = keyMap[key];
      node->val = value;
      updateFrequency(node);
    } else {
      if (keyMap.size() >= capacity) {
        listNode *toRemove = freqMap[minFreq].front();
        keyMap.erase(toRemove->key);
        nodeIterator.erase(toRemove->key);
        freqMap[minFreq].pop_front();
        delete toRemove;
      }
    }

    listNode *node = new listNode(key, value);
    keyMap[key] = node;
    minFreq = 1;
    freqMap[1].push_back(node);
    nodeIterator[node->key] = --freqMap[node->freq].end();
  }
  void print() {
    cout << "LFU Cache" << endl;
    for (auto it : keyMap) {
      cout << "[" << it.second->key << " = " << it.second->val << "]" << endl;
    }
  }
};
int main() {
  LRUCache *lRUCache = new LRUCache(2);
  lRUCache->put(1, 1); // cache is {1 = 1}
  lRUCache->put(2, 2); // cache is {1 = 1, 2 = 2}
  lRUCache->get(1);    // return 1
  lRUCache->put(3, 3); // LRU key was 2, evicts key 2, cache is {1 = 1, 3 = 3}
  lRUCache->get(2);    // returns -1 (not found)
  lRUCache->put(4, 4); // LRU key was 1, evicts key 1, cache is {4 = 4, 3 = 3}
  lRUCache->get(1);    // return -1 (not found)
  lRUCache->get(3);    // return 3
  lRUCache->get(4);    // return 4
  lRUCache->print();

  LFUCache *lFUCache = new LFUCache(2);
  lFUCache->put(1, 1); // cache=[1,_], cnt(1) = 1
  lFUCache->put(2, 2); // cache=[2,1], cnt(2) = 1, cnt(1) = 1
  lFUCache->get(1);    // return 1; cache=[1,2], cnt(2) = 1, cnt(1) = 2
  lFUCache->put(3, 3); // 2 is the LFU key because cnt(2) = 1 is the smallest,
                       // invalidate 2. cache=[3,1], cnt(3) = 1, cnt(1) = 2
  lFUCache->get(2);    // return -1 (not found)
  lFUCache->get(3);    // return 3; cache=[3,1], cnt(3) = 2, cnt(1) = 2
  lFUCache->put(4, 4); // Both 1 and 3 have the same cnt, but 1 is LRU,
                       // invalidate 1. cache=[4, 3], cnt(4) = 1, cnt(3) = 2
  lFUCache->get(1);    // return -1 (not found)
  lFUCache->get(3);    // return 3; cache=[3,4], cnt(4) = 1, cnt(3) = 3
  lFUCache->get(4);    // return 4; cache=[4,3], cnt(4) = 2, cnt(3) = 3
  lFUCache->print();
  return 0;
}

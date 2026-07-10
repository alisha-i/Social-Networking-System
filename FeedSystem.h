#ifndef FEEDSYSTEM_H
#define FEEDSYSTEM_H

#include "Graph.h"
#include "MessagingSystem.h"
#include <iostream>
using namespace std;

struct FeedItemNode {
    int userID;
    char content[300];
    int likes;
    int timestamp;
    int relevance;
    FeedItemNode* next;
};

class FeedSystem {
private:
    FeedItemNode* feedHead;
    int feedCount;
    Graph* graphPtr;
    MessagingSystem* messagingPtr;

public:
    FeedSystem();
    void setReferences(Graph* g, MessagingSystem* m);
    void generatePersonalizedFeed(int userID);
    void displayPersonalizedFeed() const;
    void displayTrendingFeed() const;
    int calculateRelevance(int userID, int postUserID);
    void clearFeed();
};

#endif
#ifndef MESSAGINGSYSTEM_H
#define MESSAGINGSYSTEM_H

#include <iostream>
using namespace std;

struct MessageNode {
    int senderID;
    int receiverID;
    char content[200];
    int timestamp;
    MessageNode* next;
};

struct PostNode {
    int userID;
    char content[300];
    int likes;
    int timestamp;
    PostNode* next;
};


struct ActivityNode {
    int userID;
    char actionType[50];
    int timestamp;
    ActivityNode* next;
};

class MessagingSystem {
private:
    MessageNode* msgFront;
    MessageNode* msgRear;
    int messageCount;

    PostNode* postsHead;
    int postCount;

    ActivityNode* activityTop;
    int activityCount;

public:
    MessagingSystem();

    void sendMessage(int senderID, int receiverID, const char* content);
    void displayMessages(int userID) const;
    void displayAllMessages() const;

    void addPost(int userID, const char* content);
    void displayAllPosts() const;
    void likePost(int postIndex);

    void logActivity(int userID, const char* actionType);
    void undoLastActivity();
    void displayActivityHistory() const;

    int getMessageCount() const;
    int getPostCount() const;

    const PostNode* getPostByIndex(int index) const;
};

#endif
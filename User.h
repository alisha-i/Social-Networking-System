#ifndef USER_H
#define USER_H

#include <iostream>
using namespace std;

struct FriendNode {
    int friendUserID;
    int weight;
    FriendNode* next;
};

class User {
private:
    int userID;
    char name[50];
    int age;
    char interests[100];
    int activityScore;
    bool onlineStatus;

    
    FriendNode* friendsHead;

public:
    User();
    User(int id, const char* n, int a, const char* inter);

    void setUserID(int id);
    void setName(const char* n);
    void setAge(int a);
    void setInterests(const char* inter);
    void setActivityScore(int score);
    void setOnlineStatus(bool status);

    int getUserID() const;
    const char* getName() const;
    int getAge() const;
    const char* getInterests() const;
    int getActivityScore() const;
    bool getOnlineStatus() const;

    FriendNode* getFriendsHead() const; 
    void addFriend(int otherUserId, int weight);
    void removeFriend(int otherUserId);
    int getFriendshipWeight(int otherUserId) const;

    void displayUser() const;
    void displayFriends(const class User* allUsersHead) const; 

    
    User* nextUser;
};

#endif
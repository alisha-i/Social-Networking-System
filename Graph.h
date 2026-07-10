#ifndef GRAPH_H
#define GRAPH_H

#include "User.h"
#include <iostream>

class Graph {
private:
    User* usersHead;        
    int userCount;

public:
    Graph();

    void addUser(int id, const char* name, int age, const char* interests);
    void removeUser(int userID);
    User* findUser(int userID) const;
    int findUserIndex(int userID) const; 
    int getUserCount() const;

    void addFriendship(int user1ID, int user2ID, int weight);
    void removeFriendship(int user1ID, int user2ID);

    void displayAllUsers() const;
    void displayUserFriends(int userID) const;

    void recommendFriends(int userID);
    void findShortestPath(int user1ID, int user2ID);
    void detectCommunities();
    void matchByInterests(const char* interest);
    void rankUsersByActivity();

    User* getUserByIndex(int index) const;

    
    ~Graph();
};

#endif
#include "User.h"

User::User() {
    userID = 0;
    age = 0;
    activityScore = 0;
    onlineStatus = false;
    friendsHead = NULL;
    for (int i = 0; i < 50; i++) name[i] = '\0';
    for (int i = 0; i < 100; i++) interests[i] = '\0';
    nextUser = NULL;
}

User::User(int id, const char* n, int a, const char* inter) {
    userID = id;
    age = a;
    activityScore = 0;
    onlineStatus = true;
    friendsHead = NULL;
    nextUser = NULL;
    setName(n);
    setInterests(inter);
}

void User::setUserID(int id) { userID = id; }
void User::setName(const char* n) {
    int i = 0;
    while (i < 49 && n[i] != '\0') { name[i] = n[i]; i++; }
    name[i] = '\0';
}

void User::setAge(int a) { age = a; }
void User::setInterests(const char* inter) {
    int i = 0;
    while (i < 99 && inter[i] != '\0') { interests[i] = inter[i]; i++; }
    interests[i] = '\0';
}
void User::setActivityScore(int score) { activityScore = score; }
void User::setOnlineStatus(bool status) { onlineStatus = status; }

int User::getUserID() const { return userID; }
const char* User::getName() const { return name; }
int User::getAge() const { return age; }
const char* User::getInterests() const { return interests; }
int User::getActivityScore() const { return activityScore; }
bool User::getOnlineStatus() const { return onlineStatus; }
FriendNode* User::getFriendsHead() const { return friendsHead; }


void User::addFriend(int otherUserId, int weight) {
   
    FriendNode* tmp = friendsHead;
    while (tmp) {
        if (tmp->friendUserID == otherUserId)
            return; 
        tmp = tmp->next;
    }
    FriendNode* newNode = new FriendNode;
    newNode->friendUserID = otherUserId;
    newNode->weight = weight;
    newNode->next = friendsHead;
    friendsHead = newNode;
}

void User::removeFriend(int otherUserId) {
    FriendNode* prev = NULL;
    FriendNode* curr = friendsHead;
    while (curr) {
        if (curr->friendUserID == otherUserId) {
            if (prev) prev->next = curr->next;
            else friendsHead = curr->next;
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

int User::getFriendshipWeight(int otherUserId) const {
    FriendNode* curr = friendsHead;
    while (curr) {
        if (curr->friendUserID == otherUserId) return curr->weight;
        curr = curr->next;
    }
    return 0;
}

void User::displayUser() const {
    cout << "\n========== USER INFO ==========" << endl;
    cout << "User ID: " << userID << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Interests: " << interests << endl;
    cout << "Activity Score: " << activityScore << endl;
    cout << "Status: " << (onlineStatus ? "Online" : "Offline") << endl;
    cout << "==============================" << endl;
}

void User::displayFriends(const User* allUsersHead) const {
    cout << "\nFriends of " << name << ":" << endl;
    FriendNode* curr = friendsHead;
    bool hasFriends = false;
    while (curr) {
        
        const User* loop = allUsersHead;
        while (loop) {
            if (loop->userID == curr->friendUserID) {
                cout << "- " << loop->name << " (Strength: " << curr->weight << ")" << endl;
                hasFriends = true;
                break;
            }
            loop = loop->nextUser;
        }
        curr = curr->next;
    }
    if (!hasFriends) cout << "No friends yet!" << endl;
}
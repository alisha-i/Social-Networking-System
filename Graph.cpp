#include "Graph.h"
#include <cstring>


Graph::Graph() {
    usersHead = NULL;
    userCount = 0;
}

Graph::~Graph() {
    
    User* curr = usersHead;
    while (curr) {
        FriendNode* f = curr->getFriendsHead();
        while (f) {
            FriendNode* nxt = f->next;
            delete f;
            f = nxt;
        }
        User* nxt = curr->nextUser;
        delete curr;
        curr = nxt;
    }
}

void Graph::addUser(int id, const char* name, int age, const char* interests) {
    if (findUser(id)) {
        std::cout << "User already exists!" << std::endl;
        return;
    }

    User* newUser = new User(id, name, age, interests);
    newUser->nextUser = usersHead;
    usersHead = newUser;
    userCount++;
    std::cout << "User " << name << " added successfully!" << std::endl;
}

void Graph::removeUser(int userID) {
    User* prev = NULL;
    User* curr = usersHead;
    bool userFound = false;
    while (curr) {
        if (curr->getUserID() == userID) {
            User* temp = usersHead;
            while (temp) {
                temp->removeFriend(userID);
                temp = temp->nextUser;
            }
            FriendNode* fr = curr->getFriendsHead();
            while (fr) {
                FriendNode* next = fr->next;
                delete fr;
                fr = next;
            }
            if (prev) prev->nextUser = curr->nextUser;
            else usersHead = curr->nextUser;
            delete curr;
            userCount--;
            std::cout << "User removed successfully!" << std::endl;
            userFound = true;
            break;
        }
        prev = curr;
        curr = curr->nextUser;
    }
    if (!userFound)
        std::cout << "User not found!" << std::endl;
}

User* Graph::findUser(int userID) const {
    User* u = usersHead;
    while (u) {
        if (u->getUserID() == userID) return u;
        u = u->nextUser;
    }
    return NULL;
}

int Graph::findUserIndex(int userID) const {
    int idx = 0;
    User* curr = usersHead;
    while (curr) {
        if (curr->getUserID() == userID) return idx;
        curr = curr->nextUser;
        idx++;
    }
    return -1;
}

int Graph::getUserCount() const { return userCount; }

User* Graph::getUserByIndex(int index) const {
    int cnt = 0;
    User* curr = usersHead;
    while (curr) {
        if (cnt == index) return curr;
        curr = curr->nextUser;
        cnt++;
    }
    return NULL;
}

void Graph::addFriendship(int user1ID, int user2ID, int weight) {
    User* u1 = findUser(user1ID);
    User* u2 = findUser(user2ID);
    if (!u1 || !u2) {
        std::cout << "One or both users not found!" << std::endl;
        return;
    }
    if (user1ID == user2ID) {
        std::cout << "Cannot create friendship with same user!" << std::endl;
        return;
    }
    u1->addFriend(user2ID, weight);
    u2->addFriend(user1ID, weight);
    std::cout << "Friendship added with weight " << weight << "!" << std::endl;
}

void Graph::removeFriendship(int user1ID, int user2ID) {
    User* u1 = findUser(user1ID);
    User* u2 = findUser(user2ID);
    if (!u1 || !u2) {
        std::cout << "One or both users not found!" << std::endl;
        return;
    }
    u1->removeFriend(user2ID);
    u2->removeFriend(user1ID);
    std::cout << "Friendship removed!" << std::endl;
}

void Graph::displayAllUsers() const {
    if (!usersHead) {
        std::cout << "No users in the system!" << std::endl;
        return;
    }
    std::cout << "\n============ ALL USERS ============" << std::endl;
    User* curr = usersHead;
    while (curr) {
        curr->displayUser();
        curr = curr->nextUser;
    }
}

void Graph::displayUserFriends(int userID) const {
    User* user = findUser(userID);
    if (!user) {
        std::cout << "User not found!" << std::endl;
        return;
    }
    user->displayFriends(usersHead);
}


void Graph::recommendFriends(int userID) {
    User* seeker = findUser(userID);
    if (!seeker) {
        std::cout << "User not found!" << std::endl;
        return;
    }

    const int MAX_USERS = 100;
    User* recUsers[MAX_USERS];
    int scores[MAX_USERS];
    int recCount = 0;

    User* candidate = usersHead;
    while (candidate) {
        if (candidate->getUserID() == userID
            || seeker->getFriendshipWeight(candidate->getUserID()) > 0) {
            candidate = candidate->nextUser;
            continue;
        }

        int score = 0;
       
        FriendNode* s = seeker->getFriendsHead();
        while (s) {
            if (candidate->getFriendshipWeight(s->friendUserID) > 0)
                score += 5;
            s = s->next;
        }
       
        const char* a = seeker->getInterests();
        const char* b = candidate->getInterests();
        if (strstr(a, "Sports") && strstr(b, "Sports")) score += 10;
        if (strstr(a, "Music") && strstr(b, "Music")) score += 10;
        if (strstr(a, "Tech") && strstr(b, "Tech")) score += 10;
        if (strstr(a, "Gaming") && strstr(b, "Gaming")) score += 10;
        if (strstr(a, "Art") && strstr(b, "Art")) score += 10;
       
        score += candidate->getActivityScore() / 20;

        if (score > 0) {
            recUsers[recCount] = candidate;
            scores[recCount] = score;
            recCount++;
        }
        candidate = candidate->nextUser;
    }

    for (int i = 0; i < recCount - 1; i++) {
        for (int j = 0; j < recCount - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int tscore = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tscore;
                User* tu = recUsers[j];
                recUsers[j] = recUsers[j + 1];
                recUsers[j + 1] = tu;
            }
        }
    }

    std::cout << "\nFriend Recommendations for " << seeker->getName() << ":" << std::endl;
    if (recCount == 0) {
        std::cout << "No recommendations at this time!" << std::endl;
        return;
    }
    for (int i = 0; i < recCount && i < 5; i++) {
        std::cout << (i + 1) << ". " << recUsers[i]->getName()
                  << " (Score: " << scores[i] << ")" << std::endl;
    }
}

void Graph::findShortestPath(int user1ID, int user2ID) {
    User* userArr[100];
    int N = 0;
    User* curr = usersHead;
    while (curr && N < 100) {
        userArr[N++] = curr;
        curr = curr->nextUser;
    }

    int startIndex = -1, targetIndex = -1;
    for (int i = 0; i < N; i++) {
        if (userArr[i]->getUserID() == user1ID) startIndex = i;
        if (userArr[i]->getUserID() == user2ID) targetIndex = i;
    }
    if (startIndex == -1 || targetIndex == -1) {
        std::cout << "One or both users not found!" << std::endl;
        return;
    }
    if (startIndex == targetIndex) {
        std::cout << "Both users are same!\n";
        return;
    }

    int visited[100] = {0};
    int parent[100];
    for (int i = 0; i < 100; i++) parent[i] = -1;

    int queue[100], qfront = 0, qrear = 0;
    queue[qrear++] = startIndex;
    visited[startIndex] = 1;

    while (qfront < qrear) {
        int currIdx = queue[qfront++];
        FriendNode* f = userArr[currIdx]->getFriendsHead();
        while (f) {
            
            int nbrIdx = -1;
            for (int i = 0; i < N; i++) {
                if (userArr[i]->getUserID() == f->friendUserID) {
                    nbrIdx = i;
                    break;
                }
            }
            if (nbrIdx == -1) { f = f->next; continue; }
            if (!visited[nbrIdx]) {
                visited[nbrIdx] = 1;
                parent[nbrIdx] = currIdx;
                if (nbrIdx == targetIndex) {
                    
                    int path[100];
                    int pc = 0, t = nbrIdx;
                    while (t != -1) {
                        path[pc++] = t;
                        t = parent[t];
                    }
                    std::cout << "\nShortest path from " << userArr[startIndex]->getName()
                              << " to " << userArr[targetIndex]->getName() << ":" << std::endl;
                    for (int j = pc - 1; j >= 0; j--) {
                        std::cout << userArr[path[j]]->getName();
                        if (j > 0) std::cout << " -> ";
                    }
                    std::cout << "\nDistance: " << pc-1 << " hops" << std::endl;
                    return;
                }
                queue[qrear++] = nbrIdx;
            }
            f = f->next;
        }
    }
    std::cout << "No path exists between these users!" << std::endl;
}


void Graph::detectCommunities() {
    User* userArr[100];
    int N = 0;
    User* curr = usersHead;
    while (curr && N < 100) {
        userArr[N++] = curr;
        curr = curr->nextUser;
    }
    int visited[100] = {0};
    int communityNum = 0;
    std::cout << "\nCommunity Detection using DFS:\n";
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            communityNum++;
            std::cout << "\nCommunity " << communityNum << ": ";
            
            int stack[100], top = -1;
            stack[++top] = i;
            while (top >= 0) {
                int idx = stack[top--];
                if (!visited[idx]) {
                    visited[idx] = 1;
                    std::cout << userArr[idx]->getName() << " ";
                    FriendNode* f = userArr[idx]->getFriendsHead();
                    while (f) {
                        int nbrIdx = -1;
                        for (int j = 0; j < N; j++)
                            if (userArr[j]->getUserID() == f->friendUserID && !visited[j])
                                nbrIdx = j;
                        if (nbrIdx != -1)
                            stack[++top] = nbrIdx;
                        f = f->next;
                    }
                }
            }
            std::cout << std::endl;
        }
    }
}

void Graph::matchByInterests(const char* interest) {
    bool found = false;
    std::cout << "\nUsers interested in " << interest << ":\n";
    User* curr = usersHead;
    while (curr) {
        if (strstr(curr->getInterests(), interest)) {
            std::cout << "- " << curr->getName()
                << " (Activity Score: " << curr->getActivityScore() << ")" << std::endl;
            found = true;
        }
        curr = curr->nextUser;
    }
    if (!found) std::cout << "No users with this interest!" << std::endl;
}

void Graph::rankUsersByActivity() {
    int N = 0;
    User* arr[100];
    User* curr = usersHead;
    while (curr && N < 100) {
        arr[N++] = curr;
        curr = curr->nextUser;
    }
    
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (arr[j]->getActivityScore() < arr[j + 1]->getActivityScore()) {
                User* t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
    std::cout << "\nUsers Ranked by Activity Score:" << std::endl;
    for (int i = 0; i < N; i++)
        std::cout << (i + 1) << ". " << arr[i]->getName()
                  << " - Activity Score: " << arr[i]->getActivityScore() << std::endl;
}
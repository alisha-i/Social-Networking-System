#include "FeedSystem.h"

FeedSystem::FeedSystem() {
    feedHead = NULL;
    feedCount = 0;
    graphPtr = NULL;
    messagingPtr = NULL;
}

void FeedSystem::setReferences(Graph* g, MessagingSystem* m) {
    graphPtr = g;
    messagingPtr = m;
}

int FeedSystem::calculateRelevance(int userID, int postUserID) {
    if (!graphPtr) return 0;
    User* user = graphPtr->findUser(userID);
    User* poster = graphPtr->findUser(postUserID);
    if (!user || !poster) return 0;
    int weight = user->getFriendshipWeight(postUserID);
    if (weight > 0) return weight * 10;

    const char* a = user->getInterests();
    const char* b = poster->getInterests();
    int common = 0;
    if (strstr(a, "Sports") && strstr(b, "Sports")) common++;
    if (strstr(a, "Music") && strstr(b, "Music")) common++;
    if (strstr(a, "Tech") && strstr(b, "Tech")) common++;
    if (strstr(a, "Gaming") && strstr(b, "Gaming")) common++;
    if (strstr(a, "Art") && strstr(b, "Art")) common++;
    return common * 5;
}

void FeedSystem::clearFeed() {
    FeedItemNode* curr = feedHead;
    while (curr) {
        FeedItemNode* nex = curr->next;
        delete curr;
        curr = nex;
    }
    feedHead = NULL;
    feedCount = 0;
}

void FeedSystem::generatePersonalizedFeed(int userID) {
    clearFeed();
    if (!graphPtr || !messagingPtr) {
        cout << "System not initialized!" << endl;
        return;
    }
    User* seeker = graphPtr->findUser(userID);
    if (!seeker) {
        cout << "User not found!" << endl;
        return;
    }

    cout << "\nGenerating personalized feed..." << endl;
    
    int postCount = messagingPtr->getPostCount();
    for (int i = 0; i < postCount; i++) {
        const PostNode* post = messagingPtr->getPostByIndex(i);
        if (!post) continue;
        int relevance = calculateRelevance(userID, post->userID);
        if (relevance <= 0) continue;

        
        FeedItemNode* item = new FeedItemNode;
        item->userID = post->userID;
        int z = 0;
        while (z < 299 && post->content[z] != '\0') {
            item->content[z] = post->content[z];
            z++;
        }
        item->content[z] = '\0';
        item->likes = post->likes;
        item->timestamp = post->timestamp;
        item->relevance = relevance + post->likes;
        item->next = NULL;

       
        if (!feedHead || item->relevance > feedHead->relevance ||
            (item->relevance == feedHead->relevance && item->timestamp > feedHead->timestamp)) {
            item->next = feedHead;
            feedHead = item;
        } else {
            FeedItemNode* cur = feedHead;
            while (cur->next &&
                    (cur->next->relevance > item->relevance ||
                     (cur->next->relevance == item->relevance && cur->next->timestamp > item->timestamp))) {
                cur = cur->next;
            }
            item->next = cur->next;
            cur->next = item;
        }
        feedCount++;
    }

    if (!feedHead) cout << "No personalized feed available!" << endl;
}

void FeedSystem::displayPersonalizedFeed() const {
    if (!feedHead) {
        cout << "Feed is empty!" << endl;
        return;
    }
    cout << "\n========== PERSONALIZED FEED ==========" << endl;
    FeedItemNode* curr = feedHead;
    while (curr) {
        cout << "\nUser " << curr->userID << " posted:" << endl;
        cout << "Content: " << curr->content << endl;
        cout << "Likes: " << curr->likes << endl;
        cout << "Timestamp: " << curr->timestamp << endl;
        cout << "Relevance: " << curr->relevance << endl;
        curr = curr->next;
    }
    cout << "========================================" << endl;
}

void FeedSystem::displayTrendingFeed() const {
    if (!messagingPtr) {
        cout << "Messaging system not initialized!" << endl;
        return;
    }
    int postCount = messagingPtr->getPostCount();
    if (postCount == 0) {
        cout << "No posts available!" << endl;
        return;
    }

    struct IndexScore {
        const PostNode* post;
        int score;
    } items[100];

    int n = 0;
    for (int i = 0; i < postCount && n < 100; i++) {
        const PostNode* p = messagingPtr->getPostByIndex(i);
        if (!p) continue;
        items[n].post = p;
        items[n].score = p->likes * 10 + p->timestamp;
        n++;
    }


    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (items[j].score < items[j + 1].score) {
                IndexScore t = items[j]; items[j] = items[j + 1]; items[j + 1] = t;
            }

    cout << "\n========== TRENDING POSTS ==========" << endl;
    for (int i = 0; i < n && i < 10; i++) {
        const PostNode* p = items[i].post;
        cout << "\nUser " << p->userID << " posted:" << endl;
        cout << "Content: " << p->content << endl;
        cout << "Likes: " << p->likes << endl;
        cout << "Timestamp: " << p->timestamp << endl;
    }
    cout << "========================================" << endl;
}
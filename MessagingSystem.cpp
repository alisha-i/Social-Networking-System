#include "MessagingSystem.h"

MessagingSystem::MessagingSystem() {
    msgFront = NULL;
    msgRear = NULL;
    messageCount = 0;

    postsHead = NULL;
    postCount = 0;

    activityTop = NULL;
    activityCount = 0;
}

void MessagingSystem::sendMessage(int senderID, int receiverID, const char* content) {
    MessageNode* msg = new MessageNode;
    msg->senderID = senderID;
    msg->receiverID = receiverID;
    int i = 0;
    while (i < 199 && content[i] != '\0') {
        msg->content[i] = content[i];
        i++;
    }
    msg->content[i] = '\0';
    msg->timestamp = messageCount;
    msg->next = NULL;

    
    if (!msgFront) {
        msgFront = msgRear = msg;
    } else {
        msgRear->next = msg;
        msgRear = msg;
    }
    messageCount++;
    cout << "Message sent successfully!" << endl;
}

void MessagingSystem::displayMessages(int userID) const {
    cout << "\nMessages for User ID " << userID << ":" << endl;
    MessageNode* curr = msgFront;
    bool found = false;
    while (curr) {
        if (curr->receiverID == userID) {
            cout << "\nFrom User " << curr->senderID << ": " << curr->content << endl;
            cout << "Timestamp: " << curr->timestamp << endl;
            found = true;
        }
        curr = curr->next;
    }
    if (!found) cout << "No messages!" << endl;
}

void MessagingSystem::displayAllMessages() const {
    if (!msgFront) {
        cout << "No messages!" << endl;
        return;
    }
    cout << "\n========== ALL MESSAGES ==========" << endl;
    MessageNode* curr = msgFront;
    while (curr) {
        cout << "\nFrom: " << curr->senderID << " To: " << curr->receiverID << endl;
        cout << "Content: " << curr->content << endl;
        cout << "Timestamp: " << curr->timestamp << endl;
        curr = curr->next;
    }
    cout << "================================" << endl;
}

void MessagingSystem::addPost(int userID, const char* content) {
    PostNode* p = new PostNode;
    p->userID = userID;
    int i = 0;
    while (i < 299 && content[i] != '\0') {
        p->content[i] = content[i];
        i++;
    }
    p->content[i] = '\0';
    p->likes = 0;
    p->timestamp = postCount;
    p->next = postsHead;
    postsHead = p;
    postCount++;
    cout << "Post added successfully!" << endl;
}

void MessagingSystem::displayAllPosts() const {
    if (!postsHead) {
        cout << "No posts!" << endl;
        return;
    }
    cout << "\n========== ALL POSTS ==========" << endl;
    const PostNode* curr = postsHead;
    int idx = 0;
    while (curr) {
        cout << "\nUser " << curr->userID << " posted:" << endl;
        cout << "Content: " << curr->content << endl;
        cout << "Likes: " << curr->likes << endl;
        cout << "Timestamp: " << curr->timestamp << endl;
        cout << "---" << endl;
        curr = curr->next;
        idx++;
    }
    cout << "==============================" << endl;
}


void MessagingSystem::likePost(int postIndex) {
    int idx = 0;
    PostNode* curr = postsHead;
    while (curr && idx < postIndex) {
        curr = curr->next;
        idx++;
    }
    if (!curr) {
        cout << "Invalid post!" << endl;
        return;
    }
    curr->likes++;
    cout << "Post liked! Total likes: " << curr->likes << endl;
}


void MessagingSystem::logActivity(int userID, const char* actionType) {
    ActivityNode* node = new ActivityNode;
    node->userID = userID;
    int i = 0;
    while (i < 49 && actionType[i] != '\0') {
        node->actionType[i] = actionType[i];
        i++;
    }
    node->actionType[i] = '\0';
    node->timestamp = activityCount;
    node->next = activityTop;
    activityTop = node;
    activityCount++;
    cout << "Activity logged: " << actionType << endl;
}

void MessagingSystem::undoLastActivity() {
    if (!activityTop) {
        cout << "No activities to undo!" << endl;
        return;
    }
    cout << "Undoing: " << activityTop->actionType << endl;
    ActivityNode* tmp = activityTop;
    activityTop = activityTop->next;
    delete tmp;
    activityCount--;
    cout << "Activity undone!" << endl;
}

void MessagingSystem::displayActivityHistory() const {
    if (!activityTop) {
        cout << "No activities!" << endl;
        return;
    }
    cout << "\n========== ACTIVITY HISTORY ==========" << endl;
    const ActivityNode* curr = activityTop;
    while (curr) {
        cout << "User " << curr->userID << " performed: "
             << curr->actionType << endl;
        curr = curr->next;
    }
    cout << "======================================" << endl;
}

int MessagingSystem::getMessageCount() const { return messageCount; }
int MessagingSystem::getPostCount() const { return postCount; }

const PostNode* MessagingSystem::getPostByIndex(int index) const {
    int idx = 0;
    const PostNode* curr = postsHead;
    while (curr && idx < index) {
        curr = curr->next;
        idx++;
    }
    return curr;
}
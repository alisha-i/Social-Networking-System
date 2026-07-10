#include <iostream>
#include <ctime>
#include <cstdlib>
#include "User.h"
#include "Graph.h"
#include "MessagingSystem.h"
#include "FeedSystem.h"
using namespace std;

void displayMainMenu() {
    cout << "\n======================================" << endl;
    cout << "  ADVANCED SOCIAL NETWORK SYSTEM" << endl;
    cout << "======================================" << endl;
    cout << "1. Add User" << endl;
    cout << "2. Remove User" << endl;
    cout << "3. Display All Users" << endl;
    cout << "4. Add Friendship" << endl;
    cout << "5. Remove Friendship" << endl;
    cout << "6. Display User Friends" << endl;
    cout << "7. Recommend Friends" << endl;
    cout << "8. Find Shortest Path" << endl;
    cout << "9. Send Message" << endl;
    cout << "10. View Messages" << endl;
    cout << "11. Create Post" << endl;
    cout << "12. View All Posts" << endl;
    cout << "13. Like Post" << endl;
    cout << "14. Log Activity" << endl;
    cout << "15. Undo Last Activity" << endl;
    cout << "16. View Activity History" << endl;
    cout << "17. Detect Communities" << endl;
    cout << "18. Match by Interests" << endl;
    cout << "19. Rank Users by Activity" << endl;
    cout << "20. View Personalized Feed" << endl;
    cout << "21. View Trending Posts" << endl;
    cout << "0. Exit" << endl;
    cout << "======================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    srand((unsigned)time(0));
    Graph socialNetwork;
    MessagingSystem messaging;
    FeedSystem feedSystem;
    feedSystem.setReferences(&socialNetwork, &messaging);

    socialNetwork.addUser(1, "Alisha", 25, "Sports Music Tech");
    socialNetwork.addUser(2, "Badar", 28, "Tech Music");
    socialNetwork.addUser(3, "Musfirah", 30, "Sports Gaming");
    socialNetwork.addUser(4, "Dani", 24, "Music Art");
    socialNetwork.addUser(5, "Ale", 26, "Tech Gaming");
    socialNetwork.addUser(6, "Fifa", 29, "Sports Art");

    socialNetwork.addFriendship(1, 2, 5);
    socialNetwork.addFriendship(1, 3, 4);
    socialNetwork.addFriendship(2, 4, 3);
    socialNetwork.addFriendship(3, 5, 6);
    socialNetwork.addFriendship(4, 6, 4);
    socialNetwork.addFriendship(5, 6, 5);
    socialNetwork.addFriendship(1, 4, 2);

    for (int i = 0; i < socialNetwork.getUserCount(); i++) {
        User* user = socialNetwork.getUserByIndex(i);
        if (user != NULL) {
            user->setActivityScore((rand() % 90) + 10);
        }
    }

    int choice;
    while (true) {
        displayMainMenu();
        cin >> choice;
        cin.ignore();

        if (choice == 0) {
            cout << "Thank you for using Social Network System!" << endl;
            break;
        }

        switch (choice) {
        case 1: {
            int id, age;
            char name[50], interests[100];
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Name: ";
            cin.getline(name, sizeof(name));
            cout << "Enter Age: ";
            cin >> age;
            cin.ignore();
            cout << "Enter Interests (space-separated): ";
            cin.getline(interests, sizeof(interests));
            socialNetwork.addUser(id, name, age, interests);
            break;
        }
        case 2: {
            int id;
            cout << "Enter User ID to remove: ";
            cin >> id;
            cin.ignore();
            socialNetwork.removeUser(id);
            break;
        }
        case 3:
            socialNetwork.displayAllUsers();
            break;
        case 4: {
            int user1, user2, weight;
            cout << "Enter User 1 ID: ";
            cin >> user1;
            cout << "Enter User 2 ID: ";
            cin >> user2;
            cout << "Enter Friendship Weight (1-10): ";
            cin >> weight;
            cin.ignore();
            socialNetwork.addFriendship(user1, user2, weight);
            break;
        }
        case 5: {
            int user1, user2;
            cout << "Enter User 1 ID: ";
            cin >> user1;
            cout << "Enter User 2 ID: ";
            cin >> user2;
            cin.ignore();
            socialNetwork.removeFriendship(user1, user2);
            break;
        }
        case 6: {
            int id;
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            socialNetwork.displayUserFriends(id);
            break;
        }
        case 7: {
            int id;
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            socialNetwork.recommendFriends(id);
            break;
        }
        case 8: {
            int user1, user2;
            cout << "Enter User 1 ID: ";
            cin >> user1;
            cout << "Enter User 2 ID: ";
            cin >> user2;
            cin.ignore();
            socialNetwork.findShortestPath(user1, user2);
            break;
        }
        case 9: {
            int sender, receiver;
            char message[200];
            cout << "Enter Sender ID: ";
            cin >> sender;
            cout << "Enter Receiver ID: ";
            cin >> receiver;
            cin.ignore();
            cout << "Enter Message: ";
            cin.getline(message, sizeof(message));
            messaging.sendMessage(sender, receiver, message);
            break;
        }
        case 10: {
            int id;
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            messaging.displayMessages(id);
            break;
        }
        case 11: {
            int id;
            char content[300];
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Post Content: ";
            cin.getline(content, sizeof(content));
            messaging.addPost(id, content);
            break;
        }
        case 12:
            messaging.displayAllPosts();
            break;
        case 13: {
            int postIndex;
            cout << "Enter Post Index (0-based): ";
            cin >> postIndex;
            cin.ignore();
            messaging.likePost(postIndex);
            break;
        }
        case 14: {
            int id;
            char action[50];
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Action Type (Liked/Commented/Posted): ";
            cin.getline(action, sizeof(action));
            messaging.logActivity(id, action);
            break;
        }
        case 15:
            messaging.undoLastActivity();
            break;
        case 16:
            messaging.displayActivityHistory();
            break;
        case 17:
            socialNetwork.detectCommunities();
            break;
        case 18: {
            char interest[50];
            cout << "Enter Interest to Search: ";
            cin.getline(interest, sizeof(interest));
            socialNetwork.matchByInterests(interest);
            break;
        }
        case 19:
            socialNetwork.rankUsersByActivity();
            break;
        case 20: {
            int id;
            cout << "Enter User ID: ";
            cin >> id;
            cin.ignore();
            feedSystem.generatePersonalizedFeed(id);
            feedSystem.displayPersonalizedFeed();
            break;
        }
        case 21:
            feedSystem.displayTrendingFeed();
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    }
    return 0;
}
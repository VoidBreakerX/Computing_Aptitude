#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

struct Question {
    string question;
    string options[4];
    int correctAnswer;
};

struct Player {
    string name;
    int score;
};

bool comparePlayers(Player a, Player b) {
    return a.score > b.score;
}

int loadQuestions(Question q[], int maxQuestions) {
    ifstream file("questions.txt");
    if (!file) {
        cout << "Error: Could not open questions file!" << endl;
        return 0;
    }

    int i = 0;
    while (i < maxQuestions && getline(file, q[i].question)) {
        for (int j = 0; j < 4; j++) {
            getline(file, q[i].options[j]);
        }
        file >> q[i].correctAnswer;
        file.ignore(); // skip newline
        i++;
    }
    file.close();
    return i;
}

void playQuiz() {
    Question q[50];
    int totalQuestions = loadQuestions(q, 50);
    if (totalQuestions == 0) {
        cout << "No questions loaded. Exiting quiz." << endl;
        return;
    }

    string name;
    cout << "Enter your name: ";
    cin >> name;
    cout << "\nWelcome, " << name << "! Let's start the quiz!\n\n";

    srand(time(0)); // for randomness

    // Create a random index array
    vector<int> indices;
    for (int i = 0; i < totalQuestions; i++)
        indices.push_back(i);
    random_shuffle(indices.begin(), indices.end());

    int numQuestions = (totalQuestions < 5) ? totalQuestions : 5;
    int score = 0;

    for (int i = 0; i < numQuestions; i++) {
        int idx = indices[i];
        cout << "Q" << i + 1 << ": " << q[idx].question << endl;
        for (int j = 0; j < 4; j++) {
            cout << j + 1 << ". " << q[idx].options[j] << endl;
        }

        int ans;
        cout << "Enter your answer (1-4): ";
        cin >> ans;

        if (ans == q[idx].correctAnswer) {
            cout << "Correct Answer!\n\n";
            score += 10;
        } else {
            cout << "Wrong Answer! Correct option was: " << q[idx].correctAnswer << "\n\n";
        }
    }

    cout << "Your final score: " << score << " / " << numQuestions * 10 << endl;

    // Save score
    ofstream file("leaderboard.txt", ios::app);
    if (file) {
        file << name << " " << score << endl;
        file.close();
        cout << "\nYour score has been saved to the leaderboard.\n";
    } else {
        cout << "Error saving to leaderboard.\n";
    }
}

void viewLeaderboard() {
    ifstream file("leaderboard.txt");
    if (!file) {
        cout << "No leaderboard data found.\n";
        return;
    }

    vector<Player> players;
    Player temp;
    while (file >> temp.name >> temp.score) {
        players.push_back(temp);
    }
    file.close();

    sort(players.begin(), players.end(), comparePlayers);

    cout << "\n===== LEADERBOARD =====\n";
    cout << left << setw(15) << "Name" << setw(10) << "Score" << endl;
    cout << "-----------------------------\n";

    for (size_t i = 0; i < players.size(); i++) {
        cout << left << setw(15) << players[i].name << setw(10) << players[i].score << endl;
    }
    cout << "-----------------------------\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== QUIZ GAME MENU =====\n";
        cout << "1. Play Quiz\n";
        cout << "2. View Leaderboard\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            playQuiz();
            break;
        case 2:
            viewLeaderboard();
            break;
        case 3:
            cout << "Exiting game. Thank you for playing!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 3);

    return 0;
}


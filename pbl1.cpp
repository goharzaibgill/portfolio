#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <string>
#include <vector>
#include <limits>
#include <chrono>
#include <thread>

using namespace std;
using namespace chrono;

const int width = 10;
const int height = 5;
const int maxLives = 3;
const int timeLimit = 5; 

int playerX = width / 2, playerY = height - 1;
int zombieX, zombieY;
int score = 0, highScore = 0;
int lives = maxLives;

vector<string> words = {"ATTACK", "SHOOT", "FIRE", "BLAST", "HIT"};
vector<string> weapons = {"PISTOL", "SHOTGUN", "RIFLE", "SNIPER", "BOW"};
string targetWord, currentWeapon;

void setup() {
    srand(time(0));
    zombieX = rand() % width;
    zombieY = 0;
    targetWord = words[rand() % words.size()];
    currentWeapon = weapons[rand() % weapons.size()];
}

void draw() {
    system("cls");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == playerY && j == playerX)
                cout << "P"; 
            else if (i == zombieY && j == zombieX)
                cout << "Z"; 
            else
                cout << ".";
        }
        cout << endl;
    }
    cout << "Score: " << score << "  High Score: " << highScore << "  Lives: " << lives << endl;
    cout << "Current Weapon: " << currentWeapon << endl;
    cout << "Type the word: " << targetWord << " to shoot the zombie! (You have " << timeLimit << " seconds)\n";
}

void input() {
    string userInput;
    auto startTime = steady_clock::now();
    
    cout << "Enter Command: ";
    while (true) {
        if (cin.peek() != '\n') {
            cin >> userInput;
            break;
        }
        auto currentTime = steady_clock::now();
        duration<double> elapsedTime = currentTime - startTime;
        if (elapsedTime.count() >= timeLimit) {
            cout << "\nTime's up! You lost a life.\n";
            lives--;
            if (lives == 0) {
                cout << "Game Over! Final Score: " << score << endl;
                exit(0);
            }
            return;
        }
        this_thread::sleep_for(milliseconds(100)); 
    }
    
    for (char &c : userInput) {
        c = toupper(c);
    }
    
    if (userInput == targetWord) {
        cout << "Zombie Hit with " << currentWeapon << "!\n";
        score++;
        if (score > highScore) highScore = score;
        zombieX = rand() % width;
        zombieY = 0;
        targetWord = words[rand() % words.size()];
        currentWeapon = weapons[rand() % weapons.size()];
    } else {
        cout << "Missed!\n";
        lives--;
        if (lives == 0) {
            cout << "Game Over! Final Score: " << score << endl;
            exit(0);
        }
    }
}

int main() {
    setup();
    while (true) {
        draw();
        input();
    }
    return 0;
}

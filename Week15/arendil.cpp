#include <iostream> // standard input and output streams (cin, cout, endl)
#include <vector> // dynamic array container (vector)
#include <string> // string class and string operations
#include <queue> // queue container adapter
#include <deque> // double-ended queue container (deque)
#include <algorithm> // standard algorithms such as max
#include <limits> // numeric_limits for clearing input buffers
#include <unordered_map> // hash table container (unordered_map)
#include <functional> // function objects and wrappers
#include <cctype> // character classification and case conversion (isspace, tolower, toupper)

using namespace std;

/*
Arendil is a wood elf who woke up lost deep in an unfamilar forect.
Step 1: he gathers enough food
Step 2: steps in a hollow tree and falls through its floor, ends up in a teavern
Cutscene time, teavern keep tells him about the Dark Lord, offers a map home
Step 3: Arendil travels to Kahlbohr, where guards imprison him in a dungeon, has to 
solve a puzzle to escape (the og was maximum capacity i believe)
Instead, we'll make it a simple caesar cipher puzzle, where the cell number is shifted by 3
Step 4: Arendil joins Aelith, Drisk, and Luthien to defeat the shadow monster left behind by the Dark Lord
(fun action part, simplified to pokemon style turn-based combat)
Step 5: Rewarded with elemental powers (we create a menu and store them as objects)
Step 6: Arendil crosses a guarded bridge (easier this time, we just have to match
figures to the correct elemental power 6 times or something)
Step 7: Arendil skips the shadow elves and goes home, it's very easy, barely an inconvenience, 
and the Dark Lord yet persists. The end. 
(tldr - link but he didn't defeat Ganondorf and just lived life)
*/

// enums for menus and options
enum class Element {
    Fire,
    Water,
    Earth,
    Air
};

// enum class ForageOpt {
//     Carrons = 1,
//     Apponts = 2,
//     Fruitberries = 3
// };

enum class CombatMove {
    Strike = 1,
    HeavyShot = 2
};

enum class GameMenuOptions {
    CheckStatus = 1,
    ViewSatchel = 2,
    ViewInventory = 3,
    ViewQuestLog = 4,
    ExitGame = 5
};


// status + objects
struct Character {
    string name;
    int health;
    int maxHealth;
    int attackPower;
    int defensePower;
    bool isEnemy = false;
};

struct Item {
    string name;
    string type; // e.g., "food", "weapon", "potion"
    int effectValue; // e.g., hunger points, health points, attack boost
};

struct ElementalPower {
    string name;
    Element element;
    string elementTag; // "fire", "water", "earth", "air"
    string description;
};

struct GameState {
    int hunger = 0;
    int health = 100;
    vector<char> satchel;
    vector<Item> inventory;
    vector<string> questLog;
    deque<string> recentEvents;
    vector<ElementalPower> unlockedPowers;
    bool hasMap = false;
};

// helper functions

// prints a horizontal divider line to separate sections in the console
void printDivider() {
    cout << "\n========================================\n";
}

// discards remaining characters on the current input line up to the newline
void clearInputLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// displays a prompt and waits until the user presses Enter
void waitForEnter(const string& prompt = "Press Enter to continue.") {
    cout << "\n" << prompt;
    string dummy;
    getline(cin, dummy);
}

// prints ASCII art representing fire
void printFire() {
    cout << "~^~" << endl;
}

// prints ASCII art representing water
void printWater() {
    cout << "~v~" << endl;
}

// prints ASCII art representing earth
void printEarth() {
    cout << "~#~" << endl;
}

// prints ASCII art representing air
void printAir() {
    cout << "~*~" << endl;
}

// dispatches to the matching ASCII art function for the given element
void printElementArt(Element element) {
    switch (element) {
        case Element::Fire:
            printFire();
            break;
        case Element::Water:
            printWater();
            break;
        case Element::Earth:
            printEarth();
            break;
        case Element::Air:
            printAir();
            break;
    }
}

// formats and prints a line of spoken dialogue for a character
void characterDialogue(const string& characterName, const string& dialogue) {
    cout << characterName << ": \"" << dialogue << "\"\n";
}

// reads and validates an integer from standard input, clearing the rest of the line
int readInt() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input. Please enter an integer: ";
        cin.clear();
        clearInputLine();
    }
    clearInputLine();
    return value;
}

string readLineTrimmedLower() {
    string s;
    getline(cin, s);
    while (!s.empty() && isspace(static_cast<unsigned char>(s.front()))) {
        s.erase(s.begin());
    }
    while (!s.empty() && isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
    for (char& c : s) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
} // this is a helper function to read a line of input, trim whitespace, and convert to lowercase

void recordEvent(GameState& game, const string& note) {
    if (game.recentEvents.size() >= 5) {
        game.recentEvents.pop_front();
    }
    game.recentEvents.push_back(note);
} // this is a helper function to record an event in the game state, keeping only the last 5 events

void showStatus(const GameState& game) {
    cout << "\n[Health: " << game.health << " | Hunger: " << game.hunger
         << " | Satchel: " << game.satchel.size() << " chars"
         << " | Inventory: " << game.inventory.size() << " items"
         << " | Map: " << (game.hasMap ? "Yes" : "No") << "]\n";
} // this is a helper function to show the current status of the game state, including health, hunger, satchel size, inventory size, and whether the player has a map

void addToSatchel(GameState& game, char item) {
    game.satchel.push_back(item);
    cout << "Added '" << item << "' to the satchel.\n";
} // this is a helper function to add an item to the satchel in the game state and print a message indicating the item was added

void addItem(GameState& game, const Item& item) {
    game.inventory.push_back(item);
    game.hunger += item.effectValue;
    cout << "Picked up " << item.name << " (+" << item.effectValue << " hunger satisfied).\n";
} // this is a helper function to add an item to the inventory in the game state, increase hunger by the item's effect value, and print a message indicating the item was picked up

// GAME MENU

// displays the checkpoint game menu and returns the player's chosen option
int showMenu() {
    cout << "\n--- Game Menu ---\n";
    cout << "1. Check Status\n";
    cout << "2. View Satchel\n";
    cout << "3. View Inventory\n";
    cout << "4. View Quest Log\n";
    cout << "5. Continue Adventure\n";
    cout << "6. Exit Game\n";
    cout << "Choose an option: ";
    return readInt();
}

// runs the interactive checkpoint menu loop until the player continues or exits
void runCheckpointMenu(GameState& game) {
    bool running = true;
    while (running) {
        switch (showMenu()) {
            case 1:
                showStatus(game);
                break;
            case 2: {
                cout << "\nSatchel contents: ";
                if (game.satchel.empty()) {
                    cout << "(empty)\n";
                } else {
                    for (char c : game.satchel) {
                        cout << "[" << c << "] ";
                    }
                    cout << "\n";
                }
                break;
            }
            case 3: {
                cout << "\nInventory:\n";
                if (game.inventory.empty()) {
                    cout << "  (empty)\n";
                } else {
                    for (const Item& it : game.inventory) {
                        cout << "  - " << it.name << " (" << it.type << ", +" << it.effectValue << ")\n";
                    }
                }
                break;
            }
            case 4: {
                cout << "\nQuest Log:\n";
                for (const string& q : game.questLog) {
                    cout << "  * " << q << "\n";
                }
                break;
            }
            case 5:
                running = false;
                break;
            case 6:
                cout << "\nExiting Arendil's Adventure. Farewell!\n";
                exit(0);
            default:
                cout << "Pick an option from 1 to 6.\n";
                break;
        }
    }
}

// shifts alphabetic characters in text by shift positions (wrapping around A-Z and a-z)
string caesarShift(const string& text, int shift) {
    string out = text;
    for (char& c : out) {
        if (c >= 'A' && c <= 'Z') {
            int pos = ((c - 'A' + shift) % 26 + 26) % 26;
            c = static_cast<char>('A' + pos);
        } else if (c >= 'a' && c <= 'z') {
            int pos = ((c - 'a' + shift) % 26 + 26) % 26;
            c = static_cast<char>('a' + pos);
        }
    }
    return out;
}

void printExposition(const string& text) {
    size_t start = 0;
    size_t end = text.find('.');
    while (end != string::npos) {
        cout << text.substr(start, end - start + 1) << endl;
        start = end + 1;
        end = text.find('.', start);
    }
    if (start < text.length()) {
        cout << text.substr(start) << endl;
    }
    waitForEnter();
} // this is a helper function to print exposition text and wait for the player to press Enter before continuing
// it takes a paragraph and splits it by the periods, printing each sentence on a new line for better readability

// Helpers finally done, now story

// CHAPTER 1: The Forest and the Forage

// runs Chapter 1 where Arendil wakes in the forest and forages to reach 30 hunger
void chapterOne(GameState& game) {
    printDivider();
    cout << "CHAPTER 1: The Forest and the Forage\n";
    game.questLog.push_back("Step 1: Forage for food in the forest to satisfy hunger.");
    printExposition("Arendil was just like any child of Waanor. He'd weave baskets of grass with his mother or climb the tallest trees in the forests around the village. Sometimes, he'd help his father forage, or help his grandmother care for their ancient family tree. Yet, now he woke up somewhere deep in an unfamiliar forest. Worse yet, last he remembered, he was sound asleep in bed.");

    printExposition("The first thing Arendil thinks to do is find food. He knows a lot about the food of the forests and is confident he can forage for them. Once he collects enough food to fill 30 hunger points, he can recuperate enough energy to continue.");

    const int targetHunger = 30;
    while (game.hunger < targetHunger) {
        cout << "\nHunger satisfied: " << game.hunger << "/" << targetHunger << "\n";
        cout << "Where does Arendil forage?\n";
        cout << "1. Carrons (1 HP)   2. Apponts (2 HP)   3. Fruitberries (3 HP)\n";
        cout << "Choose an option (1-3): ";
        int choice = readInt();
        switch (choice) {
            case 1:
                game.hunger += 1;
                break;
            case 2:
                game.hunger += 2;
                break;
            case 3:
                game.hunger += 3;
                break;
            default:
                cout << "Invalid choice. Please select a valid option.\n";
                break;
        }
    }

    cout << "Arendil has satisfied his hunger and is ready to continue his journey!\n";

    waitForEnter();

    recordEvent(game, "Foraged enough food to satisfy hunger");
}

// runs Chapter 2 where Arendil speaks with the Tavern Keep and receives a map
void chapterTwo(GameState& game) {
    printDivider();
    cout << "CHAPTER 2: The Hollow Tree and the Tavern\n";
    game.questLog.push_back("Step 2: Survive the hollow tree and hear the Tavern Keep.");
    printExposition("The teavern keep pulls Arendil aside and asks him where he's from. News of an elf from Waanor rattles the entire tea-house. They tell him of a dark lord sending the creatures of the world into hiding, and of a prophecy that a child of Waanor will find himself in a quest to quell the evil lord. Arendil wonders why he'd never heard of such a prophecy before, but then again, he'd never heard of the dark lord. Waanor liked to keep to itself. He says he needs to get home, and the teavern keep instead proposes a quest in exchange for showing him home.");

    game.hasMap = true;
    cout << "Arendil has received a map from the Tavern Keep!\n";

    waitForEnter();

    recordEvent(game, "Received a map from the Tavern Keep");
}

// runs Chapter 3 where Arendil solves a Caesar cipher lock to escape the Kahlbohr dungeon cell
void chapterThree(GameState& game) {
    printDivider();
    cout << "CHAPTER 3: The Kahlbohr Dungeon\n";
    game.questLog.push_back("Step 3: Escape the Kahlbohr cell using the Caesar cipher.");
    printExposition("In Kahlbohr, jumpy town guards lock Arendil inside a stone cell. Carved beside the lock: \"The best of worlds come in threes.\"");

    string plainTag = "ELM";
    string cipherTag = caesarShift(plainTag, 3); // "HOP"
    cout << "Cell tag on the lock: " << cipherTag << "\n";
    cout << "Shift '" << cipherTag << "' backward by 3 letters to unlock the cell: ";

    while (true) {
        string ans = readLineTrimmedLower();
        string upperAns = ans;
        for (char& ch : upperAns) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (upperAns == plainTag) {
            cout << "The iron bolt slides open. Arendil slips out of the cell!\n";
            recordEvent(game, "Solved Kahlbohr cell cipher");
            break;
        }
        cout << "Nothing clicks. Try shifting '" << cipherTag << "' backward by 3: ";
    }
}

// runs Chapter 4 where Arendil and his allies fight the Shadow Monster in turn-based combat
void chapterFour(GameState& game) {
    printDivider();
    cout << "CHAPTER 4: Allies & The Shadow Monster\n";
    game.questLog.push_back("Step 4: Defeat the Shadow Monster with Aelith, Drisk, and Luthien.");
    printExposition("Arendil is taken into a great cavern, where all of the city's magic minerals, which they were once famed for in the trading business, are set into the stone walls to act as a barrier to contain the beast. It looks to him through shadows, hissing through his blood red fangs. It clearly wasn't an intelligent creature, yet strong it was.Arendil knew, and suspected the King knew as well, that this monster wasn't someone he could defeat alone. He wasn't alone, though. Thaladir introduced him to a group of elves, all from different towns and cities, weilding different powers. Many of them had solved the King's puzzles in a variety of ways. One slithered out by breaking the ground beneath the door. Another melted the door, somehow, using his fire abilities. The last had commanded the plants to pull it out with their roots.");
    cout << "Aelith, Drisk, and Luthien rally beside Arendil against a Shadow Monster left by the Dark Lord!\n\n";

    vector<Character> party = {
        {"Arendil", game.health, 100, 14, 4, false},
        {"Aelith",  85, 85, 15, 3, false},
        {"Drisk",  110, 110, 13, 6, false},
        {"Luthien", 90, 90, 14, 4, false},
        {"Shadow Monster", 150, 150, 16, 2, true}
    };
    const int bossIdx = 4;

    characterDialogue("Aelith", "Arendil, you have help!");

    characterDialogue("Drisk", "We will fight together!");

    characterDialogue("Luthien", "Let's defeat this shadow monster!");

    // ok, so I'm lazy
    int nextTarget = 0;
    while (party[bossIdx].health > 0) {
        for (int i = 0; i < 4; ++i) {
            if (party[i].health <= 0) continue;
            if (i == 0) {
                cout << "Arendil's turn! Choose a move:\n";
                cout << "1. Strike (normal attack)\n";
                cout << "2. Heavy Shot (stronger attack, less accurate)\n";
                int moveChoice = readInt();
                if (moveChoice == 1) {
                    party[bossIdx].health -= max(1, party[i].attackPower - party[bossIdx].defensePower);
                    cout << "Arendil hits Shadow Monster for " << max(1, party[i].attackPower - party[bossIdx].defensePower) << " damage!\n";
                } else if (moveChoice == 2) {
                    party[bossIdx].health -= max(1, (party[i].attackPower + 6) - party[bossIdx].defensePower);
                    cout << "Arendil hits Shadow Monster for " << max(1, (party[i].attackPower + 6) - party[bossIdx].defensePower) << " damage!\n";
                } else {
                    cout << "Invalid move. Defaulting to Strike.\n";
                }
            } else {
                int dealt = max(1, party[i].attackPower - party[bossIdx].defensePower);
                party[bossIdx].health -= dealt;
                cout << party[i].name << " hits Shadow Monster for " << dealt << " damage!\n";
            }
        }

        if (party[bossIdx].health <= 0) break;

        cout << "The Shadow Monster attacks!\n";
        // i want to pick which party member randomly, but instead, we'll have a function 
        int targetIdx = nextTarget % 4; // simple round-robin for now
        nextTarget++;
        int taken = max(1, party[bossIdx].attackPower - party[targetIdx].defensePower);
        party[targetIdx].health -= taken;
        cout << "The Shadow Monster hits " << party[targetIdx].name << " for " << taken << " damage!\n";

        for (int i = 0; i < 4; ++i) {
            if (party[i].health <= 0) {
                cout << party[i].name << " has fallen!\n";
            }
        }
    }
    cout << "Arendil, Aelith, Drisk, and Luthien defeat the Shadow Monster!\n";
    recordEvent(game, "Defeated Shadow Monster with allies");
}

// and now I'm lazy so the rest will be implemented whenever. If you want, fork this repo and add your own chapters. You can submit a github pull request and I'll merge it in. If you want to add your own chapters, please follow the same structure as above, and make sure to update the GameState struct if you need to store any additional information.

// entry point that initializes the game state and runs the available chapters and menus
int main() {
    GameState game;
    chapterOne(game);
    runCheckpointMenu(game);
    chapterTwo(game);
    runCheckpointMenu(game);
    chapterThree(game);
    runCheckpointMenu(game);
    chapterFour(game);
    // Add more chapters as wanted
    cout << "Congratulations! You've completed the adventure!\n";
    return 0;
}
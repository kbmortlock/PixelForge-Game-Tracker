#include <iostream>
#include <string>
#include <vector>


class Game {
    public:
    int id;
    std::string title;
    std::string platform;
    std::string completionStatus;

};

void displayMenu() {

    std::cout << "============================\n";
    std::cout << "  PIXELFORGE GAME TRACKER\n";
    std::cout << "============================\n";

    std::cout << "1. Add a New Game\n";
    std::cout << "2. View All Games\n";
    std::cout << "3. Search for a Game\n";
    std::cout << "4. Update a Game\n";
    std::cout << "5. Remove a Game\n";
    std::cout << "6. Exit\n";

}

void pauseForEnter() {
    std::string pause;
    std::cout << "\nPress Enter to continue...";
    std::getline(std::cin, pause);
    std::cout << '\n';

}

std::string selectStatus() {

    std::string statusChoice;

    std::cout << "\nSelect Completion Status: \n";
    std::cout << "1. Not Started \n";
    std::cout << "2. Playing \n";
    std::cout << "3. Completed \n";

    std::cout << "Enter Choice: ";
    std::getline(std::cin, statusChoice);

    // Keep asking until a valid choice is enterd
    while (statusChoice != "1" && statusChoice != "2" && statusChoice != "3") {
        std::cout << "Invalid Status. Please Try Again. \n";
        std::cout << "Enter Choice: ";
        std::getline(std::cin, statusChoice);
    }

    if (statusChoice == "1") {
        return "Not Started";
    }
    else if (statusChoice == "2"){
        return "Playing";
    }
    else {
        return "Completed";
    }
}

bool isBlank(std::string text) {

    for (char letter : text) {
        
        if (letter != ' '){
        return false;
        }
    }
    return true;
}  

void addGame(std::vector<Game>& games, int& nextId) {

    Game newGame;

    newGame.id = nextId;
    nextId++;

    std::cout << "\n--- Add a New Game --- \n";

    // Enter the Game Details

    std::cout << "Enter Game Title: ";
    std::getline(std::cin, newGame.title);

    while (isBlank(newGame.title)) {
        std::cout << "Game Title Cannot Be Empty. \n";
        std::cout << "Please Enter a Game Title: ";
        std::getline(std::cin, newGame.title);
    }

    std::cout << "Enter Platform: ";
    std::getline(std::cin, newGame.platform);

    while (isBlank(newGame.platform)) {
    std::cout << "Platform Cannot Be Empty. \n";
    std::cout << "Please Enter the Platform: ";
    std::getline(std::cin, newGame.platform);

    }

    newGame.completionStatus = selectStatus();


    games.push_back(newGame); // Add the game to the collection

    std::cout << "\n Game Successfully Added!\n";
    std::cout << "Game ID: " << newGame.id << "\n";
}

void viewGames(const std::vector<Game>& games) {

    if (games.empty()) {
        std::cout << "Your game collection is empty.\n";
    }
    else {
        for (const Game& game : games) {
            std::cout << "\nGame ID: " << game.id << "\n";
            std::cout << "Game: " << game.title << "\n";
            std::cout << "Platform: " << game.platform << "\n";
            std::cout << "Status: " << game.completionStatus << "\n";
        }
    }
}

void searchGame(const std::vector<Game>& games) {

    std::string searchTitle;
    bool found = false;

    std::cout << "\n--- Search For a Game ---\n";

    // Enter the games title
    std::cout << "Enter Game Title: ";
    std::getline(std::cin, searchTitle);

    //Check the games in collection
    for (const Game& game : games) {

        if (game.title == searchTitle) {

            std::cout << "\n Game Found!\n";
            std::cout << "Game ID: " << game.id << "\n";
            std::cout << "Game: " << game.title << "\n";
            std::cout << "Platform: " << game.platform << "\n";
            std::cout << "Status: " << game.completionStatus << "\n";

            found = true;
        }
    }

    if (found == false) {
        std::cout << "\n Game Not Found.\n";
    }
}

void updateGame(std::vector<Game>& games) {

    std::string gameId;
    bool found = false;

    std::cout << "\n--- Update a Game ---\n";

    //Ask for the game ID
    std::cout << "Enter Game ID: ";
    std::getline(std::cin, gameId);

    // Search for the game in the collection

    for (Game& game : games) {

        if (std::to_string(game.id) == gameId) {

            found = true;

            std::cout << "\n Game: " << game.title << "\n";
            std::cout << "Current Status: " << game.completionStatus << "\n";

            game.completionStatus = selectStatus ();

            std::cout << "Game Successfully Updated!\n";
            std::cout << "New Status: " << game.completionStatus << "\n";

            break;

        }
    }

    if (found == false) {
        std::cout << "\nGame Not Found \n";
    }
}

void removeGame(std::vector<Game>& games) {

    std::string gameId;
    int position = -1;

    std::cout << "\n--- Remove a Game --- \n";

    // Ask for the game ID

    std::cout << "Enter Game ID: ";
    std::getline(std::cin, gameId);

    // Search for the game

    for (int i = 0; i < games.size(); i++) {

        if (std::to_string(games[i].id) == gameId){
        position = i;
        break;
    }
}
        if (position == -1) {
            std::cout << "\nGame Not Found. \n";
        }
        else {

        std::cout << "\nGame Found: " << games[position].title << "\n";
        

        std::string confirmChoice;

        // Ask the user to confirm deletion

        std::cout << "\nRemove this game?\n";
        std::cout << "1. Yes\n";
        std::cout << "2. No\n";
        std::cout << "Enter Choice: ";
        std::getline(std::cin, confirmChoice);

        while (confirmChoice != "1" && confirmChoice != "2") {
            std::cout << "Please Choose 1 or 2: ";
            std::getline(std::cin, confirmChoice);
        }

        if (confirmChoice == "1") {
            games.erase(games.begin() + position);
            std::cout << "\nGame Successfully Removed!\n";
        }
        else {
            std::cout << "Game Was Not Removed.\n";
        }
 }
}

int main() {

std::vector<Game> games;
int nextId = 1;


std::string choice = "0";

    while (choice != "6") { // Keep displaying the menu until the user chooses Exit

        displayMenu();

        std::cout << '\n' << "Please Select an Option: " << '\n';
        std::getline(std::cin, choice);

        if (choice == "1") {
            addGame(games, nextId);
            pauseForEnter();
        }
        else if (choice == "2") {
            viewGames(games);
            pauseForEnter();
        }
        else if (choice == "3") {
            searchGame(games);
            pauseForEnter();
        }
        else if (choice == "4") {
            updateGame(games);
            pauseForEnter();
        }
        else if (choice == "5") {
            removeGame(games);
            pauseForEnter();
        }
        else if (choice == "6") {
            std::cout << "Goodbye!\n";
        }
        else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}
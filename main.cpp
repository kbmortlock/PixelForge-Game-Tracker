#include <iostream>
#include <string>
#include <vector>

// Stores the information for each game in the collection
class Game {
    public:
    int id;
    std::string title;
    std::string platform;
    std::string completionStatus;

};
// Displays a Menu showing the options a user can select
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
// Gives the user time to read the result of what has been selected before returning back to the menu loop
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

    // Keeps asking until the user enters one of the available options
    while (statusChoice != "1" && statusChoice != "2" && statusChoice != "3") {
        std::cout << "Invalid Status. Please Try Again. \n";
        std::cout << "Enter Choice: ";
        std::getline(std::cin, statusChoice);
    }
    // Returns the selected status so it can be stored within the game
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
// Checks each character to see if anything other than a space was entered
bool isBlank(std::string text) {

    for (char letter : text) {
        
        if (letter != ' '){
        return false;
        }
    }
    // if no other characters were found then the input is blank
    return true;
}  

void addGame(std::vector<Game>& games, int& nextId) {

    Game newGame;

    // Use nextId instead of the vector size to prevent duplicate IDs
    // when games have been removed from the collection
    newGame.id = nextId;
    nextId++;

    std::cout << "\n--- Add a New Game --- \n";

    // Enter the Game Details

    std::cout << "Enter Game Title: ";
    std::getline(std::cin, newGame.title);

    // Do not allow the user to leave the title empty or enter just spaces
    while (isBlank(newGame.title)) {
        std::cout << "Game Title Cannot Be Empty. \n";
        std::cout << "Please Enter a Game Title: ";
        std::getline(std::cin, newGame.title);
    }

    std::cout << "Enter Platform: ";
    std::getline(std::cin, newGame.platform);

    // Again do not allow the user to leave the platfrom empty or enter just spaces
    while (isBlank(newGame.platform)) {
    std::cout << "Platform Cannot Be Empty. \n";
    std::cout << "Please Enter the Platform: ";
    std::getline(std::cin, newGame.platform);

    }

    newGame.completionStatus = selectStatus();

    // Store the new game in the collection after the details have been entered
    games.push_back(newGame);

    std::cout << "\n Game Successfully Added!\n";
    std::cout << "Game ID: " << newGame.id << "\n";
}

void viewGames(const std::vector<Game>& games) {

    // Display a message if no games have been added
    if (games.empty()) {
        std::cout << "Your game collection is empty.\n";
    }
    else {
        // Goes through the vector and displays the details of each game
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

    

    // Compare the entered title with each game that is stored in the vector
    // The title must match ie it is case senstivie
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

    // Only display this message if no matching title was found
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

    // Search for the ID entered by the user

    for (Game& game : games) {


        // Convert the ID to a string so that it can be compared
        // with the input collected using getline
        if (std::to_string(game.id) == gameId) {

            found = true;

            std::cout << "\n Game: " << game.title << "\n";
            std::cout << "Current Status: " << game.completionStatus << "\n";

            // Only the completion status can be changed
            game.completionStatus = selectStatus ();

            std::cout << "Game Successfully Updated!\n";
            std::cout << "New Status: " << game.completionStatus << "\n";

            // Stop searching once the correct game has been updated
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

    // Find the position of the game in the vector using its ID

    for (int i = 0; i < games.size(); i++) {

        if (std::to_string(games[i].id) == gameId){
        position = i;
        break;
    }
}
        // A position of -1 means that game was not found
        if (position == -1) {
            std::cout << "\nGame Not Found. \n";
        }
        else {

        std::cout << "\nGame Found: " << games[position].title << "\n";
        

        std::string confirmChoice;

        // Ask the user for confirmation so the user does not accidentally remove a game

        std::cout << "\nRemove this game?\n";
        std::cout << "1. Yes\n";
        std::cout << "2. No\n";
        std::cout << "Enter Choice: ";
        std::getline(std::cin, confirmChoice);

            // Only accept Yes or No before continuing 
        while (confirmChoice != "1" && confirmChoice != "2") {
            std::cout << "Please Choose 1 or 2: ";
            std::getline(std::cin, confirmChoice);
        }

        if (confirmChoice == "1") {
            // remove the game at the position found in the vector
            games.erase(games.begin() + position);
            std::cout << "\nGame Successfully Removed!\n";
        }
        else {
            std::cout << "Game Was Not Removed.\n";
        }
 }
}

int main() {

// Store the games while the program is running
std::vector<Game> games;

// Keep track of the next available ID, starting at 1
int nextId = 1;


std::string choice = "0";

    // Continues displaying the menu until the user selects Exit
    while (choice != "6") { 

        displayMenu();

        std::cout << '\n' << "Please Select an Option: " << '\n';
        std::getline(std::cin, choice);

        // Calls the function that matches the option selected by the user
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
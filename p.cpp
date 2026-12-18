#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>

using namespace std;
namespace fs = std::filesystem;

void listFiles() {
    cout << "\n--- FILE LIST ---\n";

    for (const auto& entry : fs::directory_iterator(".")) {
        cout << entry.path().filename().string() << endl;
    }
}

void createFile() {
    string name;

    cout << "Enter filename: ";
    cin >> name;

    ofstream file(name);

    if (file.is_open()) {
        cout << "File created successfully!\n";
        file.close();
    } else {
        cout << "Failed to create file.\n";
    }
}

void readFile() {
    string name, line;

    cout << "Enter filename: ";
    cin >> name;

    ifstream file(name);

    if (!file.is_open()) {
        cout << "File not found!\n";
        return;
    }

    cout << "\n--- FILE CONTENT ---\n";

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

void renameFile() {
    string oldName, newName;

    cout << "Old filename: ";
    cin >> oldName;

    cout << "New filename: ";
    cin >> newName;

    try {
        fs::rename(oldName, newName);
        cout << "File renamed successfully!\n";
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void deleteFile() {
    string name;

    cout << "Enter filename to delete: ";
    cin >> name;

    try {
        if (fs::remove(name)) {
            cout << "File deleted successfully!\n";
        } else {
            cout << "File not found!\n";
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << endl;
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n============================\n";
        cout << "       C++ FILE MANAGER\n";
        cout << "============================\n";

        cout << "1. List Files\n";
        cout << "2. Create File\n";
        cout << "3. Read File\n";
        cout << "4. Rename File\n";
        cout << "5. Delete File\n";
        cout << "0. Exit\n";

        cout << "\nChoose option: ";
        cin >> choice;

        switch (choice) {
            case 1: listFiles(); break;
            case 2: createFile(); break;
            case 3: readFile(); break;
            case 4: renameFile(); break;
            case 5: deleteFile(); break;
            case 0:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option!\n";
        }
    }

    return 0;
}

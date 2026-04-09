#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <sstream>
#include <algorithm>

using namespace std;

// ================= LOGGER =================
class Logger {
public:
    static void log(const string& message) {
        cout << "[LOG] " << getTime() << " - " << message << endl;
    }

    static void error(const string& message) {
        cout << "[ERROR] " << getTime() << " - " << message << endl;
    }

private:
    static string getTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string timeStr(dt);
        timeStr.pop_back();
        return timeStr;
    }
};

// ================= UTILITIES =================
namespace Utils {

    int add(int a, int b) {
        return a + b;
    }

    string toUpper(string str) {
        transform(str.begin(), str.end(), str.begin(), ::toupper);
        return str;
    }

    bool isNumber(const string& str) {
        return !str.empty() && all_of(str.begin(), str.end(), ::isdigit);
    }
}

// ================= FILE MANAGER =================
class FileManager {
public:
    static void writeFile(const string& filename, const string& content) {
        ofstream file(filename);
        if (file.is_open()) {
            file << content;
            file.close();
            Logger::log("File written successfully.");
        } else {
            Logger::error("Unable to open file.");
        }
    }

    static string readFile(const string& filename) {
        ifstream file(filename);
        stringstream buffer;

        if (file.is_open()) {
            buffer << file.rdbuf();
            file.close();
            Logger::log("File read successfully.");
        } else {
            Logger::error("Unable to open file.");
        }

        return buffer.str();
    }
};

// ================= COMMAND HANDLER =================
class CommandHandler {
public:
    void start() {
        Logger::log("CppCore CLI Started");

        while (true) {
            cout << "\n===== MENU =====\n";
            cout << "1. Add Numbers\n";
            cout << "2. Convert to Uppercase\n";
            cout << "3. Write to File\n";
            cout << "4. Read from File\n";
            cout << "5. Exit\n";
            cout << "Choose option: ";

            int choice;
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    handleAddition();
                    break;
                case 2:
                    handleUppercase();
                    break;
                case 3:
                    handleWriteFile();
                    break;
                case 4:
                    handleReadFile();
                    break;
                case 5:
                    Logger::log("Exiting program...");
                    return;
                default:
                    Logger::error("Invalid choice!");
            }
        }
    }

private:
    void handleAddition() {
        int a, b;
        cout << "Enter two numbers: ";
        cin >> a >> b;
        cout << "Result: " << Utils::add(a, b) << endl;
    }

    void handleUppercase() {
        string input;
        cout << "Enter string: ";
        getline(cin, input);
        cout << "Uppercase: " << Utils::toUpper(input) << endl;
    }

    void handleWriteFile() {
        string filename, content;
        cout << "Enter filename: ";
        getline(cin, filename);

        cout << "Enter content: ";
        getline(cin, content);

        FileManager::writeFile(filename, content);
    }

    void handleReadFile() {
        string filename;
        cout << "Enter filename: ";
        getline(cin, filename);

        string content = FileManager::readFile(filename);
        cout << "Content:\n" << content << endl;
    }
};

// ================= MAIN =================
int main() {
    CommandHandler app;
    app.start();
    return 0;
}

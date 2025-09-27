#include <iostream>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;

class TextEditor {
private:
    stack<string> textStack;
    stack<string> undoStack;

public:
    void displayText() {
        if (textStack.empty()) {
            cout << "[Editor is empty]\n";
            return;
        }

        cout << "\nCurrent Text (Top to Bottom):\n";
        stack<string> temp = textStack;
        while (!temp.empty()) {
            cout << temp.top() << endl;
            temp.pop();
        }
    }

    void insertText(const string& text) {
        undoStack.push("insert:" + (textStack.empty() ? "" : textStack.top()));
        textStack.push(text);
        cout << "Inserted: " << text << endl;
        displayText();
    }

    void deleteText() {
        if (textStack.empty()) {
            cout << "Nothing to delete.\n";
            return;
        }
        undoStack.push("delete:" + textStack.top());
        cout << "Deleted: " << textStack.top() << endl;
        textStack.pop();
        displayText();
    }

    void undo() {
        if (undoStack.empty()) {
            cout << "Nothing to undo.\n";
            return;
        }

        string action = undoStack.top();
        undoStack.pop();

        if (action.substr(0, 7) == "insert:") {
            if (!textStack.empty()) textStack.pop();
        } else if (action.substr(0, 7) == "delete:") {
            string restoredText = action.substr(7);
            textStack.push(restoredText);
        }
        cout << "Undo performed.\n";
        displayText();
    }

    void searchText(const string& query) {
        stack<string> temp = textStack;
        bool found = false;
        while (!temp.empty()) {
            if (temp.top().find(query) != string::npos) {
                cout << "Text found: " << temp.top() << endl;
                found = true;
                break;
            }
            temp.pop();
        }
        if (!found) cout << "Text not found: " << query << endl;
    }

    void convertToUpperCase() {
        stack<string> temp, converted;
        temp = textStack;

        while (!temp.empty()) {
            string txt = temp.top();
            for (char &c : txt) c = toupper(c);
            converted.push(txt);
            temp.pop();
        }

        textStack = converted;
        cout << "Converted all text to UPPERCASE.\n";
        displayText();
    }
};

int main() {
    TextEditor editor;
    int choice;
    string input;

    do {
        cout << "\nText Editor Menu:\n";
        cout << "1. Insert Text\n";
        cout << "2. Delete Last Inserted Text\n";
        cout << "3. Undo\n";
        cout << "4. Search Text\n";
        cout << "5. Convert All Text to Uppercase\n";
        cout << "6. Display Text\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter text: ";
                getline(cin, input);
                editor.insertText(input);
                break;
            case 2:
                editor.deleteText();
                break;
            case 3:
                editor.undo();
                break;
            case 4:
                cout << "Enter search query: ";
                getline(cin, input);
                editor.searchText(input);
                break;
            case 5:
                editor.convertToUpperCase();
                break;
            case 6:
                editor.displayText();
                break;
            case 7:
                cout << "Exiting editor...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}

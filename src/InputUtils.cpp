#include "InputUtils.h"
#include <iostream>
#include <cctype>
using namespace std;

// Reads a valid integer from standard input, re-prompting on invalid text.
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "  [!] Invalid number. Please try again.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Reads a trimmed non-empty line from standard input.
string readLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start != string::npos) {
            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
        cout << "  [!] Input cannot be empty. Please try again.\n";
    }
}

// Reads a valid 24-hour time string in "HH:MM" format.
string readTime(const string& prompt) {
    while (true) {
        string t = readLine(prompt);
        if (t.length() == 5 && t[2] == ':' &&
            isdigit(t[0]) && isdigit(t[1]) && isdigit(t[3]) && isdigit(t[4])) {
            int hh = (t[0] - '0') * 10 + (t[1] - '0');
            int mm = (t[3] - '0') * 10 + (t[4] - '0');
            if (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
                return t;
            }
        }
        cout << "  [!] Invalid time format. Use HH:MM (00:00 to 23:59).\n";
    }
}

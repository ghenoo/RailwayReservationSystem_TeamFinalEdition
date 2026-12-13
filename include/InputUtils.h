#pragma once
// ===== InputUtils : Safe console input helpers (no STL containers) =====
#include <string>
using namespace std;

int readInt(const string& prompt);
string readLine(const string& prompt);
string readTime(const string& prompt);

#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iomanip> 
#include <iostream>
#include <ctime>
#include <string>

using namespace std;

class MainScreen {
public:
    static void Mainscreen(string Title) {
        time_t t = time(nullptr);
        char buffer[26];
        ctime_s(buffer, sizeof(buffer), &t);

        cout << "==============================================================================================\n";
        cout << "| " << left << setw(40) << "TUNISIAN VIRTUAL BANK";
        cout << right << setw(53) << buffer;
        cout << "==============================================================================================\n";

        if (!Title.empty()) {
            cout << "\t\t\t\t" << Title << "\n";
            cout << "==============================================================================================\n";
        }
        cout << left << setw(40) << "| Project Released By: Idris" << right << setw(55) << "|\n";
        cout << "==============================================================================================\n";
    }
};
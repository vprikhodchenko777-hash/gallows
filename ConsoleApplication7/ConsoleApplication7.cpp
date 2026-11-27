#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
using namespace std;

string encrypt(string word) {
    for (char& c : word) {
        c = static_cast<char>(static_cast<unsigned char>(c) ^ 7u);
    }
    return word;
}

bool isValidWord(const string& w) {
    if (w.empty()) return false;
    for (char c : w) {
        if (c < 'a' || c > 'z') return false;
    }
    return true;
}

void clearScreen() {
    cout << "\033[2J\033[H";
}

void draw(int errors) {
    cout << "  +-----+\n";
    cout << "  |     |\n";
    cout << "  |     " << (errors >= 1 ? 'O' : ' ') << '\n';
    cout << "  |    "
        << (errors >= 3 ? '/' : ' ')
        << (errors >= 2 ? '|' : ' ')
        << (errors >= 4 ? '\\' : ' ') << '\n';
    cout << "  |    "
        << (errors >= 5 ? '/' : ' ') << " "
        << (errors >= 6 ? '\\' : ' ') << '\n';
    cout << "__|________\n";
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    srand(static_cast<unsigned>(time(nullptr)));

    ifstream in("words.txt");
    if (!in) {
        ofstream out("words.txt");
        for (const string& w : { "dragon", "monster", "castle",
            "knight", "computer", "wizard" }) {
            out << encrypt(w) << '\n';
        }
        out.close();
        in.clear();
        in.open("words.txt");
    }

    vector<string> words;
    string w;
    while (getline(in, w)) {
        if (!w.empty() && w.back() == '\r') w.pop_back();
        string dec = encrypt(w);
        if (isValidWord(dec)) words.push_back(dec);
    }

    if (words.empty()) {
        cout << "Ошибка загрузки слов!\n";
        return 1;
    }

    string word = words[rand() % words.size()];
    string hidden(word.size(), '_');
    string letters, input, msg;

    int errors = 0, attempts = 0;
    time_t start = time(nullptr);

    while (errors < 6 && hidden != word) {
        clearScreen();

        cout << "===== ВИСЕЛИЦА =====\n\n";
        draw(errors);

        cout << "\nСлово: ";
        for (char ch : hidden) cout << ch << ' ';

        cout << "\nОсталось ошибок: " << 6 - errors;
        cout << "\nВаши буквы: " << letters;

        if (!msg.empty()) cout << "\n\n>> " << msg;
        msg.clear();

        cout << "\n\nВведите английскую букву: ";

        if (!(cin >> input)) return 0;

        if (input.size() != 1) {
            msg = "Введите ровно одну букву!";
            continue;
        }

        char c = input[0];
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';

        if (c < 'a' || c > 'z') {
            msg = "Нужна английская буква (a-z)!";
            continue;
        }
        if (letters.find(c) != string::npos) {
            msg = "Эта буква уже была!";
            continue;
        }

        letters += c;
        attempts++;

        if (word.find(c) == string::npos) {
            errors++;
            msg = string("Буквы '") + c + "' в слове нет.";
        }
        else {
            for (size_t i = 0; i < word.size(); i++) {
                if (word[i] == c) hidden[i] = c;
            }
            msg = string("Есть такая буква: '") + c + "'!";
        }
    }

    clearScreen();
    draw(errors);

    cout << (hidden == word ? "\nПОБЕДА!\n" : "\nПОРАЖЕНИЕ!\n");

    cout << "\n===== СТАТИСТИКА =====\n";
    cout << "Время: " << static_cast<int>(difftime(time(nullptr), start)) << " с\n";
    cout << "Попытки: " << attempts << '\n';
    cout << "Ошибки: " << errors << '\n';
    cout << "Загаданное слово: " << word << '\n';
    cout << "Буквы игрока: " << letters << '\n';

    return 0;
}
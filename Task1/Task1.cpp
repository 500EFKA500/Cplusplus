#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <clocale>
using namespace std;

int Random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

string choice() {
    cout << "1 - начать игру, 2 - посмотреть баланс, 0 - уйти домой\n";
    cout << "Ваш ход: ";

    string action;
    if (cin >> action) {
        return action;
    }
    return "0";
}

int main() {
    setlocale(LC_ALL, "ru-Ru.utf-8");
    srand(static_cast<unsigned int>(time(nullptr)));
    int gold = 0;

    while (true) {
        string action = choice();

        if (action == "0") {
            cout << "Вы ушли от ворот\n";
            return 0;
        }
        else if (action == "1") {
            const int secret = Random(1, 100);

            for (int attempt = 1; attempt <= 7; attempt++) {
                cout << "\nУгадай число от 1 до 100, попыток осталось: " << 8 - attempt << ". Введите число: ";

                int guess;
                if (!(cin >> guess)) {
                    return 0;
                }
                if (guess < 1 || guess > 100) {
                    cout << "Введите число от 1 до 100\n";
                    --attempt;
                    continue;
                }
                if (guess == secret) {
                    int reward = (7 - attempt) * 10;
                    gold += reward;
                    cout << "Ура, ты выиграл! Получено золота: " << reward << "\n";
                    break;
                }
                else if (guess < secret) {
                    cout << "Секретное число больше\n";
                } else if (guess > secret) {
                    cout << "Секретное число меньше\n";
                } else {
                    cout << "Введите целое число от 1 до 100\n";
                    --attempt;
                    continue;
                }

                if (attempt == 7) {
                    cout << "Попытки закончились. Секретное число: " << secret << "\n";
                }
            }
        }
        else if (action == "2") {
            cout << "Баланс: " << gold << " золота\n";
        }
        else {
            cout << "Неверная команда\n";
        }
    }

    return 0;
}

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <clocale>
using namespace std;

int HealthAfterHit(int currentHp, int damage) {
    const int remainingHp = currentHp - damage;
    if (remainingHp < 0) {
        return 0;
    }
    return remainingHp;
}

int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void printStat(string entity, int maxHp, int hp, int maxMana, int mana, int potions) {
    cout << entity << "\nHP: " << hp << "/" << maxHp << "\n";
    if (maxMana > 0) {
        cout << "Mana: " << mana << "/" << maxMana << "\n";
        cout << "Зелья: " << potions << "\n";
    }
}

string choice() {
    cout << "1 - ударить, 2 - выпить зелье, 3 - блок, 4 - коричневый выстрел, 0 - уйти домой\n";
    cout << "Ваш ход: ";

    string action;
    if (cin >> action) {
        return action;
    }
    return "0";
}

int hitGuard(int guardHP, int damage) {
    guardHP = HealthAfterHit(guardHP, damage);
    cout << "Вы нанесли " << damage << " урона\n";
    cout << "HP стражника: " << guardHP << "\n";
    return guardHP;
}

int drinkPotion(int heroHP, int maxHeroHP, int potionHealing, int potions) {
    if (potions == 0) {
        cout << "Зелья кончились\n";
        return heroHP;
    }
    if (heroHP == maxHeroHP) {
        cout << "Здоровье уже полное\n";
        return heroHP;
    }

    heroHP += potionHealing;
    if (heroHP > maxHeroHP) {
        heroHP = maxHeroHP;
    }
    cout << "Вы выпили зелье. HP: " << heroHP << "/" << maxHeroHP << "\n";
    return heroHP;
}

int guardTurn(int heroHP, int maxHeroHP, int guardDamage, bool heroIsBlocking) {
    if (heroIsBlocking) {
        if (randomInt(0, 1) == 1) {
            cout << "Вы блокировали удар стража\n";
            return heroHP;
        }
        cout << "Блок не сработал. ";
    }

    heroHP = HealthAfterHit(heroHP, guardDamage);
    cout << "Страж ударил. Осталось HP: " << heroHP << "/" << maxHeroHP << "\n";
    return heroHP;
}

int main() {
    setlocale(LC_ALL, "ru-Ru.utf-8");
    srand(static_cast<unsigned int>(time(nullptr)));

    const int maxHeroHP = 100;
    const int maxHeroMana = 100;
    const int swordDamage = 10;
    const int guardDamage = 11;
    const int potionHealing = 20;
    const int shotMana = 15;

    int heroHP = maxHeroHP;
    int heroMana = maxHeroMana;
    int guardHP = 100;
    int potions = 2;

    for (int strike = 1; strike <= 3; strike++) {
        cout << "Удар гонга: " << strike << "\n";
    }

    while (heroHP > 0 && guardHP > 0) {
        printStat("Герой", maxHeroHP, heroHP, maxHeroMana, heroMana, potions);
        string action = choice();
        bool heroIsBlocking = false;

        if (action == "0") {
            cout << "Вы ушли от ворот\n";
            return 0;
        }
        else if (action == "1") {
            guardHP = hitGuard(guardHP, swordDamage);
        }
        else if (action == "2") {
            int healedHP = drinkPotion(heroHP, maxHeroHP, potionHealing, potions);
            if (healedHP == heroHP) {
                continue;
            }
            heroHP = healedHP;
            --potions;
        }
        else if (action == "3") {
            heroIsBlocking = true;
        }
        else if (action == "4") {
            if (heroMana < shotMana) {
                cout << "Мало маны: " << heroMana << "/" << shotMana << "\n";
                continue;
            }
            heroMana -= shotMana;
            cout << "Вы сделали коричневый выстрел\n";
            guardHP = hitGuard(guardHP, randomInt(5, 15));
        }
        else {
            cout << "Неверная команда\n";
            continue;
        }

        if (guardHP > 0) {
            heroHP = guardTurn(heroHP, maxHeroHP, guardDamage, heroIsBlocking);
        }
    }

    if (guardHP == 0) {
        cout << "Победа, вы прошли через охранника пятёрочки\n";
    }
    else {
        cout << "Поражение: вы протрезвели, в магазин вас не пустили\n";
    }
    return 0;
}
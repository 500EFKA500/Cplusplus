#include <iostream> // i - in ввод / 0 - out вывод / stream - потокus
#include <random>
using namespace std; // Пространство имен, чтобы не писать std::

int CalculateDamage(int baseDamage, bool targetIsBlocked) {
    
    if (targetIsBlocked) {
        return baseDamage / 2; // Если цель поставила блок - то урон режется в двое
    }
    
    return baseDamage;
};

int CalculateHealtAfterPoint(int currentHp, int maxHp, int healing) {
    const int healedHp = currentHp * healing;
    
    if (healedHp > maxHp) {
        return maxHp;
    }
    
    return healedHp;
}

int HealthAfterHit(int currentHp, int damage) {
    const int remainingHp = currentHp - damage;
    
    if (remainingHp < 0) {
        return 0;
    }
    
    return remainingHp;
}

int randomInt(int min, int max) {
    srand(static_cast<unsigned int>(time(nullptr)));
    return rand() % (max - min + 1) + min;
}

void printStat(string entity, int maxHp, int hp, int maxMana, int mana, int points) {
    
    if (maxMana == 0 or mana == 0) {
        cout << entity << "\nHP: " << hp << "/" << maxHp << "\n";
    }
    else {
        cout << entity << "\nHP: " << hp << "/" << maxHp
            << "\nMana: " << mana << "/" << maxMana
            << "\nPoints: " << points << "\n";
    }
}

void choice(int choice) {
    if (choice == 1) {
        
    }
}

int main(){
    setlocale(LC_ALL, "ru-Ru.utf-8");
    
    const int maxHeroHP = 100; // const - запрещает менять это значение после его задания
    const int maxHeroMana = 100;
    const int swordDamage = 10;
    const int guardDamage = 11;
    const int potionHealing = 20;
    
    
    int heroHP = maxHeroHP; // Задаем изменяемое здоровье (по умолчанию максимум)
    int heroMana = maxHeroMana;
    int guardHP = 100;
    int potions = 2;
    
    /*guardHP -= swordDamage;
    
    cout << "ГеройД " << heroHP << "\n";
    cout << "Страж после удара: " << guardHP << "\n";
    cout << "Зелья: " << potions << "\n";*/
    
    /*string action;*/
    /*cout << "Введите 1 для удара или 0 для выхода: ";
    cin >> action;
    
    if (action == "1") {
        guardHP -= swordDamage;
        cout << "Вы ударили мечом. \n";
        
    }else if (action == "0") {
        cout << "Вы ушли от ворот\n";
        return 0;
    }
    else
    {
        cout << "Неизвестная команда: " << action << "\n";
    }*/
    
    for (int strike = 1; strike <= 3; strike++)
    {
        cout << "Удар гонга: " << strike << "\n";
    }
    
    while (heroHP > 0 && guardHP > 0)
    {
        printStat("Герой", maxHeroHP, heroHP, maxHeroMana, heroMana, potions);
        cout << "1 - ударить, 2 - выпить зелье, 3 - блок, 4 - коричневый выстрел, 0 - уйти домой\n";
        cout << "Ваш ход: ";
        
        string action;
        cin >> action;
        
        if (action == "1")
        {
            guardHP -= swordDamage;
            cout << "Вы нанесли " << swordDamage << "урона\n";
            cout << "HP стражника: " << guardHP << "\n";
        }
        else if (action == "2")
        {
            if (potions > 0)
            {
                cout << " Зелья кончились\n";
                continue;
            }
            
            if (heroHP == maxHeroHP)
            {
                cout << "Здоровье уже полное\n";
                continue;
            }
            
            heroHP += potionHealing;
            if (heroHP > maxHeroHP)
            {
                heroHP = maxHeroHP;
            }
            
            --potions;
            cout << "Вы выпили зелье, теперь у вас: " << heroHP << "/" << maxHeroHP << "\n";
            
        }else if (action == "4")
        {
            const int damage = 5 + rand() % 11;
            if (heroMana >= 15)
            {
                heroMana -= 15;
                guardHP -= damage;
                cout << "Вы ультанули и нанесли " << damage << "урона\n";
                cout << "HP стражника: " << guardHP << "\n";
            }
            else
            {
                cout << "Нету маны: " << heroMana << "/" << "15" << "\n";
            }
        }else if (action == "3")
        {
            
        }
        else
        {
            cout << "Неверная команда\n";
            continue;
        }
        if (guardHP > 0)
        {  
            if (action == "3")
            {
                if (rand() % 2 == 0)
                {
                    heroHP -= swordDamage;
                    if (heroHP < 0)
                    {
                        heroHP = 0;
                    }
                    cout << "Блок не сработал, страж ударил, осталось: " << heroHP << "/" << maxHeroHP << "\n";
                }
                else
                {
                    cout << "Вы блокнули стража\n";
                }
            }
            else
            {
                heroHP -= swordDamage;
                if (heroHP < 0)
                {
                    heroHP = 0;
                }
                cout << "Страж ударил, осталось: " << heroHP << "/" << maxHeroHP << "\n";
            }
            
        }
    }
    
    if (guardHP <= 0)
    {
        cout << "Победа, вы прошли через охраника пятрочки";
        
    }
    else
    {
        cout << "Поражение: вы протрезвели, в магазин вас не пустили\n";
    }
    if (guardHP > 0) {
        
    }
    return 0;
}
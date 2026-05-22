// Передача параметров функций
using namespace std;
#include <iostream>
#include <ostream>
#include <string>

void FalseTakeDamage(int hp, int damage)
{
    hp = hp - damage;
}
// Здесь hp копируется
// Если вызвать
// То playerHp останется 100

// Передача по ссылке
void TakeDamage(int& hp, int damage)
{
    hp = hp - damage;
    if (hp < 0) {
        hp = 0;
    }
}
// int& hp ознаает:
// hp - это ссылка на оригинальнную переменную

struct  CharacterStats
{
    string name;
    int hp;
    int maxHp;
    int damage;
};

// Передава по const-ссылке
// Подходит когда обьекты передаются большими, но функции не должная их менять
void PringPlayer(const CharacterStats& stats)
{
    cout << stats.name << endl;
    cout << stats.hp << " / " << stats.maxHp << endl;
    cout << stats.damage << endl;
}
// const - запрещает менять обьект
// & - позволяет не копировать объект

// Передача через указатель
// Указатель похож на ссылку, но он может быть пустым(nullptr)
// null ptr - Pointer(указатель)
void Heal(int* hp, int amount);
// Функция принимает адрес переменной hp

void HealByPointer(int* hp, int amount, int maxHp)
{
    if (hp == nullptr){// Проверяет не пустой ли указатель (найден ли адрес)
        return;
    }
    
    *hp = *hp + amount; // Разыменовение указателя (меняем оригинальное значение)
    
    if (*hp > maxHp){
        *hp = maxHp;
    }
}

int CalculateDamage(int baseDamage, float multiplier, int armor)
{
    int damage = baseDamage * multiplier - armor;
    if (damage < 0) damage = 0;
    return static_cast <int> (damage);
}

int main()
{
    // CharacterStats oleg{"Oleg", 80, 100, 20};
    // PringPlayer(oleg);
    //
    // int playerHp = 50;
    // int maxHp = 100;
    //
    // HealByPointer(&playerHp, maxHp, maxHp); // Передаем адрес playerHp через оператор &
    //
    // cout << "Player hp: " << playerHp << endl;
    
    // &playerHp - это адресс переменной
    // *hp - это указатель на значение по этому адресу
    
    
    int baseDamage = 10;
    float kritDamage = 1.2f;
    
    int armor = 5;
    int enemyHp = 50;
    int enemyMaxHp = 100;
    
    cout << "Enemy hp " << enemyHp << " / " << enemyMaxHp << endl;
    
    TakeDamage(enemyHp, CalculateDamage(baseDamage, kritDamage, armor));
    
    cout << "Enemy hp " << enemyHp << " / " << enemyMaxHp << endl;
    
    
    return 0;
}

#include <iostream>
#include <random>
using namespace std;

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


void PrintCombatResult(int guardHp, int heroHp, int turns) {
    cout << "Совершено хоров: " << turns << "\n";
    
    if (guardHp > 0) {
        cout << "\n Победа, ворота открыты\nВаше здоровье: " << heroHp << " HP""\n";
    }
    else {
        cout << "\nТы проиграл эту битву\n";
    }
}

int main() {
    cout << CalculateDamage(11, false) << endl;
    int test = CalculateDamage(20, true) << endl;
}

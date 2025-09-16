#include <iostream>
#include "incude/ShadowPointer.h"




void safe() { std::cout << "This is a safe function\n"; }
void otherSafe() { std::cout << "This is a different safe function\n"; }
void attack() { std::cout << "This is bad and should be blocked\n"; }

int main() {

    std::cout << "Hello, World the program has started!" << std::endl;
    //Init the shadow pointer with a the safe() function
    ShadowPointer<void> shadow_pointer(safe);

    //Should execute safe() with no problem
    shadow_pointer();

    //Set it back to a safe function
    shadow_pointer.set(otherSafe);

    //Should go off with no problem
    shadow_pointer();


    //Simulate an attack
    shadow_pointer.attacker_set(attack);

    //The Shadow Pointer should block this
    shadow_pointer();
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}
//
// Created by Jonat on 27/08/2025.
//

#ifndef SEMINARLIB_SHADOWPOINTER_H
#define SEMINARLIB_SHADOWPOINTER_H

#include <iostream>
#include <random>

template<typename Ret, typename... Args>
class ShadowPointer {
private:
    using FuncPtr = Ret(*)(Args...);
    FuncPtr ptr;
    uintptr_t checksum_shadow;

    static uintptr_t getSecret() {
        static const uintptr_t secret = std::random_device{}();
        return secret;
    }

    uintptr_t computeChecksum(FuncPtr p) const {
        return reinterpret_cast<uintptr_t>(p) ^ getSecret();
    }

public:
    ShadowPointer(FuncPtr f = nullptr) : ptr(f) {
        checksum_shadow = computeChecksum(f);
    }

    //The normal set function that will also update the shadow
    void set(FuncPtr f) {
        ptr = f;
        checksum_shadow = computeChecksum(f);
    }


    //This simulates what an attacker who can only overwrite the pointer would do
    void attacker_set(FuncPtr f) {
        ptr = f;
    }

    // Call operator: allows syntax like sp()
    Ret operator()(Args... args) const {
        //Here we check if they match
        if (checksum_shadow != computeChecksum(ptr)) {
            std::cerr << "CFI violation detected!\n";
            std::terminate();
        }
        //Allow code execution
        return ptr(std::forward<Args>(args)...);
    }
};

#endif //SEMINARLIB_SHADOWPOINTER_H
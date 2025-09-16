//
// Created by Jonat on 06/09/2025.
//
#include <iostream>
#include <chrono>
#include "incude/ShadowPointer.h"
#include <windows.h>

int foo(int x) {
    return x + 1;
}

void enable_shadow_stack() {
    PROCESS_MITIGATION_USER_SHADOW_STACK_POLICY pol = { 0 };
    pol.EnableUserShadowStack = 1;
    SetProcessMitigationPolicy(ProcessUserShadowStackPolicy, &pol, sizeof(pol));
}

int main() {
    enable_shadow_stack();
    constexpr int N = 100'000'000;

    // Raw function pointer
	//If you were wondering why we make this volitile it's so that the compiler doesn't optimize CFI modifications away
    int(* volatile raw_ptr)(int) = foo;

    auto start = std::chrono::high_resolution_clock::now();
    volatile int sum1 = 0;
    for (int i = 0; i < N; i++) {
        sum1 += raw_ptr(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double raw_ns_per_call =
        std::chrono::duration<double, std::nano>(end - start).count() / N;

    // ShadowPointer
    ShadowPointer<int, int> sp(foo);

    start = std::chrono::high_resolution_clock::now();
    volatile int sum2 = 0;
    for (int i = 0; i < N; i++) {
        sum2 += sp(i);
    }
    end = std::chrono::high_resolution_clock::now();
    double shadow_ns_per_call =
        std::chrono::duration<double, std::nano>(end - start).count() / N;

    std::cout << "Raw pointer:    " << raw_ns_per_call << " ns/call\n";
    std::cout << "ShadowPointer: " << shadow_ns_per_call << " ns/call\n";
    std::cout << "Overhead:      "
        << (shadow_ns_per_call - raw_ns_per_call)
        << " ns/call\n";
}
#include "game.h"
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>


// Test Functions
void test_at_least_two_alive() {
    using namespace std;

    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    assert(at_least_two_alive(true,  true,  true));
    assert(at_least_two_alive(false, true,  true));
    assert(at_least_two_alive(true,  false, true));
    assert(at_least_two_alive(true,  true,  false));

    assert(!at_least_two_alive(false, false, true));
    assert(!at_least_two_alive(false, true,  false));
    assert(!at_least_two_alive(true,  false, false));
    assert(!at_least_two_alive(false, false, false));

    cout << "All 8 cases passed.\n";
}


void test_Aaron_shoots1() {
    std::cout << "Unit Testing 2: Function - Aaron_shoots1()\n";

    std::cout << "Case 1: Bob and Charlie alive; Aaron targets Charlie\n";
    bool B_alive = true;
    bool C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(!B_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 3: Bob alive, Charlie dead; Aaron targets Bob\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots1(B_alive, C_alive);
    assert(!C_alive); 
    std::cout << "Case passed \n";
}

void test_Bob_shoots() {
    std::cout << "Unit Testing 3: Function - Bob_shoots()\n";

    std::cout << "Case 1: Aaron and Charlie alive; Bob targets Charlie\n";
    bool A_alive = true;
    bool C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 2: Aaron dead, Charlie alive\n";
    A_alive = false;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(!A_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 3: Aaron alive, Charlie dead; Bob targets Aaron\n";
    A_alive = true;
    C_alive = false;
    Bob_shoots(A_alive, C_alive);
    assert(!C_alive); 
    std::cout << "Case passed \n";
}


void test_Charlie_shoots() {
    std::cout << "Unit Testing 4: Function - Charlie_shoots()\n";

    std::cout << "Case 1: Aaron, Bob, and Charlie alive; Charlie targets Bob\n";
    bool A_alive = true;
    bool B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive);  
    assert(!B_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 2: Aaron dead, Bob alive; Charlie targets Bob\n";
    A_alive = false;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive); 
    assert(!B_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 3: Aaron alive, Bob dead; Charlie targets Aaron\n";
    A_alive = true;
    B_alive = false;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive); 
    assert(!B_alive); 
    std::cout << "Case passed \n";
}

void test_Aaron_shoots2() {
    std::cout << "Unit Testing 5: Function - Aaron_shoots2()\n";

    bool B_alive = true;
    bool C_alive = true;

    std::cout << "Case 1: Bob and Charlie alive; Aaron intentionally misses\n";
    reset_Aaron_strategy2();
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive && C_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 2: Bob dead, Charlie alive; Aaron targets Charlie\n";
    B_alive = false;
    C_alive = true;
    reset_Aaron_strategy2(); 
    Aaron_shoots2(B_alive, C_alive);
    Aaron_shoots2(B_alive, C_alive);
    assert(!B_alive); 
    std::cout << "Case passed \n";

    std::cout << "Case 3: Bob alive, Charlie dead; Aaron targets Bob\n";
    B_alive = true;
    C_alive = false;
    reset_Aaron_strategy2();
    Aaron_shoots2(B_alive, C_alive);
    Aaron_shoots2(B_alive, C_alive); 
    assert(!C_alive);
    std::cout << "Case passed \n";
}




// Actual Functions

static bool Aaron_strategy2_first_shot = true;

void reset_Aaron_strategy2() {
    Aaron_strategy2_first_shot = true;
}

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    int alive_count = 0;

    if (A_alive) alive_count++;
    if (B_alive) alive_count++;
    if (C_alive) alive_count++;

    return alive_count >= 2;
}


void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    if (C_alive) {
        std::cout << "Aaron is shooting at Charlie.\n";

        if (std::rand() % 3 == 0) {
            C_alive = false;
            std::cout << "Charlie is dead.\n";
        } else {
            std::cout << "Aaron misses.\n";
        }
    } else if (B_alive) {
        std::cout << "Aaron is shooting at Bob.\n";

        if (std::rand() % 3 == 0) {
            B_alive = false;
            std::cout << "Bob is dead.\n";
        } else {
            std::cout << "Aaron misses.\n";
        }
    }
}


void Bob_shoots(bool& A_alive, bool& C_alive) {
    if (C_alive) {
        std::cout << "Bob is shooting at Charlie.\n";

        if (std::rand() % 2 == 0) {
            C_alive = false;
            std::cout << "Charlie is dead.\n";
        } else {
            std::cout << "Bob misses.\n";
        }
    } else if (A_alive) {
        std::cout << "Bob is shooting at Aaron.\n";

        if (std::rand() % 2 == 0) {
            A_alive = false;
            std::cout << "Aaron is dead.\n";
        } else {
            std::cout << "Bob misses.\n";
        }
    }
}


void Charlie_shoots(bool& A_alive, bool& B_alive) {
    if (B_alive) {
        std::cout << "Charlie is shooting at Bob.\n";
        B_alive = false;
        std::cout << "Bob is dead.\n";
    } else if (A_alive) {
        std::cout << "Charlie is shooting at Aaron.\n";
        A_alive = false;
        std::cout << "Aaron is dead.\n";
    }
}


void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    if (Aaron_strategy2_first_shot) {
        Aaron_strategy2_first_shot = false;
        std::cout << "Aaron intentionally misses his first shot.\n";
        return;
    }

    Aaron_shoots1(B_alive, C_alive);
}

int simulate_duel(int strategy){
     bool A_alive = true;
    bool B_alive = true;
    bool C_alive = true;

    reset_Aaron_strategy2();

    while (at_least_two_alive(A_alive, B_alive, C_alive)) {
        if (A_alive) {
            if (strategy == 1) {
                Aaron_shoots1(B_alive, C_alive);
            } else {
                Aaron_shoots2(B_alive, C_alive);
            }
        }

        if (B_alive && at_least_two_alive(A_alive, B_alive, C_alive)) {
            Bob_shoots(A_alive, C_alive);
        }

        if (C_alive && at_least_two_alive(A_alive, B_alive, C_alive)) {
            Charlie_shoots(A_alive, B_alive);
        }
    }
    if (A_alive) return 0; 
    if (B_alive) return 1; 
    return 2;             
}



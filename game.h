#ifndef GAME_H
#define GAME_H

const int NUM_DUELS = 10000;

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void test_at_least_two_alive();

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void test_Aaron_shoots1();

void Bob_shoots(bool& A_alive, bool& C_alive);
void test_Bob_shoots();

void Charlie_shoots(bool& A_alive, bool& B_alive);
void test_Charlie_shoots();

void Aaron_shoots2(bool& B_alive, bool& C_alive);
void test_Aaron_shoots2();
void reset_Aaron_strategy2();

int simulate_duel(int strategy);





#endif

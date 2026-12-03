#include <cstdlib>
#include <ctime>
#include <iostream>
#include "game.h"

int main(){
    double Aaron_win_rates[2] = {0.0, 0.0};
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();
    

    for (int strategy = 1; strategy <= 2; strategy++) {
        int wins[3] = {0, 0, 0};

        std::cout << "\nRunning Strategy " << strategy << "...\n";

        std::ios::iostate old_state = std::cout.rdstate();
        std::cout.setstate(std::ios::failbit);

        for (int i = 0; i < NUM_DUELS; i++) {
            int winner = simulate_duel(strategy);
            wins[winner]++;
        }
        Aaron_win_rates[strategy - 1] = 100.0 * wins[0] / NUM_DUELS;

        std::cout.clear(old_state);

        std::cout << "Aaron won " << wins[0] << "/" << NUM_DUELS
                << " duels (" << 100.0 * wins[0] / NUM_DUELS << "%)\n";
        std::cout << "Bob won " << wins[1] << "/" << NUM_DUELS
                << " duels (" << 100.0 * wins[1] / NUM_DUELS << "%)\n";
        std::cout << "Charlie won " << wins[2] << "/" << NUM_DUELS
                << " duels (" << 100.0 * wins[2] / NUM_DUELS << "%)\n";

        
    }

    

    if (Aaron_win_rates[1] > Aaron_win_rates[0]) {
        std::cout << "Strategy 2 is better for Aaron.\n";
    } else {
        std::cout << "Strategy 1 is better for Aaron.\n";
    }

    return 0;
}
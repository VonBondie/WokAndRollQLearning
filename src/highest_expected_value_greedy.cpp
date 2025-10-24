#include <vector>
#include <numeric>
#include <iostream>
#include <random>
#include "Action.h"
#include "ActionTable.h"
#include "QTable.h"
#include "ValueTable.h"
#include "State.h"
#include "common.h"
#include <cmath>

std::random_device rd;
std::mt19937 gen(rd());

unsigned reroll(const unsigned state_id, const unsigned action_id) {
    State s1(6, state_id);
    Action a(6, action_id);
    std::vector<unsigned> v_a = a.getVector();
    unsigned reroll_dice = std::accumulate(v_a.begin(), v_a.end(), 0);

    if(reroll_dice == 0) {
        return state_id;
    }

    std::uniform_int_distribution<unsigned> sub_state_dis(0, H(6, reroll_dice) - 1);
    unsigned sub_state_id = sub_state_dis(gen);
    State ss(reroll_dice, sub_state_id);

    std::vector<unsigned> next_state_vec(6, 0);
    for(unsigned i = 0; i < 6; i++) {
        next_state_vec[i] = s1.getVector()[i] - v_a[i];
        next_state_vec[i] += ss.getVector()[i];
    }
    return State(6, next_state_vec).getID();
}

int main(int argc, char *argv[]) {
    QTable q_table(6, 1);
    ActionTable action_table(6);
    ValueTable value_table(6);
    action_table.initialize();


    std::string filename = "data/value_table_6dice.txt";

    if (value_table.loadTable(filename)) {
        std::cout << "ValueTableをファイルから読み込みました: " << filename
                  << std::endl;
    } else {
        std::cout << "ValueTableをファイルから読み込みに失敗しました: " << filename
                  << std::endl;
        exit(1);
    }

    for (unsigned state_id = 0; state_id < H(6, 6); state_id++) {
        std::vector<unsigned> actions = action_table.getActions(state_id);
        for (unsigned action_id : actions) {
            Action a(6, action_id);
            std::vector<unsigned> v_a = a.getVector();
            unsigned reroll_dice = std::accumulate(v_a.begin(), v_a.end(), 0);
            if(reroll_dice == 0) {
                q_table.updateQ(0, state_id, action_id, value_table.getValue(state_id));
                continue;
            }

            double q = 0.0;
            for(unsigned sub_state_id = 0; sub_state_id < H(6, reroll_dice); sub_state_id++) {
                State s1(6, state_id);
                State ss(reroll_dice, sub_state_id); // sub_state

                unsigned r = reroll_dice;
                double p = pow(1.0/6.0, r);
                for(unsigned i = 0; i < 6; i++) {
                    p *= C(r, ss.getVector()[i]);
                    r -= ss.getVector()[i];
                }

                std::vector<unsigned> next_state_vec(6, 0);
                for(unsigned i = 0; i < 6; i++) {
                    next_state_vec[i] = s1.getVector()[i] - v_a[i];
                    next_state_vec[i] += ss.getVector()[i];
                }
                State s2(6, next_state_vec);

                q += p * value_table.getValue(s2.getID());
            }
            q_table.updateQ(0, state_id, action_id, q);
        }
    }

    // execute strategy
    std::uniform_int_distribution<unsigned> state_dis(0, H(6, 6) - 1);
    unsigned sum = 0;
    for(unsigned i = 0; i < 1000; i++) {
        unsigned state_id = state_dis(gen);
        for(unsigned k = 0; k < 2; k++) {
            std::pair<unsigned, double> max_q = q_table.getMaxQ(0, state_id);

            unsigned next_state_id = reroll(state_id, max_q.first);
            state_id = next_state_id;
        }
        sum += value_table.getValue(state_id);
        std::cout << value_table.getValue(state_id) << std::endl;
    }
    std::cout << "Average: " << static_cast<double>(sum) / 1000.0 << std::endl;

    return 0;
}
   
   
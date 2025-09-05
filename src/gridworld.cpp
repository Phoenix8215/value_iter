#include "gridworld.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>

GridWorld::GridWorld() {
    reward_map = {
        {0.0, 0.0, 0.0, 1.0},
        {0.0, std::numeric_limits<double>::quiet_NaN(), 0.0, -1.0},
        {0.0, 0.0, 0.0, 0.0}
    };
    
    goal_state = {0, 3};
    wall_state = {1, 1};
    start_state = {2, 0};
    agent_state = start_state;
}

std::vector<Action> GridWorld::actions() const {
    return {UP, DOWN, LEFT, RIGHT};
}

std::vector<State> GridWorld::states() const {
    std::vector<State> all_states;
    for (int h = 0; h < HEIGHT; ++h) {
        for (int w = 0; w < WIDTH; ++w) {
            all_states.emplace_back(h, w);
        }
    }
    return all_states;
}

State GridWorld::next_state(const State& state, Action action) const {
    std::vector<std::pair<int, int>> action_moves = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };
    
    auto move = action_moves[action];
    State next = {state.first + move.first, state.second + move.second};
    
    int ny = next.first;
    int nx = next.second;
    
    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
        return state;  // Stay in current state if out of bounds
    }
    
    if (next == wall_state) {
        return state;  // Stay in current state if hitting wall
    }
    
    return next;
}

double GridWorld::reward(const State& /* state */, Action /* action */, const State& next_state) const {
    return reward_map[next_state.first][next_state.second];
}

State GridWorld::reset() {
    agent_state = start_state;
    return agent_state;
}

std::tuple<State, double, bool> GridWorld::step(Action action) {
    State current_state = agent_state;
    State next = next_state(current_state, action);
    double r = reward(current_state, action, next);
    bool done = (next == goal_state);
    
    agent_state = next;
    return std::make_tuple(next, r, done);
}

void GridWorld::render_v(const std::map<State, double>& V, 
                        const std::map<State, std::map<Action, double>>& policy) const {
    std::cout << "\n";
    std::cout << "Value Function:\n";
    std::cout << "+---------+---------+---------+---------+\n";
    
    for (int h = 0; h < HEIGHT; ++h) {
        std::cout << "|";
        for (int w = 0; w < WIDTH; ++w) {
            State s = {h, w};
            if (s == wall_state) {
                std::cout << "  WALL   |";
            } else {
                auto it = V.find(s);
                double value = (it != V.end()) ? it->second : 0.0;
                std::cout << std::fixed << std::setprecision(3) << std::setw(8) << value << " |";
            }
        }
        std::cout << "\n";
        std::cout << "+---------+---------+---------+---------+\n";
    }
    
    if (!policy.empty()) {
        std::cout << "\nPolicy (arrows show best action):\n";
        std::cout << "+---------+---------+---------+---------+\n";
        
        std::map<Action, std::string> action_symbols = {
            {UP, "   ↑   "}, {DOWN, "   ↓   "}, {LEFT, "   ←   "}, {RIGHT, "   →   "}
        };
        
        for (int h = 0; h < HEIGHT; ++h) {
            std::cout << "|";
            for (int w = 0; w < WIDTH; ++w) {
                State s = {h, w};
                if (s == wall_state) {
                    std::cout << "  WALL   |";
                } else if (s == goal_state) {
                    std::cout << "  GOAL   |";
                } else {
                    auto policy_it = policy.find(s);
                    if (policy_it != policy.end()) {
                        // Find best action
                        Action best_action = UP;
                        double max_prob = -1.0;
                        for (const auto& action_prob : policy_it->second) {
                            if (action_prob.second > max_prob) {
                                max_prob = action_prob.second;
                                best_action = action_prob.first;
                            }
                        }
                        std::cout << action_symbols[best_action] << " |";
                    } else {
                        std::cout << "   ?   |";
                    }
                }
            }
            std::cout << "\n";
            std::cout << "+---------+---------+---------+---------+\n";
        }
    }
    std::cout << "\n";
}

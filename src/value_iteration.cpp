#include "value_iteration.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <limits>

ValueIteration::ValueIteration(GridWorld& environment, double discount_factor, double convergence_threshold)
    : env(environment), gamma(discount_factor), threshold(convergence_threshold) {
}

std::map<State, double> ValueIteration::value_iter_onestep(const std::map<State, double>& V) {
    std::map<State, double> new_V = V;
    
    for (const State& state : env.states()) {
        if (state == env.get_goal_state()) {
            new_V[state] = 0.0;
            continue;
        }
        
        std::vector<double> action_values;
        
        for (Action action : env.actions()) {
            State next_state = env.next_state(state, action);
            double r = env.reward(state, action, next_state);
            
            double next_value = 0.0;
            auto it = V.find(next_state);
            if (it != V.end()) {
                next_value = it->second;
            }
            
            double value = r + gamma * next_value;
            action_values.push_back(value);
        }
        
        if (!action_values.empty()) {
            new_V[state] = *std::max_element(action_values.begin(), action_values.end());
        }
    }
    
    return new_V;
}

std::map<State, double> ValueIteration::value_iter(std::map<State, double> V, bool is_render) {
    int iteration = 0;
    
    while (true) {
        if (is_render) {
            std::cout << "Iteration " << iteration << ":\n";
            env.render_v(V);
        }
        
        std::map<State, double> old_V = V;
        V = value_iter_onestep(V);
        
        double delta = 0.0;
        for (const auto& state_value : V) {
            const State& state = state_value.first;
            double new_value = state_value.second;
            
            double old_value = 0.0;
            auto it = old_V.find(state);
            if (it != old_V.end()) {
                old_value = it->second;
            }
            
            double diff = std::abs(new_value - old_value);
            if (diff > delta) {
                delta = diff;
            }
        }
        
        iteration++;
        
        if (delta < threshold) {
            if (is_render) {
                std::cout << "Converged after " << iteration << " iterations with delta = " << delta << "\n";
            }
            break;
        }
    }
    
    return V;
}

Action ValueIteration::argmax(const std::map<Action, double>& action_values) {
    if (action_values.empty()) {
        return 0;
    }
    
    Action best_action = action_values.begin()->first;
    double max_value = action_values.begin()->second;
    
    for (const auto& action_value : action_values) {
        if (action_value.second > max_value) {
            max_value = action_value.second;
            best_action = action_value.first;
        }
    }
    
    return best_action;
}

std::map<State, std::map<Action, double>> ValueIteration::greedy_policy(const std::map<State, double>& V) {
    std::map<State, std::map<Action, double>> policy;
    
    for (const State& state : env.states()) {
        std::map<Action, double> action_values;
        
        for (Action action : env.actions()) {
            State next_state = env.next_state(state, action);
            double r = env.reward(state, action, next_state);
            
            double next_value = 0.0;
            auto it = V.find(next_state);
            if (it != V.end()) {
                next_value = it->second;
            }
            
            double value = r + gamma * next_value;
            action_values[action] = value;
        }
        
        Action best_action = argmax(action_values);
        std::map<Action, double> action_probs;
        for (Action action : env.actions()) {
            action_probs[action] = (action == best_action) ? 1.0 : 0.0;
        }
        
        policy[state] = action_probs;
    }
    
    return policy;
}

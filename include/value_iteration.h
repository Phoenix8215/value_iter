#ifndef VALUE_ITERATION_H
#define VALUE_ITERATION_H

#include "gridworld.h"
#include <map>
#include <vector>

class ValueIteration {
private:
    GridWorld& env;
    double gamma;
    double threshold;
    
public:
    ValueIteration(GridWorld& environment, double discount_factor = 0.9, double convergence_threshold = 0.001);
    
    // Perform one step of value iteration
    std::map<State, double> value_iter_onestep(const std::map<State, double>& V);
    
    // Run value iteration until convergence
    std::map<State, double> value_iter(std::map<State, double> V, bool is_render = true);
    
    // Extract greedy policy from value function
    std::map<State, std::map<Action, double>> greedy_policy(const std::map<State, double>& V);
    
    // Utility function to find argmax of a map
    Action argmax(const std::map<Action, double>& action_values);
};

#endif // VALUE_ITERATION_H

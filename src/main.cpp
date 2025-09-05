#include "gridworld.h"
#include "value_iteration.h"
#include <iostream>
#include <map>

int main() {
    std::cout << "=== C++ Value Iteration Implementation ===\n\n";
    
    GridWorld env;
    
    std::map<State, double> V;
    for (const State& state : env.states()) {
        V[state] = 0.0;
    }
    
    double gamma = 0.9;
    ValueIteration solver(env, gamma);
    
    std::cout << "Running Value Iteration with gamma = " << gamma << "\n";
    std::cout << "Grid layout:\n";
    std::cout << "- Goal state: (0,3) with reward +1.0\n";
    std::cout << "- Wall state: (1,1) - impassable\n";
    std::cout << "- Trap state: (1,3) with reward -1.0\n";
    std::cout << "- Start state: (2,0)\n\n";
    
    V = solver.value_iter(V, true);
    
    std::cout << "\nExtracting greedy policy...\n";
    auto policy = solver.greedy_policy(V);
    
    std::cout << "\nFinal Value Function and Policy:\n";
    env.render_v(V, policy);
    
    std::cout << "Value Iteration completed successfully!\n";
    std::cout << "The arrows in the policy grid show the optimal action for each state.\n";
    
    return 0;
}

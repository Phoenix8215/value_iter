#ifndef GRIDWORLD_H
#define GRIDWORLD_H

#include <vector>
#include <map>
#include <string>
#include <utility>

using State = std::pair<int, int>;
using Action = int;

class GridWorld {
private:
    std::vector<std::vector<double>> reward_map;
    State goal_state;
    State wall_state;
    State start_state;
    State agent_state;
    
    static const int HEIGHT = 3;
    static const int WIDTH = 4;
    
public:
    // Action definitions
    static const Action UP = 0;
    static const Action DOWN = 1;
    static const Action LEFT = 2;
    static const Action RIGHT = 3;
    
    GridWorld();
    
    // Get all possible actions
    std::vector<Action> actions() const;
    
    // Get all possible states
    std::vector<State> states() const;
    
    // Get next state given current state and action
    State next_state(const State& state, Action action) const;
    
    // Get reward for transition
    double reward(const State& state, Action action, const State& next_state) const;
    
    // Reset environment
    State reset();
    
    // Take a step in the environment
    std::tuple<State, double, bool> step(Action action);
    
    // Render value function (simplified version without graphics)
    void render_v(const std::map<State, double>& V, 
                  const std::map<State, std::map<Action, double>>& policy = {}) const;
    
    // Getters
    int get_height() const { return HEIGHT; }
    int get_width() const { return WIDTH; }
    State get_goal_state() const { return goal_state; }
    State get_wall_state() const { return wall_state; }
    State get_start_state() const { return start_state; }
};

#endif // GRIDWORLD_H

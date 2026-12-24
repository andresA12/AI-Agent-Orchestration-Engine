#include <vector>
#include <iostream>
#include <string>

enum class ParamType {String, Number, List}; // Allowed types

struct ParamSpec { //described one arguement
    std::string name;
    ParamType  type;
    bool required;
};

struct Tool {           // describes one tool
    std::string name;
    std::string description;
    std::vector<ParamSpec> params;  // a list of arguments
};

int main() {
    Tool studyPlan;
    studyPlan.name = "create_study_plan";
    studyPlan.description = "Creates a study plan from assignments and free hours";
    studyPlan.params.push_back({"assignments", ParamType::List, true});
    // YOUR TURN: add available_hours here
    studyPlan.params.push_back({"available_hours", ParamType::Number, true});

    std::cout << studyPlan.name << " expects "
              << studyPlan.params.size() << " arguments\n";
}
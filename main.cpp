#include <vector>
#include <iostream>
#include <string>
#include <unordered_map>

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

class ToolRegistry {
public:
    bool registerTool(const Tool& tool) {
        if (findTool(tool.name)) return false;    // name already taken
        tools[tool.name] = tool;
        return true;
    }

    const Tool* findTool(const std::string& name) const {
        auto it = tools.find(name);              // look up the name
        if (it == tools.end()) return nullptr;   // not found
        return &it->second;                      // found: point to the tool
    }

private:
    std::unordered_map<std::string, Tool> tools;  // name -> tool
};



int main() {
    Tool studyPlan;
    studyPlan.name = "create_study_plan";
    studyPlan.description = "Creates a study plan from assignments and free hours";
    studyPlan.params.push_back({"assignments", ParamType::List, true});
    studyPlan.params.push_back({"available_hours", ParamType::Number, true});

    std::cout << studyPlan.name << " expects "
              << studyPlan.params.size() << " arguments\n";

    
    ToolRegistry registry;
    registry.registerTool(studyPlan);

    for (std::string name : {"create_study_plan", "make_coffee"}) {
        if (registry.findTool(name)) std::cout << name << ": found\n";
        else                         std::cout << name << ": not found\n";
    }

    Tool copycat;
    copycat.name = "create_study_plan";      // same name on purpose
    copycat.description = "I am a different tool!";
    registry.registerTool(copycat);

    std::cout << registry.findTool("create_study_plan")->description << "\n";
}
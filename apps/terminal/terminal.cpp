// KaroOS Terminal App
#include "terminal.h"
#include <string>
#include <vector>

class Terminal {
public:
    void init();
    void run();
    void handle_input(const std::string& input);
    void execute_command(const std::string& cmd);
    void render();
private:
    std::vector<std::string> output_lines;
    std::string current_input;
    std::string prompt = "user@karos:~$ ";
};

// KaroOS Text Editor (KaroEdit)
#include "texteditor.h"
#include <vector>
#include <string>
class KaroEdit {
public:
    void init();
    void open_file(const std::string& path);
    void save_file();
    void render();
    void handle_input(char c);
private:
    std::vector<std::string> lines;
    size_t cursor_row = 0, cursor_col = 0;
    std::string filename;
};

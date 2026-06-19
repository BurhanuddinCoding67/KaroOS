// KaroOS Compositor — window stacking and frame rendering
#include "compositor.h"
#include <vector>
class Compositor {
public:
    void init() { /* setup framebuffer */ }
    void render_frame() { for (auto* w : windows) w->draw(); }
    void add_window(Window* w) { windows.push_back(w); }
    void remove_window(Window* w) { /* find and erase */ }
private:
    std::vector<Window*> windows;
};

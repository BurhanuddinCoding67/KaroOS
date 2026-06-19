// KaroOS Browser App (KaroBrowser)
#include "browser.h"
class KaroBrowser {
public:
    void init();
    void navigate(const std::string& url);
    void render_page();
    void handle_input();
private:
    std::string current_url;
    std::string page_title;
};

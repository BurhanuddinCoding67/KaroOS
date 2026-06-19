// KaroOS App Store (KaroStore)
#include "appstore.h"
#include <vector>
#include <string>
struct AppEntry { std::string id, name, version, description; };
class KaroStore {
public:
    void init();
    void fetch_catalog();
    void install_app(const std::string& id);
    void remove_app(const std::string& id);
    void render();
private:
    std::vector<AppEntry> catalog;
};

/* App Store Application */

#include <stddef.h>
#include <stdint.h>

#define MAX_APPS 100

typedef struct {
    uint32_t app_id;
    char name[128];
    char version[32];
    char description[512];
    uint32_t size;
    char developer[128];
    int rating;
    int installed;
} app_info_t;

static app_info_t app_catalog[MAX_APPS];
static int app_count = 0;

/* Initialize app store */
void appstore_init(void) {
    app_count = 0;
    
    /* Add some sample apps */
    appstore_add_app("Text Editor", "1.0", "Simple text editor", 512000, "Karo Dev", 5);
    appstore_add_app("Calculator", "1.0", "Calculator app", 256000, "Karo Dev", 5);
    appstore_add_app("Music Player", "1.0", "Audio player", 1024000, "Karo Dev", 4);
}

/* Add app to catalog */
void appstore_add_app(const char *name, const char *version, const char *desc,
                      uint32_t size, const char *dev, int rating) {
    if (app_count < MAX_APPS) {
        app_info_t *app = &app_catalog[app_count];
        app->app_id = app_count;
        strcpy(app->name, name);
        strcpy(app->version, version);
        strcpy(app->description, desc);
        app->size = size;
        strcpy(app->developer, dev);
        app->rating = rating;
        app->installed = 0;
        app_count++;
    }
}

/* Install app */
int appstore_install(uint32_t app_id) {
    if (app_id < app_count) {
        app_catalog[app_id].installed = 1;
        return 0;
    }
    return -1;
}

/* Uninstall app */
int appstore_uninstall(uint32_t app_id) {
    if (app_id < app_count) {
        app_catalog[app_id].installed = 0;
        return 0;
    }
    return -1;
}

/* Get app */
app_info_t *appstore_get_app(uint32_t app_id) {
    if (app_id < app_count) {
        return &app_catalog[app_id];
    }
    return NULL;
}

/* Stub strcpy */
char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

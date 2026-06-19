/* Settings Application */

#include <stddef.h>

typedef struct {
    char hostname[256];
    char theme[256];
    int brightness;
    int volume;
    int language;
} system_settings_t;

static system_settings_t settings = {0};

/* Initialize settings */
void settings_init(void) {
    settings.brightness = 100;
    settings.volume = 50;
    settings.language = 0;  /* English */
}

/* Get setting */
const char *settings_get(const char *key) {
    if (key[0] == 'h' && key[1] == 'o' && key[2] == 's' && key[3] == 't') {
        return settings.hostname;
    } else if (key[0] == 't' && key[1] == 'h' && key[2] == 'e' && key[3] == 'm' && key[4] == 'e') {
        return settings.theme;
    }
    return NULL;
}

/* Set setting */
void settings_set(const char *key, const char *value) {
    if (key[0] == 'h' && key[1] == 'o' && key[2] == 's' && key[3] == 't') {
        int i = 0;
        while (value[i] && i < 255) {
            settings.hostname[i] = value[i];
            i++;
        }
        settings.hostname[i] = 0;
    }
}

/* Save settings */
void settings_save(void) {
    /* Would save to /etc/karaos.conf */
}

/* Security - User/Group Management */

#include <stdint.h>
#include <stddef.h>

#define MAX_USERS 256
#define MAX_GROUPS 64

typedef struct {
    uint32_t uid;
    char username[64];
    char password_hash[128];
    uint32_t gid;
    char home_dir[256];
    char shell[256];
} user_t;

typedef struct {
    uint32_t gid;
    char groupname[64];
    uint32_t members[MAX_USERS];
    int member_count;
} group_t;

static user_t users[MAX_USERS];
static group_t groups[MAX_GROUPS];
static int user_count = 1;
static int group_count = 1;

/* Initialize security */
void security_init(void) {
    /* Create root user */
    users[0].uid = 0;
    strcpy(users[0].username, "root");
    users[0].gid = 0;
    strcpy(users[0].home_dir, "/root");
    strcpy(users[0].shell, "/bin/sh");
    
    /* Create root group */
    groups[0].gid = 0;
    strcpy(groups[0].groupname, "root");
}

/* Create user */
int create_user(const char *username, uint32_t uid, uint32_t gid) {
    if (user_count < MAX_USERS) {
        users[user_count].uid = uid;
        users[user_count].gid = gid;
        strcpy(users[user_count].username, username);
        return user_count++;
    }
    return -1;
}

/* Get user info */
user_t *get_user(uint32_t uid) {
    for (int i = 0; i < user_count; i++) {
        if (users[i].uid == uid) {
            return &users[i];
        }
    }
    return NULL;
}

/* Get group info */
group_t *get_group(uint32_t gid) {
    for (int i = 0; i < group_count; i++) {
        if (groups[i].gid == gid) {
            return &groups[i];
        }
    }
    return NULL;
}

/* Stub strcpy */
char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

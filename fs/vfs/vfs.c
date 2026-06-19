/* Filesystem - Virtual File System */

#include <stdint.h>
#include <stddef.h>

#define MAX_FILES 1024
#define MAX_FILENAME 256

/* File types */
#define FILE_TYPE_REGULAR 0
#define FILE_TYPE_DIRECTORY 1
#define FILE_TYPE_DEVICE 2
#define FILE_TYPE_SYMLINK 3

/* File structure */
typedef struct {
    uint32_t inode;
    char name[MAX_FILENAME];
    uint32_t type;
    uint32_t size;
    uint32_t owner_uid;
    uint32_t owner_gid;
    uint32_t permissions;
    uint32_t created;
    uint32_t modified;
    uint32_t accessed;
} vfs_file_t;

static vfs_file_t file_table[MAX_FILES];
static uint32_t file_count = 0;

/* Initialize VFS */
void vfs_init(void) {
    file_count = 0;
    
    /* Create root directory */
    vfs_mkdir("/", 0755);
    vfs_mkdir("/bin", 0755);
    vfs_mkdir("/usr", 0755);
    vfs_mkdir("/usr/bin", 0755);
    vfs_mkdir("/etc", 0755);
    vfs_mkdir("/tmp", 0777);
    vfs_mkdir("/var", 0755);
    vfs_mkdir("/home", 0755);
}

/* Create directory */
int vfs_mkdir(const char *path, uint32_t perms) {
    if (file_count >= MAX_FILES) return -1;
    
    vfs_file_t *file = &file_table[file_count];
    file->inode = file_count + 1;
    file->type = FILE_TYPE_DIRECTORY;
    file->size = 0;
    file->permissions = perms;
    file->owner_uid = 0;
    file->owner_gid = 0;
    
    int len = 0;
    while (path[len] && len < MAX_FILENAME - 1) {
        file->name[len] = path[len];
        len++;
    }
    file->name[len] = 0;
    
    file_count++;
    return 0;
}

/* Create file */
int vfs_create(const char *path, uint32_t perms) {
    if (file_count >= MAX_FILES) return -1;
    
    vfs_file_t *file = &file_table[file_count];
    file->inode = file_count + 1;
    file->type = FILE_TYPE_REGULAR;
    file->size = 0;
    file->permissions = perms;
    file->owner_uid = 0;
    file->owner_gid = 0;
    
    int len = 0;
    while (path[len] && len < MAX_FILENAME - 1) {
        file->name[len] = path[len];
        len++;
    }
    file->name[len] = 0;
    
    file_count++;
    return (int)file->inode;
}

/* Open file (get inode) */
int vfs_open(const char *path) {
    for (uint32_t i = 0; i < file_count; i++) {
        if (strcmp(file_table[i].name, path) == 0) {
            return (int)file_table[i].inode;
        }
    }
    return -1;  /* Not found */
}

/* Delete file */
int vfs_unlink(const char *path) {
    for (uint32_t i = 0; i < file_count; i++) {
        if (strcmp(file_table[i].name, path) == 0) {
            /* Mark as deleted */
            file_table[i].inode = 0;
            return 0;
        }
    }
    return -1;  /* Not found */
}

/* Get file info */
vfs_file_t *vfs_stat(const char *path) {
    for (uint32_t i = 0; i < file_count; i++) {
        if (strcmp(file_table[i].name, path) == 0 && file_table[i].inode != 0) {
            return &file_table[i];
        }
    }
    return NULL;
}

/* List directory */
int vfs_listdir(const char *path) {
    int count = 0;
    for (uint32_t i = 0; i < file_count; i++) {
        if (file_table[i].inode != 0) {
            count++;
        }
    }
    return count;
}

/* Stub strcmp for VFS */
int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

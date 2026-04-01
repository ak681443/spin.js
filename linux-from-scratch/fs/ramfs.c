/* ============================================================================
 * RAM Filesystem
 * Simple in-memory filesystem for basic file operations
 * ============================================================================ */

#include "../include/fs.h"
#include "../include/string.h"
#include "../include/memory.h"
#include "../include/timer.h"

static file_entry_t file_table[MAX_FILES];

void fs_init(void) {
    memset(file_table, 0, sizeof(file_table));

    /* Create root entries */
    strcpy(file_table[0].name, "/");
    file_table[0].used = true;
    file_table[0].is_directory = true;

    /* Create a welcome file */
    fs_create("README");
    const char *readme = "Welcome to Linux From Scratch!\n"
                         "A minimal operating system built from the ground up.\n"
                         "\nType 'help' for available commands.\n";
    fs_write("README", readme, strlen(readme));

    /* Create /etc/hostname */
    fs_create("hostname");
    const char *hostname = "lfs-kernel";
    fs_write("hostname", hostname, strlen(hostname));

    /* Create /etc/version */
    fs_create("version");
    const char *version = "Linux From Scratch v0.1.0";
    fs_write("version", version, strlen(version));
}

static file_entry_t *find_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) {
            return &file_table[i];
        }
    }
    return NULL;
}

static file_entry_t *find_free_entry(void) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].used) return &file_table[i];
    }
    return NULL;
}

int fs_create(const char *name) {
    if (find_file(name)) return -1; /* Already exists */

    file_entry_t *entry = find_free_entry();
    if (!entry) return -2; /* No space */

    strncpy(entry->name, name, MAX_FILENAME - 1);
    entry->name[MAX_FILENAME - 1] = '\0';
    entry->size = 0;
    entry->used = true;
    entry->is_directory = false;
    entry->created = timer_get_ticks();
    entry->modified = entry->created;

    return 0;
}

int fs_write(const char *name, const void *data, size_t size) {
    file_entry_t *entry = find_file(name);
    if (!entry) return -1;
    if (size > MAX_FILE_SIZE) size = MAX_FILE_SIZE;

    memcpy(entry->data, data, size);
    entry->size = size;
    entry->modified = timer_get_ticks();
    return (int)size;
}

int fs_read(const char *name, void *buffer, size_t max_size) {
    file_entry_t *entry = find_file(name);
    if (!entry) return -1;

    size_t to_read = (entry->size < max_size) ? entry->size : max_size;
    memcpy(buffer, entry->data, to_read);
    return (int)to_read;
}

int fs_delete(const char *name) {
    file_entry_t *entry = find_file(name);
    if (!entry) return -1;
    if (entry->is_directory) return -2;

    memset(entry, 0, sizeof(file_entry_t));
    return 0;
}

int fs_list(char *buffer, size_t max_size) {
    size_t offset = 0;
    buffer[0] = '\0';

    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && !file_table[i].is_directory) {
            size_t name_len = strlen(file_table[i].name);
            if (offset + name_len + 20 >= max_size) break;

            /* Format: filename  size\n */
            strcpy(buffer + offset, file_table[i].name);
            offset += name_len;

            /* Pad to column 20 */
            while (offset < max_size && (offset % 20) != 0) {
                buffer[offset++] = ' ';
            }

            /* Add size */
            char size_str[12];
            itoa((int)file_table[i].size, size_str, 10);
            strcpy(buffer + offset, size_str);
            offset += strlen(size_str);

            buffer[offset++] = ' ';
            buffer[offset++] = 'B';
            buffer[offset++] = '\n';
        }
    }
    buffer[offset] = '\0';
    return (int)offset;
}

int fs_exists(const char *name) {
    return find_file(name) != NULL;
}

size_t fs_size(const char *name) {
    file_entry_t *entry = find_file(name);
    if (!entry) return 0;
    return entry->size;
}

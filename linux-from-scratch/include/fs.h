#ifndef FS_H
#define FS_H

#include "types.h"

#define MAX_FILES       64
#define MAX_FILENAME    32
#define MAX_FILE_SIZE   4096

typedef struct {
    char     name[MAX_FILENAME];
    uint8_t  data[MAX_FILE_SIZE];
    size_t   size;
    bool     used;
    bool     is_directory;
    uint32_t created;
    uint32_t modified;
} file_entry_t;

void  fs_init(void);
int   fs_create(const char *name);
int   fs_write(const char *name, const void *data, size_t size);
int   fs_read(const char *name, void *buffer, size_t max_size);
int   fs_delete(const char *name);
int   fs_list(char *buffer, size_t max_size);
int   fs_exists(const char *name);
size_t fs_size(const char *name);

#endif

/* ============================================================================
 * Shell - Interactive command interpreter
 * Provides a basic command-line interface with built-in commands
 * ============================================================================ */

#include "../include/shell.h"
#include "../include/vga.h"
#include "../include/string.h"
#include "../include/memory.h"
#include "../include/timer.h"
#include "../include/fs.h"
#include "../include/keyboard.h"

#define CMD_BUFFER_SIZE 256
#define HISTORY_SIZE    16

static char cmd_buffer[CMD_BUFFER_SIZE];
static int  cmd_pos = 0;

static char history[HISTORY_SIZE][CMD_BUFFER_SIZE];
static int  history_count = 0;
static int  history_index __attribute__((unused)) = 0;

static const char *PROMPT = "lfs> ";

/* Forward declarations */
static void execute_command(const char *cmd);
static void cmd_help(void);
static void cmd_clear(void);
static void cmd_echo(const char *args);
static void cmd_meminfo(void);
static void cmd_uptime(void);
static void cmd_uname(void);
static void cmd_ls(void);
static void cmd_cat(const char *filename);
static void cmd_touch(const char *filename);
static void cmd_rm(const char *filename);
static void cmd_write(const char *args);
static void cmd_hexdump(const char *args);
static void cmd_calc(const char *args);
static void cmd_reboot(void);
static void cmd_panic(void);
static void cmd_logo(void);
static void cmd_ps(void);

static void print_prompt(void) {
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print(PROMPT);
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
}

void shell_init(void) {
    cmd_pos = 0;
    cmd_buffer[0] = '\0';
    memset(history, 0, sizeof(history));

    cmd_logo();
    vga_print("\n");
    print_prompt();
}

void shell_process_input(char c) {
    if (c == '\n') {
        vga_putchar('\n');
        cmd_buffer[cmd_pos] = '\0';

        if (cmd_pos > 0) {
            /* Add to history */
            if (history_count < HISTORY_SIZE) {
                strcpy(history[history_count++], cmd_buffer);
            }
            execute_command(cmd_buffer);
        }

        cmd_pos = 0;
        cmd_buffer[0] = '\0';
        print_prompt();

    } else if (c == '\b') {
        if (cmd_pos > 0) {
            cmd_pos--;
            vga_putchar('\b');
        }
    } else if (cmd_pos < CMD_BUFFER_SIZE - 1) {
        cmd_buffer[cmd_pos++] = c;
        vga_putchar(c);
    }
}

void shell_run(void) {
    /* Shell runs in interrupt-driven mode via keyboard_callback -> shell_process_input */
    while (1) {
        __asm__ volatile("hlt");
    }
}

static void execute_command(const char *cmd) {
    /* Skip leading spaces */
    while (*cmd == ' ') cmd++;
    if (*cmd == '\0') return;

    /* Parse command and args */
    char cmd_copy[CMD_BUFFER_SIZE];
    strcpy(cmd_copy, cmd);

    char *command = strtok(cmd_copy, " ");
    char *args = strtok(NULL, "");  /* Rest of the string */

    if (strcmp(command, "help") == 0)       cmd_help();
    else if (strcmp(command, "clear") == 0) cmd_clear();
    else if (strcmp(command, "echo") == 0)  cmd_echo(args);
    else if (strcmp(command, "mem") == 0)   cmd_meminfo();
    else if (strcmp(command, "uptime") == 0) cmd_uptime();
    else if (strcmp(command, "uname") == 0) cmd_uname();
    else if (strcmp(command, "ls") == 0)    cmd_ls();
    else if (strcmp(command, "cat") == 0)   cmd_cat(args);
    else if (strcmp(command, "touch") == 0) cmd_touch(args);
    else if (strcmp(command, "rm") == 0)    cmd_rm(args);
    else if (strcmp(command, "write") == 0) cmd_write(args);
    else if (strcmp(command, "hexdump") == 0) cmd_hexdump(args);
    else if (strcmp(command, "calc") == 0)  cmd_calc(args);
    else if (strcmp(command, "reboot") == 0) cmd_reboot();
    else if (strcmp(command, "panic") == 0) cmd_panic();
    else if (strcmp(command, "logo") == 0)  cmd_logo();
    else if (strcmp(command, "ps") == 0)    cmd_ps();
    else if (strcmp(command, "history") == 0) {
        for (int i = 0; i < history_count; i++) {
            vga_print_dec(i + 1);
            vga_print("  ");
            vga_print(history[i]);
            vga_print("\n");
        }
    } else {
        vga_set_color(VGA_LIGHT_RED, VGA_BLACK);
        vga_print("Unknown command: ");
        vga_print(command);
        vga_print("\nType 'help' for available commands.\n");
        vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    }
}

static void cmd_help(void) {
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    vga_print("=== Linux From Scratch Shell ===\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  help     ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Show this help message\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  clear    ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Clear the screen\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  echo     ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Print text to screen\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  uname    ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Show system information\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  mem      ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Show memory usage\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  uptime   ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Show system uptime\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  ls       ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- List files\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  cat      ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Display file contents\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  touch    ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Create a new file\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  rm       ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Remove a file\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  write    ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Write to file: write <file> <text>\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  calc     ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Calculator: calc <a> <op> <b>\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  ps       ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- List running processes\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  history  ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Show command history\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  logo     ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Display the kernel logo\n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("  reboot   ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("- Reboot the system\n");
}

static void cmd_clear(void) {
    vga_clear();
}

static void cmd_echo(const char *args) {
    if (args) vga_print(args);
    vga_print("\n");
}

static void cmd_meminfo(void) {
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    vga_print("=== Memory Information ===\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);

    vga_print("Heap start:  ");
    vga_print_hex(HEAP_START);
    vga_print("\n");

    vga_print("Heap size:   ");
    vga_print_dec(HEAP_SIZE / 1024);
    vga_print(" KB\n");

    vga_print("Used:        ");
    vga_print_dec((int32_t)(memory_used() / 1024));
    vga_print(" KB\n");

    vga_print("Free:        ");
    vga_print_dec((int32_t)(memory_free() / 1024));
    vga_print(" KB\n");
}

static void cmd_uptime(void) {
    uint32_t ticks = timer_get_ticks();
    uint32_t seconds = ticks / 100;  /* Assuming 100Hz timer */
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;

    vga_print("Uptime: ");
    vga_print_dec((int32_t)hours);
    vga_print("h ");
    vga_print_dec((int32_t)(minutes % 60));
    vga_print("m ");
    vga_print_dec((int32_t)(seconds % 60));
    vga_print("s (");
    vga_print_dec((int32_t)ticks);
    vga_print(" ticks)\n");
}

static void cmd_uname(void) {
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    vga_print("Linux From Scratch v0.1.0");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print(" (i386)\n");
    vga_print("Built from scratch - No external dependencies\n");
    vga_print("Kernel: monolithic, single-tasking\n");
    vga_print("Arch:   x86 (i686), 32-bit protected mode\n");
    vga_print("VGA:    80x25 text mode\n");
    vga_print("Memory: 4MB heap, bitmap allocator\n");
    vga_print("FS:     ramfs (in-memory)\n");
}

static void cmd_ls(void) {
    char buffer[2048];
    int len = fs_list(buffer, sizeof(buffer));
    if (len > 0) {
        vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
        vga_print("NAME                SIZE\n");
        vga_print("----                ----\n");
        vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
        vga_print(buffer);
    } else {
        vga_print("No files found.\n");
    }
}

static void cmd_cat(const char *filename) {
    if (!filename) {
        vga_print("Usage: cat <filename>\n");
        return;
    }
    /* Skip leading spaces */
    while (*filename == ' ') filename++;

    char buffer[MAX_FILE_SIZE + 1];
    int len = fs_read(filename, buffer, MAX_FILE_SIZE);
    if (len < 0) {
        vga_set_color(VGA_LIGHT_RED, VGA_BLACK);
        vga_print("File not found: ");
        vga_print(filename);
        vga_print("\n");
        vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    } else {
        buffer[len] = '\0';
        vga_print(buffer);
        if (len > 0 && buffer[len - 1] != '\n') vga_print("\n");
    }
}

static void cmd_touch(const char *filename) {
    if (!filename) {
        vga_print("Usage: touch <filename>\n");
        return;
    }
    while (*filename == ' ') filename++;

    int result = fs_create(filename);
    if (result == -1) {
        vga_print("File already exists.\n");
    } else if (result < 0) {
        vga_print("Error creating file.\n");
    }
}

static void cmd_rm(const char *filename) {
    if (!filename) {
        vga_print("Usage: rm <filename>\n");
        return;
    }
    while (*filename == ' ') filename++;

    int result = fs_delete(filename);
    if (result < 0) {
        vga_print("Error: file not found or is a directory.\n");
    }
}

static void cmd_write(const char *args) {
    if (!args) {
        vga_print("Usage: write <filename> <content>\n");
        return;
    }
    while (*args == ' ') args++;

    /* Extract filename */
    char filename[MAX_FILENAME];
    int i = 0;
    while (*args && *args != ' ' && i < MAX_FILENAME - 1) {
        filename[i++] = *args++;
    }
    filename[i] = '\0';

    while (*args == ' ') args++;

    if (!fs_exists(filename)) {
        fs_create(filename);
    }

    int written = fs_write(filename, args, strlen(args));
    if (written >= 0) {
        vga_print("Wrote ");
        vga_print_dec(written);
        vga_print(" bytes to ");
        vga_print(filename);
        vga_print("\n");
    } else {
        vga_print("Error writing to file.\n");
    }
}

static void cmd_hexdump(const char *args) {
    if (!args) {
        vga_print("Usage: hexdump <address> [length]\n");
        return;
    }
    /* Simple hex dump of memory at given address */
    vga_print("hexdump: not yet implemented\n");
}

static void cmd_calc(const char *args) {
    if (!args) {
        vga_print("Usage: calc <num1> <op> <num2>\n");
        vga_print("  ops: + - * /\n");
        return;
    }

    char buf[CMD_BUFFER_SIZE];
    strcpy(buf, args);

    char *tok1 = strtok(buf, " ");
    char *op   = strtok(NULL, " ");
    char *tok2 = strtok(NULL, " ");

    if (!tok1 || !op || !tok2) {
        vga_print("Usage: calc <num1> <op> <num2>\n");
        return;
    }

    int a = atoi(tok1);
    int b = atoi(tok2);
    int result = 0;
    bool valid = true;

    switch (op[0]) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0) {
                vga_print("Error: division by zero\n");
                return;
            }
            result = a / b;
            break;
        default:
            vga_print("Unknown operator: ");
            vga_putchar(op[0]);
            vga_print("\n");
            valid = false;
    }

    if (valid) {
        vga_print("= ");
        vga_print_dec(result);
        vga_print("\n");
    }
}

static void cmd_reboot(void) {
    vga_print("Rebooting...\n");
    /* Triple fault to reboot: load a zero-length IDT and trigger interrupt */
    uint8_t null_idt[6] = {0};
    __asm__ volatile("lidt %0" : : "m"(null_idt));
    __asm__ volatile("int $0x03");
}

static void cmd_panic(void) {
    vga_set_color(VGA_WHITE, VGA_RED);
    vga_print("\n*** KERNEL PANIC: User-triggered panic ***\n");
    vga_print("System halted.\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    __asm__ volatile("cli; hlt");
}

static void cmd_ps(void) {
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    vga_print("PID  STATE     NAME\n");
    vga_print("---  -----     ----\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("  0  running   kernel\n");
    vga_print("  1  running   shell\n");
}

static void cmd_logo(void) {
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    vga_print("  _     _                  _____ ____  \n");
    vga_print(" | |   (_)_ __  _   ___  _|  ___/ ___| \n");
    vga_print(" | |   | | '_ \\| | | \\ \\/ / |_  \\___ \\ \n");
    vga_print(" | |___| | | | | |_| |>  <|  _|  ___) |\n");
    vga_print(" |_____|_|_| |_|\\__,_/_/\\_\\_|   |____/ \n");
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_print("       Linux From Scratch v0.1.0\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("     A minimal OS built from scratch\n");
}

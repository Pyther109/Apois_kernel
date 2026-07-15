unsigned char current_layout_map[128];

unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ __volatile__("inb %1, %0" : "=a"(ret) : "dN"(port));
    return ret;
}

void outb(unsigned short port, unsigned char val) {
    __asm__ __volatile__("outb %0, %1" : : "a"(val), "dN"(port));
}

void print_string(const char* str);
void delete_last_char(void);

unsigned char source_us[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',   0,
 '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0, '*',
    0,  ' ',   0
};

unsigned char source_it[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '\'', '^', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', 'e', '*', '\n',
    0,  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm', 'o',  0,   0,
  'a', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '-',   0, '*',
    0,  ' ',   0
};

void load_keymap(unsigned char* source_map) {
    for (int i = 0; i < 128; i++) {
        current_layout_map[i] = source_map[i];
    }
}

void keyboard_handler(void) {
    unsigned char scancode = inb(0x60);
    if (!(scancode & 0x80)) {
        unsigned char ascii = current_layout_map[scancode];
        if (ascii == '\b') {
            delete_last_char();
        } else if (ascii != 0) {
            char char_str[2] = {ascii, '\0'};
            print_string(char_str);
        }
    }
    outb(0x20, 0x20);
}

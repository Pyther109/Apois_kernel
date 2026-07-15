static int cursor_pos = 0;
static int min_cursor_pos = 0;

void idt_init(void);
void outb(unsigned short port, unsigned char val);
void load_keymap(unsigned char* source_map);
extern unsigned char source_us[];
extern unsigned char source_it[];

void update_hardware_cursor(int pos) {
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

void clear_screen(void) {
    char* video_memory = (char*) 0xB8000;
    for (int i = 0; i < 80 * 25; i++) {
        video_memory[i * 2] = ' ';
        video_memory[i * 2 + 1] = 0x07;
    }
    cursor_pos = 0;
    update_hardware_cursor(cursor_pos);
}

void print_string(const char* str) {
    char* video_memory = (char*) 0xB8000;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_pos = ((cursor_pos / 80) + 1) * 80;
        } else {
            video_memory[cursor_pos * 2] = str[i];
            video_memory[cursor_pos * 2 + 1] = 0x0A;
            cursor_pos++;
        }
    }
    update_hardware_cursor(cursor_pos);
}

void delete_last_char(void) {
    if (cursor_pos > min_cursor_pos) {
        char* video_memory = (char*) 0xB8000;
        cursor_pos--;
        video_memory[cursor_pos * 2] = ' ';
        video_memory[cursor_pos * 2 + 1] = 0x07;
        update_hardware_cursor(cursor_pos);
    }
}

int compare_string_len(const char* s1, const char* s2, int len) {
    for (int i = 0; i < len; i++) {
        if (s1[i] != s2[i]) return 0;
    }
    return 1;
}

void kernel_main(unsigned int magic, unsigned int* multiboot_info) {
    clear_screen();

    #ifdef CONFIG_X86
        print_string("Apois OS v1.1 - Multiboot Kernel Active\n");
        print_string("---------------------------------------\n");
        idt_init();
        print_string("[OK] CPU Interrupt Descriptor Table (IDT) Loaded\n");
        
        load_keymap(source_us);
        
        if (multiboot_info && (multiboot_info[0] & (1 << 3))) {
            unsigned int mods_count = multiboot_info[2];
            unsigned int* mods_addr = (unsigned int*)multiboot_info[3];
            
            if (mods_count > 0 && mods_addr != 0) {
                char* config_file = (char*)mods_addr[0];
                int found = 0;
                
                for (int i = 0; i < 100; i++) {
                    if (compare_string_len(&config_file[i], "LAYOUT=", 7)) {
                        char layout_code_1 = config_file[i + 7];
                        char layout_code_2 = config_file[i + 8];
                        
                        if (layout_code_1 == 'i' && layout_code_2 == 't') {
                            load_keymap(source_it);
                            print_string("[OK] Config parsed. Auto-loaded: IT Layout\n");
                        } else {
                            print_string("[OK] Config parsed. Auto-loaded: US Layout\n");
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    print_string("[WARN] LAYOUT variable not found. Defaulting to US Layout\n");
                }
            }
        } else {
            print_string("[WARN] No layout.txt detected. Defaulting to US Layout\n");
        }
        
        print_string("\n> ");
        min_cursor_pos = cursor_pos;
    #endif

    #ifdef CONFIG_ARM64
    #endif

    while(1);
}

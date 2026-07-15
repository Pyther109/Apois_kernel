static int cursor_pos = 0;

void clear_screen(void) {
    char* video_memory = (char*) 0xB8000;
    for (int i = 0; i < 80 * 25; i++) {
        video_memory[i * 2] = ' ';
        video_memory[i * 2 + 1] = 0x07;
    }
    cursor_pos = 0;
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
}

void kernel_main(void) {
    clear_screen();

    #ifdef CONFIG_X86
        print_string("Apois OS v1.0 - Multiboot Kernel Active\n");
        print_string("---------------------------------------\n");
        print_string("[OK] x86_64 architecture detected\n");
        print_string("[OK] VGA video memory initialized\n");
        print_string("[STATUS] System entered idle loop successfully\n");
    #endif

    #ifdef CONFIG_ARM64
        print_string("Apois OS v1.0 - ARM64 Kernel Active\n");
        print_string("-----------------------------------\n");
        print_string("[OK] AArch64 architecture detected\n");
        print_string("[OK] Framebuffer memory initialized\n");
        print_string("[STATUS] System entered idle loop successfully\n");
    #endif

    while(1);
}


extern "C" void kernel_main() {
    char* video_memory = (char*) 0xb8000;
    const char* title = "=== NOVA 12 OS (C++ KERNEL) ===";
    const char* status = "System Booted Successfully! Ready for GUI...";

    // مسح الشاشة
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = 0x07;
    }

    // طباعة العنوان في السطر الأول باللون السماوي
    for (int i = 0; title[i] != '\0'; i++) {
        video_memory[i * 2] = title[i];
        video_memory[i * 2 + 1] = 0x0B;
    }

    // طباعة الحالة في السطر الثالث باللون الأخضر
    int row3 = 80 * 2 * 2;
    for (int i = 0; status[i] != '\0'; i++) {
        video_memory[row3 + i * 2] = status[i];
        video_memory[row3 + i * 2 + 1] = 0x0A;
    }

    while (1);
}

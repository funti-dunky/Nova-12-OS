#include <stdint.h>

// هيكل لاستقبال عنوان الشاشة من GRUB
struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;
    uint64_t framebuffer_addr;  // عنوان ذاكرة الشاشة
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t  framebuffer_bpp;
};

// دالة لرسم مستطيل ملون
void draw_rect(uint32_t* fb, uint32_t pitch, int x, int y, int w, int h, uint32_t color) {
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            fb[row * (pitch / 4) + col] = color;
        }
    }
}

extern "C" void kernel_main(multiboot_info* mbi) {
    uint32_t* framebuffer = (uint32_t*)(uint32_t)mbi->framebuffer_addr;
    uint32_t pitch = mbi->framebuffer_pitch;
    int width = mbi->framebuffer_width;
    int height = mbi->framebuffer_height;

    // 1. رسم خلفية سطح المكتب (أزرق حديث)
    draw_rect(framebuffer, pitch, 0, 0, width, height, 0x1E3A8A);

    // 2. رسم شريط المهام في الأسفل (رمادي داكن)
    int taskbar_height = 40;
    draw_rect(framebuffer, pitch, 0, height - taskbar_height, width, taskbar_height, 0x111827);

    // 3. رسم زر "ابدأ" (أخضر زمردي)
    draw_rect(framebuffer, pitch, 10, height - taskbar_height + 5, 90, 30, 0x10B981);

    // 4. رسم أيقونة على سطح المكتب (مربع أبيض)
    draw_rect(framebuffer, pitch, 30, 30, 50, 50, 0xF3F4F6);

    while (1) {
        __asm__("hlt");
    }
}

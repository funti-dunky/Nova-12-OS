#include <stdint.h>

struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower, mem_upper, boot_device, cmdline, mods_count, mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length, mmap_addr, drives_length, drives_addr, config_table;
    uint32_t boot_loader_name, apm_table, vbe_control_info, vbe_mode_info;
    uint16_t vbe_mode, vbe_interface_seg, vbe_interface_off, vbe_interface_len;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch, framebuffer_width, framebuffer_height;
    uint8_t  framebuffer_bpp;
};

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

uint32_t backbuffer[800 * 600];

int mouse_x = 400, mouse_y = 300;
bool left_click = false, prev_click = false;
bool start_open = true;
bool quick_open = true;
bool dark_mode = true;
bool wifi_on = true;
bool bt_on = false;

void draw_rect(int x, int y, int w, int h, uint32_t color) {
    for (int r = y; r < y + h; r++) {
        if (r < 0 || r >= 600) continue;
        for (int c = x; c < x + w; c++) {
            if (c < 0 || c >= 800) continue;
            backbuffer[r * 800 + c] = color;
        }
    }
}

void get_glyph(char ch, uint8_t out[8]) {
    for (int i = 0; i < 8; i++) out[i] = 0;
    uint8_t g[8] = {0};
    switch (ch) {
        case '.': g[5]=0x18; g[6]=0x18; break;
        case '-': g[3]=0x7E; break;
        case '0': g[0]=0x3C; g[1]=0x66; g[2]=0x6E; g[3]=0x76; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case '1': g[0]=0x18; g[1]=0x38; g[2]=0x18; g[3]=0x18; g[4]=0x18; g[5]=0x18; g[6]=0x7E; break;
        case '2': g[0]=0x3C; g[1]=0x66; g[2]=0x06; g[3]=0x0C; g[4]=0x18; g[5]=0x30; g[6]=0x7E; break;
        case '6': g[0]=0x3C; g[1]=0x60; g[2]=0x7C; g[3]=0x66; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case '8': g[0]=0x3C; g[1]=0x66; g[2]=0x66; g[3]=0x3C; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case 'A': g[0]=0x18; g[1]=0x3C; g[2]=0x66; g[3]=0x66; g[4]=0x7E; g[5]=0x66; g[6]=0x66; break;
        case 'B': g[0]=0x7C; g[1]=0x66; g[2]=0x66; g[3]=0x7C; g[4]=0x66; g[5]=0x66; g[6]=0x7C; break;
        case 'C': g[0]=0x3C; g[1]=0x66; g[2]=0x60; g[3]=0x60; g[4]=0x60; g[5]=0x66; g[6]=0x3C; break;
        case 'D': g[0]=0x78; g[1]=0x6C; g[2]=0x66; g[3]=0x66; g[4]=0x66; g[5]=0x6C; g[6]=0x78; break;
        case 'E': g[0]=0x7E; g[1]=0x60; g[2]=0x60; g[3]=0x7C; g[4]=0x60; g[5]=0x60; g[6]=0x7E; break;
        case 'F': g[0]=0x7E; g[1]=0x60; g[2]=0x60; g[3]=0x7C; g[4]=0x60; g[5]=0x60; g[6]=0x60; break;
        case 'G': g[0]=0x3C; g[1]=0x66; g[2]=0x60; g[3]=0x6E; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case 'H': g[0]=0x66; g[1]=0x66; g[2]=0x66; g[3]=0x7E; g[4]=0x66; g[5]=0x66; g[6]=0x66; break;
        case 'I': g[0]=0x3C; g[1]=0x18; g[2]=0x18; g[3]=0x18; g[4]=0x18; g[5]=0x18; g[6]=0x3C; break;
        case 'K': g[0]=0x66; g[1]=0x6C; g[2]=0x78; g[3]=0x70; g[4]=0x78; g[5]=0x6C; g[6]=0x66; break;
        case 'L': g[0]=0x60; g[1]=0x60; g[2]=0x60; g[3]=0x60; g[4]=0x60; g[5]=0x60; g[6]=0x7E; break;
        case 'M': g[0]=0x63; g[1]=0x77; g[2]=0x7F; g[3]=0x6B; g[4]=0x63; g[5]=0x63; g[6]=0x63; break;
        case 'N': g[0]=0x66; g[1]=0x76; g[2]=0x7E; g[3]=0x7E; g[4]=0x6E; g[5]=0x66; g[6]=0x66; break;
        case 'O': g[0]=0x3C; g[1]=0x66; g[2]=0x66; g[3]=0x66; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case 'P': g[0]=0x7C; g[1]=0x66; g[2]=0x66; g[3]=0x7C; g[4]=0x60; g[5]=0x60; g[6]=0x60; break;
        case 'R': g[0]=0x7C; g[1]=0x66; g[2]=0x66; g[3]=0x7C; g[4]=0x6C; g[5]=0x66; g[6]=0x66; break;
        case 'S': g[0]=0x3C; g[1]=0x66; g[2]=0x60; g[3]=0x3C; g[4]=0x06; g[5]=0x66; g[6]=0x3C; break;
        case 'T': g[0]=0x7E; g[1]=0x18; g[2]=0x18; g[3]=0x18; g[4]=0x18; g[5]=0x18; g[6]=0x18; break;
        case 'U': g[0]=0x66; g[1]=0x66; g[2]=0x66; g[3]=0x66; g[4]=0x66; g[5]=0x66; g[6]=0x3C; break;
        case 'V': g[0]=0x66; g[1]=0x66; g[2]=0x66; g[3]=0x66; g[4]=0x66; g[5]=0x3C; g[6]=0x18; break;
        case 'W': g[0]=0x63; g[1]=0x63; g[2]=0x63; g[3]=0x6B; g[4]=0x7F; g[5]=0x77; g[6]=0x63; break;
        case 'X': g[0]=0x66; g[1]=0x66; g[2]=0x3C; g[3]=0x18; g[4]=0x3C; g[5]=0x66; g[6]=0x66; break;
        default: break;
    }
    for (int i = 0; i < 8; i++) out[i] = g[i];
}

void draw_char(char ch, int x, int y, uint32_t color, int scale) {
    uint8_t glyph[8];
    get_glyph(ch, glyph);
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (glyph[r] & (1 << (7 - c))) {
                draw_rect(x + c * scale, y + r * scale, scale, scale, color);
            }
        }
    }
}

void draw_text(const char* str, int x, int y, uint32_t color, int scale) {
    for (int i = 0; str[i] != '\0'; i++) {
        draw_char(str[i], x + i * 9 * scale, y, color, scale);
    }
}

void draw_cursor(int x, int y) {
    draw_rect(x, y, 3, 14, 0x000000);
    draw_rect(x, y, 10, 3, 0x000000);
    draw_rect(x + 1, y + 1, 2, 11, 0xFFFFFF);
    draw_rect(x + 1, y + 1, 7, 2, 0xFFFFFF);
    for(int i = 0; i < 8; i++) draw_rect(x + i, y + i, 3, 3, 0xFFFFFF);
}

void mouse_wait(uint8_t type) {
    uint32_t timeout = 100000;
    if (type == 0) { while (timeout--) if ((inb(0x64) & 1) == 1) return; }
    else { while (timeout--) if ((inb(0x64) & 2) == 0) return; }
}
void mouse_write(uint8_t data) {
    mouse_wait(1); outb(0x64, 0xD4);
    mouse_wait(1); outb(0x60, data);
}
void init_mouse() {
    mouse_wait(1); outb(0x64, 0xA8);
    mouse_wait(1); outb(0x64, 0x20);
    mouse_wait(0); uint8_t status = (inb(0x60) | 2);
    mouse_wait(1); outb(0x64, 0x60);
    mouse_wait(1); outb(0x60, status);
    mouse_write(0xF6); mouse_wait(0); inb(0x60);
    mouse_write(0xF4); mouse_wait(0); inb(0x60);
}

uint8_t mouse_cycle = 0;
int8_t mouse_byte[3];
void poll_mouse() {
    while (inb(0x64) & 1) {
        uint8_t data = inb(0x60);
        if (mouse_cycle == 0 && !(data & 0x08)) continue;
        mouse_byte[mouse_cycle++] = (int8_t)data;
        if (mouse_cycle == 3) {
            mouse_cycle = 0;
            left_click = (mouse_byte[0] & 0x01) != 0;
            mouse_x += mouse_byte[1];
            mouse_y -= mouse_byte[2];
            if (mouse_x < 0) mouse_x = 0;
            if (mouse_x > 790) mouse_x = 790;
            if (mouse_y < 0) mouse_y = 0;
            if (mouse_y > 590) mouse_y = 590;
        }
    }
}

bool in_box(int mx, int my, int x, int y, int w, int h) {
    return (mx >= x && mx <= x + w && my >= y && my <= y + h);
}

extern "C" void kernel_main(multiboot_info* mbi) {
    uint32_t* fb = (uint32_t*)(uint32_t)mbi->framebuffer_addr;
    uint32_t pitch_dwords = mbi->framebuffer_pitch / 4;
    init_mouse();

    while (1) {
        poll_mouse();
        bool clicked = (left_click && !prev_click);
        prev_click = left_click;

        if (clicked) {
            if (in_box(mouse_x, mouse_y, 240, 560, 40, 32)) start_open = !start_open;
            if (in_box(mouse_x, mouse_y, 680, 560, 110, 32)) quick_open = !quick_open;
            if (quick_open) {
                if (in_box(mouse_x, mouse_y, 555, 360, 105, 45)) wifi_on = !wifi_on;
                if (in_box(mouse_x, mouse_y, 670, 360, 105, 45)) bt_on = !bt_on;
                if (in_box(mouse_x, mouse_y, 555, 415, 220, 40)) dark_mode = !dark_mode;
            }
        }

        uint32_t bg_col    = dark_mode ? 0x0F172A : 0x3B82F6;
        uint32_t panel_col = dark_mode ? 0x1E293B : 0xF8FAFC;
        uint32_t card_col  = dark_mode ? 0x334155 : 0xE2E8F0;
        uint32_t text_col  = dark_mode ? 0xF8FAFC : 0x0F172A;
        uint32_t accent    = 0x38BDF8;

        draw_rect(0, 0, 800, 600, bg_col);
        draw_text("NOVA 12 OS", 20, 20, 0xFFFFFF, 2);

        if (start_open) {
            draw_rect(140, 110, 380, 435, panel_col);
            draw_rect(160, 128, 340, 32, card_col);
            draw_text("SEARCH APPS...", 175, 138, text_col, 1);

            draw_text("PINNED", 160, 175, accent, 1);
            uint32_t app_colors[4] = {0x3B82F6, 0x10B981, 0xF59E0B, 0x8B5CF6};
            const char* app_names[4] = {"FILES", "NOTES", "CALC", "TERM"};
            for (int i = 0; i < 4; i++) {
                draw_rect(165 + i * 85, 195, 65, 50, app_colors[i]);
                draw_text(app_names[i], 172 + i * 85, 252, text_col, 1);
            }

            draw_text("RECOMMENDED", 160, 280, accent, 1);
            draw_rect(160, 300, 340, 45, card_col);
            draw_text("WELCOME.TXT", 175, 315, text_col, 1);

            draw_rect(160, 355, 340, 45, card_col);
            draw_text("SKETCH.PNG", 175, 370, text_col, 1);

            draw_rect(160, 410, 340, 45, card_col);
            draw_text("BUDGET.XLSX", 175, 425, text_col, 1);

            draw_rect(140, 495, 380, 50, card_col);
            draw_rect(160, 508, 24, 24, accent);
            draw_text("GUEST", 195, 514, text_col, 2);
            draw_rect(470, 508, 28, 24, 0xEF4444);
        }

        if (quick_open) {
            draw_rect(540, 340, 250, 205, panel_col);
            draw_rect(555, 360, 105, 45, wifi_on ? accent : card_col);
            draw_text("WI-FI", 575, 378, wifi_on ? 0x0F172A : text_col, 1);
            draw_rect(670, 360, 105, 45, bt_on ? accent : card_col);
            draw_text("BLUETOOTH", 680, 378, bt_on ? 0x0F172A : text_col, 1);
            draw_rect(555, 415, 220, 40, dark_mode ? accent : card_col);
            draw_text("DARK MODE", 615, 430, dark_mode ? 0x0F172A : text_col, 1);

            draw_text("VOL 60", 555, 475, text_col, 1);
            draw_rect(620, 475, 155, 10, card_col);
            draw_rect(620, 475, 95, 10, accent);

            draw_text("BRT 80", 555, 505, text_col, 1);
            draw_rect(620, 505, 155, 10, card_col);
            draw_rect(620, 505, 125, 10, accent);
        }

        draw_rect(0, 555, 800, 45, panel_col);
draw_rect(240, 562, 36, 32, accent);
draw_rect(285, 562, 220, 32, card_col);
draw_text("SEARCH", 305, 574, text_col, 1);
draw_rect(680, 562, 110, 32, card_col);
draw_text("NET VOL BAT", 688, 574, text_col, 1);
draw_cursor(mouse_x, mouse_y);
for (int y = 0; y < 600; y++) {
for (int x = 0; x < 800; x++) {
fb[y * pitch_dwords + x] = backbuffer[y * 800 + x];
}
}
    }

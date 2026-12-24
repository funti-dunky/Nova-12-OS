.set ALIGN,    1<<0
.set MEMINFO,  1<<1
.set VIDEO,    1<<2             # تفعيل طلب الواجهة الرسومية
.set FLAGS,    ALIGN | MEMINFO | VIDEO
.set MAGIC,    0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM
.long 0, 0, 0, 0, 0             # حقول العناوين (تُترك أصفاراً مع ELF)
.long 0                         # الوضع: 0 = رسومي (Linear Framebuffer)
.long 800                       # العرض (Width)
.long 600                       # الارتفاع (Height)
.long 32                        # عمق الألوان (32 بت)

.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    mov $stack_top, %esp
    push %ebx                   # تمرير مؤشر معلومات Multiboot إلى الكيرنل
    call kernel_main
    cli
1:  hlt
    jmp 1b

/* SPDX-License-Identifier: Apache-2.0 */
OUTPUT_ARCH(riscv)
ENTRY(_start)
MEMORY { ram (rwx) : ORIGIN = 0x80000000, LENGTH = 32M }
SECTIONS {
 .text : { *(.text.start) *(.text*) *(.iram1*) } > ram
 .rodata : { *(.rodata*) *(.srodata*) } > ram
 .data : ALIGN(16) { *(.data*) *(.dram1*) __global_pointer$ = . + 0x800; *(.sdata*) } > ram
 .init_array : { *(.init_array*) *(.fini_array*) }
 .bss : ALIGN(16) { __bss_start = .; *(.sbss*) *(.bss*) *(COMMON) . = ALIGN(16); _end = .; end = .; } > ram
 _stack_top = 0x81ff0000;
}

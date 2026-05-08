#include <stdio.h>
#include <unistd.h>

int main() {
    printf("\n--- Starting Minimal Custom Init ---\n");
    printf("Hello from a pure C static binary!\n");
    printf("No BusyBox, no shell, just code.\n");

    // The init process must never exit. 
    // If it does, the kernel will panic.
    while(1) {
        sleep(10);
    }
    return 0;
}

/*
 * Boot command (run from Mac host):
 *
 * qemu-system-aarch64 \
 *   -machine virt \
 *   -cpu cortex-a72 \
 *   -m 512 \
 *   -nographic \
 *   -kernel ./out/arch/arm64/boot/Image \
 *   -initrd ./minimal_init.cpio.gz \
 *   -append "console=ttyAMA0 rdinit=/init"
 */
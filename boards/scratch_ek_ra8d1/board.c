#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int scratch_board_start(void){
    printk("Board Initialized\n");
    return 0;
}

SYS_INIT(scratch_board_start, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
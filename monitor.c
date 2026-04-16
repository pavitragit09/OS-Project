#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/timer.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Fixed");
MODULE_DESCRIPTION("Simple container monitor");

static struct timer_list monitor_timer;

static void monitor_callback(struct timer_list *t)
{
    pr_info("Monitor: timer running\n");

    // restart timer
    mod_timer(&monitor_timer, jiffies + msecs_to_jiffies(5000));
}

static int __init monitor_init(void)
{
    pr_info("Monitor module loaded\n");

    timer_setup(&monitor_timer, monitor_callback, 0);
    mod_timer(&monitor_timer, jiffies + msecs_to_jiffies(5000));

    return 0;
}

static void __exit monitor_exit(void)
{
    pr_info("Monitor module unloaded\n");

    timer_shutdown_sync(&monitor_timer);
}

module_init(monitor_init);
module_exit(monitor_exit);

// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/bug.h>

MODULE_AUTHOR("Tirskyi Danylo");
MODULE_DESCRIPTION("Lab 6: Kernel debugging with BUG_ON and Oops analysis");
MODULE_LICENSE("GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print Hello, world! (default: 1)");

struct hello_event {
	ktime_t timestamp;
	struct list_head list;
};

static LIST_HEAD(hello_list);

static noinline void record_event(unsigned int idx)
{
	struct hello_event *item;

	if (idx == 4)
		item = NULL;
	else
		item = kmalloc(sizeof(*item), GFP_KERNEL);

	item->timestamp = ktime_get();
	list_add_tail(&item->list, &hello_list);
}

static int __init hello_init(void)
{
	unsigned int i;

	BUG_ON(count > 10);

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello: count=%u is 0 or between 5 and 10\n", count);

	for (i = 0; i < count; i++) {
		pr_info("Hello, world!\n");
		record_event(i);
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *item, *tmp;

	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		pr_info("hello: event timestamp = %lld ns\n",
			ktime_to_ns(item->timestamp));
		list_del(&item->list);
		kfree(item);
	}
}

module_init(hello_init);
module_exit(hello_exit);

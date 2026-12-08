#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init hello_init(void)
{
    pr_info("HALO, GUE TAMU PERTAMA LU!\\n");
    pr_info("Kernel Gilver 4.14.357 berhasil nerima tamu!\\n");
    return 0;
}

static void __exit hello_exit(void)
{
    pr_info("Tamu pamit pulang, dadah!\\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("csda232-dot");
MODULE_DESCRIPTION("Tamu pertama buat Gilver");

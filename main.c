#include <linux/module.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/cdev.h>


#define DEVICE_NAME "mynull"

static int major;
static struct class *null_class;
static struct device *null_device;


static ssize_t null_read(struct file *file, char __user *buf, size_t len, loff_t *offset) {
    return 0;
}

static ssize_t null_write(struct file *file, const char __user *buf, size_t len, loff_t *offset) {
    return len;
}

static struct file_operations null_fops = {
  .owner = THIS_MODULE,
  .read = null_read,
  .write = null_write,
};


static int __init null_init(void) {
  major = register_chrdev(0, DEVICE_NAME, &null_fops);
  if (major < 0) {
    pr_alert("Registering char device failed with %d\n", major);
    return major;
  }

  null_class = class_create(DEVICE_NAME);
  if (IS_ERR(null_class)) {
    unregister_chrdev(major, DEVICE_NAME);
    pr_alert("Failed to create device class\n");
    return PTR_ERR(null_class);
  }

  null_device = device_create(null_class, NULL, MKDEV(major, 0), NULL, DEVICE_NAME);
  if (IS_ERR(null_device)) {
    class_destroy(null_class);
    unregister_chrdev(major, DEVICE_NAME);

    pr_alert("Failed to create device\n");
    return PTR_ERR(null_device);
  }

  pr_info("Null device created: /dev/%s\n", DEVICE_NAME);
    
  return 0;
}

static void __exit null_exit(void) {
  device_destroy(null_class, MKDEV(major, 0));
  class_destroy(null_class);
  unregister_chrdev(major, DEVICE_NAME);
  
  pr_info("Bye...");
}


module_init(null_init);
module_exit(null_exit);

MODULE_LICENSE("GPL");


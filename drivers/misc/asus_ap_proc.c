/*
 * Compatibility /proc/apid, /proc/aphd, /proc/aprf for running the
 * LineageOS 18.1 Z00L (ASUS msm8916) userspace on the ZenPad 8 Z380KL (P024).
 *
 * The Z00L init (vendor_load_properties -> check_device) fscanf()s these
 * files and aborts when they are missing. Values are kernel params so they
 * can be tuned from the cmdline: asus_ap_proc.apid=N etc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static int apid;
static int aphd;
static int aprf;
module_param(apid, int, 0444);
module_param(aphd, int, 0444);
module_param(aprf, int, 0444);

static int ap_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%d\n", *(int *)m->private);
	return 0;
}

static int ap_open(struct inode *inode, struct file *file)
{
	return single_open(file, ap_show, PDE_DATA(inode));
}

static const struct file_operations ap_fops = {
	.open		= ap_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= single_release,
};

static int __init asus_ap_proc_init(void)
{
	proc_create_data("apid", 0444, NULL, &ap_fops, &apid);
	proc_create_data("aphd", 0444, NULL, &ap_fops, &aphd);
	proc_create_data("aprf", 0444, NULL, &ap_fops, &aprf);
	pr_info("asus_ap_proc: apid=%d aphd=%d aprf=%d\n", apid, aphd, aprf);
	return 0;
}
fs_initcall(asus_ap_proc_init);

MODULE_LICENSE("GPL");

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/mm.h>
#include <linux/utsname.h>
#include <linux/cpumask.h>


static int proc_show (struct seq_file *m, void * something){

    struct sysinfo info;
    si_meminfo(&info);

    seq_printf(m , "CPU cores %u \n", num_online_cpus());
    seq_printf(m , "Available Ram %lu \n" , info.freeram);
    seq_printf(m, "Kernel Version: %s \n", utsname()->release);
    return 0;
}


static int proc_open(struct inode *inode, struct file *file){

    return single_open(file, proc_show, NULL);
}

static const struct proc_ops sysproc =  {
.proc_open = proc_open ,
.proc_read = seq_read ,
.proc_lseek = seq_lseek,
.proc_release = single_release,
};

static int __init sysinfo_start (void){
    
    proc_create("my_sysinfo", 0444 ,NULL, &sysproc);
    printk(KERN_INFO "Module loaded");
    return 0;
}

static void __exit sysinfo_exit (void){

    remove_proc_entry("my_sysinfo", NULL);
    printk(KERN_INFO "Module removed");
}


module_init(sysinfo_start);
module_exit(sysinfo_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("DIJDIJ");
MODULE_DESCRIPTION("Exposes basic system info via /proc/my_sysinfo");
# 操作系统实验报告

## 实验基本信息

** 实验名称 ** | Lab5: 用户程序
** 小组成员 ** | 2213633-翟玉坤、2312149-李朝顺
** 完成日期 ** | 2026/12/07

### 小组分工
**练习分工**
| 成员 | 负责的练习/模块 |成员 负责的练习/模块
| 2213633-翟玉坤 | 完成系统调用，用户进程等功能模块实现 |
| 2312149-李朝顺 | 完成实验报告撰写与结果记录 |

**实验报告分工**
| 成员 | 负责的实验报告部分 |
| 2213633-翟玉坤 | 实验内容与实现、测试与验证、提示词迭代与代码运行情况记录 |
| 2312149-李朝顺 | 实验整体逻辑分析、练习解答、实验总结与收获 |

## 一、实验目的

本实验的主要目的是：

1. 了解第一个用户进程创建过程
2. 了解系统调用框架的实现机制
3. 了解ucore如何实现系统调用sys_fork/sys_exec/sys_exit/sys_wait来进行进程管理

## 二、实验环境
你们使用的 AI 工具：
*   2213633-翟玉坤：DeepSeek Harness | DeepSeek-V4.1-Flash
*   2312149-李朝顺：DeepSeek Harness | DeepSeek-V4.1-Flash

## 三、实验整体逻辑分析
### 2.1 本章节的逻辑主线
本章节的主要内容是用户进程和系统调用，整体逻辑为系统调用->创建第一个用户进程->进程复制->进程退出，让这个OS实现完整的用户进程支持。

### 2.2 功能的逐步实现
本次实验分为四部分，首先我们需要实现一系列用户态的系统调用，完成从ecall进入内核到完成处理返回用户态的全流程，之后实现第一个用户程序的创建加载，之后则是实现进程复制和进程退出。

## 四、实验内容与实现

### 功能模块：用户态系统调用功能

**负责人：** [2213633-翟玉坤]

#### 模块功能描述

**需要实现/修改的函数：**

```c
void exception_handler(struct trapframe *tf)
void syscall(void)
static int sys_exit(uint64_t arg[])
static int sys_fork(uint64_t arg[])
static int sys_wait(uint64_t arg[])
static int sys_exec(uint64_t arg[])
static int sys_yield(uint64_t arg[])
static int sys_kill(uint64_t arg[])
static int sys_getpid(uint64_t arg[])
static int sys_putc(uint64_t arg[])
static int sys_pgdir(uint64_t arg[])
```

**功能说明：**

本部分负责把用户态通过 ecall 发起的请求接入内核，并把内核的处理结果写回到用户态寄存器中
exception_handler 把系统调用异常转交给 syscall
syscall 再从当前进程的 trapframe 中取出系统调用号和参数并完成分发
各个 sys_* 函数则把统一编号的系统调用请求转换成具体内核语义

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

首先请完成第一个任务，在lab5的trap.c和syscall.c文件里分别更新指定现有函数或实现新函数:
trap.c：
void exception_handler(struct trapframe *tf) (kern/trap/trap.c)

syscall.c：
void syscall(void)
static int sys_exit(uint64_t arg[])
static int sys_fork(uint64_t arg[]) 
static int sys_wait(uint64_t arg[])
static int sys_exec(uint64_t arg[])
static int sys_yield(uint64_t arg[])
static int sys_kill(uint64_t arg[])
static int sys_getpid(uint64_t arg[])
static int sys_putc(uint64_t arg[])
static int sys_pgdir(uint64_t arg[])

## 操作要求：
- 对于新实现函数，请在//lab5 function1 YOUR CODE下方插入代码实现，对于需要更新的现有函数，请在lab5 function1 YOUR CODE update xxx 下方的原函数基础上修改
- 无关的文件和代码不做任何改动。

## 实现要求：
- 此模块流程为用户态通过 ecall 发起的请求接入内核->把内核的处理结果写回到用户态寄存器中
更新的exception_handler 只需要关注 CAUSE_USER_ECALL 这一类情况，把系统调用异常转交给 syscall， syscall 再从当前进程的 trapframe 中取出系统调用号和参数并完成分发
各个 sys_* 函数则把统一编号的系统调用请求转换成具体内核语义
- 系统调用编号和参数位置必须与用户态封装保持一致，exception_handler 在识别到用户态系统调用后必须把 epc 前移，避免返回后重复执行同一条 ecall
- syscall 的分发表必须保证边界正确，未实现或非法的编号不能被当作有效请求处理，不可直接信任任何涉及用户指针的参数，需结合 user_mem_check 和当前进程的地址空间做合法性判断
- 会改变进程状态、进程树关系或页表内容的处理，都要和当前进程的 trapframe、mm_struct、proc_struct 保持同步
- 用户态需要看到一组语义清晰的库函数接口，例如 exit、fork、wait、waitpid、exec、yield、kill、getpid、cprintf 以及页表查看相关接口
内核态需要提供统一的系统调用入口 exception_handler 和 syscall，并保证每个系统调用都能在返回时把结果正确放入用户可见的返回寄存器

## 实现提示：
- 通常由 a0 保存系统调用号，a1 到 a5 保存参数
- 整个功能模块可以借助的接口函数、结构体、数据结构为：current 和 current->tf 提供当前进程及其 trapframe；trapframe、pushregs、sstatus、sepc、scause 等结构和寄存器状态用于异常处理
- do_exit、do_fork、do_wait、do_execve、do_yield、do_kill 是系统调用真正落到进程管理层的入口，cputchar 负责最终的字符输出，print_trapframe 便于定位异常，user_mem_check 用于检查用户参数是否合法
libs/unistd.h 和 user/libs/syscall.c 中定义的系统调用号和用户态封装则决定了整条调用链的入口形式。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
本部分需要在下一部分的部分完成后才可顺利编译运行并知道实际结果。

---

### 功能模块：创建加载第一个用户进程功能

**负责人：** [2213633-翟玉坤]

#### 模块功能描述

**需要实现/修改的函数：**

```c
static int init_main(void *arg)
static struct proc_struct *alloc_proc(void)
int kernel_thread(int (*fn)(void *), void *arg, uint32_t clone_flags)
int do_wait(int pid, int *code_store)
static int user_main(void *arg) 
static int kernel_execve(const char *name, unsigned char *binary, size_t size)  
int do_execve(const char *name, size_t len, unsigned char *binary, size_t size)
static int load_icode(unsigned char *binary, size_t size)
```

**功能说明：**
本模块负责系统推进到第一个用户程序真正开始执行
proc_init 建立 idleproc并创建 init_main 所在的内核线程
init_main 创建 user_main，并通过 do_wait 等待后续用户进程退出，保证第一个用户进程建立后，内核仍然能够收束整个启动流程
user_main 充当一个过渡内核线程，它通过嵌入到镜像中的用户程序二进制符号，调用 kernel_execve 把自己从内核线程转换成用户进程
kernel_execve 负责搭出从内核态回到用户态所需的执行上下文
do_execve 负责回收旧地址空间并触发新程序加载
load_icode 则负责解析 ELF、建立新的虚拟内存布局、装入代码段和数据段、创建用户栈并设置 trapframe，最终让 CPU 能从用户程序入口开始执行

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

接下来请完成第二个任务，在lab5的proc.c文件里分别更新指定现有函数或实现新函数:
static int init_main(void *arg)
static struct proc_struct *alloc_proc(void)
int kernel_thread(int (*fn)(void *), void *arg, uint32_t clone_flags) 
int do_wait(int pid, int *code_store)
static int user_main(void *arg) 
static int kernel_execve(const char *name, unsigned char *binary, size_t size) 
int do_execve(const char *name, size_t len, unsigned char *binary, size_t size)
static int load_icode(unsigned char *binary, size_t size)

## 操作要求：
- 对于新实现函数，请在//lab5 function2 YOUR CODE下方插入代码实现，对于需要更新的现有函数，请在lab5 function2 YOUR CODE update xxx 下方的原函数基础上修改
- 无关的文件和代码不做任何改动。

## 实现要求：
- kernel_execve 不能只调用 do_execve，需要能真正进入 trap 返回路径
- 确保load_icode 把用户态入口地址、用户栈指针和 sstatus 中的特权级信息设置正确
- do_execve 在替换当前进程映像时必须先处理旧 mm 的回收，再继续装载新程序
- do_wait 需保证父子进程关系、僵尸态回收和睡眠唤醒逻辑一致
- init_main 应持续作为系统启动后的收尾控制点，确保用户进程链路结束后内核状态稳定

## 实现提示：
- 此部分功能模块可以借助的接口函数、结构体、数据结构包括：proc_struct、mm_struct、vma_struct、trapframe、elfhdr、proghdr、KERNEL_EXECVE 与 KERNEL_EXECVE2 宏、
mm_map、dup_mmap、exit_mmap、page_insert、pgdir_alloc_page、lcr3/lsatp、user_mem_check、set_proc_name、wakeup_proc、schedule 等接口都可能参与其中
KSTACKSIZE、USTACKTOP、USTACKSIZE、SSTATUS_SPP、SSTATUS_SPIE、PTE_U、PTE_R/W/X/V 等常量决定了用户栈、权限位和 trapframe 的最终形态。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
本部分需要在下一部分的部分完成后才可顺利编译运行并知道实际结果。

---

### 功能模块：复制用户进程功能

**负责人：** [2312149-李朝顺]

#### 模块功能描述

**需要实现/修改的函数：**

```c
int do_fork(uint32_t clone_flags, uintptr_t stack, struct trapframe *tf)
static int copy_mm(uint32_t clone_flags, struct proc_struct *proc)
int dup_mmap(struct mm_struct *to, struct mm_struct *from)
int copy_range(pde_t *to, pde_t *from, uintptr_t start, uintptr_t end, bool share)
```

**功能说明：**
本模块负责把父进程的执行环境复制成一个新的子进程，使子进程拥有自己的进程控制块、内核栈、trapframe 和用户地址空间映像
do_fork 把子进程创建出来并接入进程树，同时准备好后续调度所需的执行上下文
copy_mm 决定新进程是与父进程共享地址空间还是复制地址空间
dup_mmap 负责按 vma 粒度复制父进程的合法虚拟内存区域
copy_range 负责按页粒度复制页面内容并建立新的页表映射

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

接下来请完成第三个任务，在lab5的proc.c，vmm.c,pmm.c文件里分别更新指定现有函数或实现新函数:
proc.c：
int do_fork(uint32_t clone_flags, uintptr_t stack, struct trapframe *tf)  
static int copy_mm(uint32_t clone_flags, struct proc_struct *proc)

vmm.c：
int dup_mmap(struct mm_struct *to, struct mm_struct *from) 

pmm.c
int copy_range(pde_t *to, pde_t *from, uintptr_t start, uintptr_t end, bool share)

## 操作要求：
- 对于新实现函数，请在//lab5 function3 YOUR CODE下方插入代码实现，对于需要更新的现有函数，请在lab5 function3 YOUR CODE update xxx 下方的原函数基础上修改
- 无关的文件和代码不做任何改动。

## 实现要求：
- do_fork 要保证 trapframe、内核栈、进程关系和 PID 都正确建立，不能只做页表复制
- copy_mm 在处理 mm_struct 时要兼顾引用计数和复制路径，区分普通 fork 与共享地址空间的线程创建
- dup_mmap 复制 vma 时要保持区间顺序和权限一致，避免新进程得到非法或重叠的地址空间
- copy_range 在复制页面时要确保源页内容完整、目标页映射有效、权限位与原页面语义一致，同时注意页表更新和引用计数的正确性
凡是涉及进程树、哈希表、状态位和内存映射的修改，都应该在合适的临界区内完成。

## 实现提示：
整个功能模块可以借助的接口函数、结构体、数据结构包括：alloc_proc、setup_kstack、copy_thread、get_pid、set_links、hash_proc、wakeup_proc、mm_create、setup_pgdir、
lock_mm/unlock_mm、find_vma、get_pte、page_insert、page2kva、pte2page、alloc_page、current、proc_list、hash_list、proc_struct、mm_struct、vma_struct、trapframe 都会直接影响复制过程。它们共同提供“创建新进程、复制地址空间、接入进程树、准备调度”的基础能力。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
本部分需要在下一部分的部分完成后才可顺利编译运行并知道实际结果。

---

### 功能模块：其余系统调用功能

**负责人：** [2312149-李朝顺]

#### 模块功能描述

**需要实现/修改的函数：**

```c
int do_exit(int error_code)
int do_yield(void)
int do_kill(int pid)
```

**功能说明：**
本模块负责把用户态系统调用中进程退出、主动让出 CPU 和终止指定进程三类进程控制动作落到内核中
do_exit 处理当前进程结束时的资源回收与状态切换
do_yield 负责把当前进程标记为需要重新调度，让调度器尽快为它寻找新的运行机会
do_kill 则负责向目标进程发送退出意图，使其在合适的时机结束执行并进入退出流程

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

接下来请完成最后一个任务，在lab5的proc.c文件里实现以下函数:

int do_exit(int error_code)
int do_yield(void)
int do_kill(int pid)

## 操作要求：
- 请在//lab5 function4 YOUR CODE下方插入代码实现。
- 无关的文件和代码不做任何改动。

## 实现要求：
- do_exit 不能让 idleproc 和 initproc 退出，且必须保证自己在变成僵尸前就已经完成必要的资源处理
进程退出时，父子关系、等待状态和僵尸回收都必须和 do_wait 的逻辑完全匹配
- do_yield 需要和 need_resched、当前进程状态以及中断时机保持一致
- do_kill 在修改目标进程状态标志时也要考虑目标是否正在等待以及是否需要立即唤醒，涉及进程状态转换的地方，需要避免在临界区之外留下半更新状态。

## 实现提示：
- 整个功能模块可以借助的接口函数、结构体、数据结构包括：current、schedule、wakeup_proc、user_mem_check、exit_mmap、put_pgdir、mm_destroy、unhash_proc、remove_links、local_intr_save/local_intr_restore、proc_struct、mm_struct、wait_state、
PF_EXITING、PROC_ZOMBIE、WT_CHILD、WT_INTERRUPTED 等接口和状态位都与这部分功能直接相关。它们共同保证退出、唤醒、等待和重新调度这几个动作能够在同一套进程状态机上协同工作。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
经过 [1] 次迭代，该模块最终：
- ✅ 编译通过
- ✅ 所有相关测试通过
- ✅ 功能符合预期

---

### Challenge2：[说明用户程序是何时被预先加载到内存中的？与我们常用操作系统的加载有何区别，原因是什么？]

**负责人：** [2213633-翟玉坤]

- 用户程序在编译链接为独立ELF后，在链接OS内核时被嵌入内核中，启动时随内核一起进入内存
- 常用的OS里用户程序会在execve() 时按路径打开文件并读入page cache，而实验的OS里，它们在启动时随内核镜像进入物理内存
- 主要目的在于简化流程，避免需要额外走VFS、读磁盘、解析文件、page cache等一系列文件系统管理流程

## 五、测试与验证

**测试截图：**

![验证](MakeGrade.png)

## 六、实验总结与收获

### 对操作系统的理解

1. 列出你们认为本实验中重要的知识点，以及与对应的OS原理中的知识点，并简要说明二者的含义、关系和差异。
特权级切换与系统调用
实验对应点：通过 ecall 触发异常进入内核态，利用 trapframe 保存上下文，再通过 sret 返回用户态。
OS原理：用户态与内核态隔离、中断/异常处理机制。
关系与差异：实验将OS原理中抽象的上下文切换具象化为 trapentry.S 中的汇编代码和 trapframe 结构体。实验简化的部分在于，真实的OS中系统调用分发会更加复杂，而本实验通过简单的函数指针数组或 switch-case 实现。
进程生命周期管理
实验对应点：实现了 do_fork、do_execve、do_exit、do_wait。
OS原理：进程控制块、进程状态转换、进程树。
关系与差异：实验中的 proc_struct 就是PCB的具体实现。特别在退出机制上，实验深刻体现了OS原理中“进程不能自己回收自己的内核栈，必须由父进程 wait 回收”的僵尸进程/孤儿进程处理逻辑。
内存与地址空间
实验对应点：copy_mm 实现页表复制与写时复制，load_icode 解析ELF并建立用户地址空间。
OS原理：虚拟内存管理、页表映射、写时复制。
关系与差异：实验将理论中的“写时复制”落地为具体的页表项权限修改。不过实验为了简化，用户程序是直接嵌入到内核镜像中的，省去了复杂的文件系统读取。


2. 列出你们认为OS原理中很重要，但在本实验中没对应的知识点。
文件系统与真实磁盘I/O：本实验的用户程序是直接编译进内核镜像的，没有涉及真正的FAT/EXT等文件系统解析，也没有涉及磁盘设备驱动。
复杂的进程调度算法：实验仅仅实现了基础的轮转或简单的调度，没有涵盖OS原理中重要的多级反馈队列、完全公平调度等复杂算法。
多核处理器支持与并发同步：实验主要在单核环境下运行，未深入涉及多核启动、复杂的自旋锁、RCU等同步机制。
设备驱动与中断控制器：虽然实现了时钟中断，但未涉及外部设备的中断处理及更底层的PLIC配置。



### AI 协作开发的经验

· 经过大半个学期的时间，从最小的可执行内核到现在的用户进程，和AI协作开发让我学到了很多东西，也意识到只有自己真正懂得和了解这些内容才能让AI更好帮助开发